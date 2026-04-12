#define TAG "BLITZ_ENGINE"

#include "BlitzGameEngine.h"
#include "Logger.h"

void BlitzGameEngine::update(InputHandler& input)
{
    //Handle state entry one time executions
    if(m_previousState != m_state)
    {
        switch(m_state)
        {
            case GameState::ENTER_ID:
            m_playerId[0] = '\0' ;
            m_playerName[0] = '\0' ;
            m_soundEvent = SoundEvent::ENTER_CODE;
            break;

            case GameState::READY: 
            m_soundEvent = SoundEvent::READY;
            break;
            
            case GameState::COUNTDOWN:
            m_lastCountdownValue = -1;
            break;
            
            default:
            break;
        }
        m_previousState = m_state;
    }

    switch(m_state)
    {
        case GameState::ENTER_ID:
        handleId(input);
        break;

        case GameState::READY: 
        handleReady(input);
        break;
        
        case GameState::COUNTDOWN:
        handleCountdown();
        break;
        
        case GameState::PLAYING:
        handlePlaying(input);
        break;
        
        case GameState::GAME_OVER:
        handleGameOver(input);
        break;

    }
}

GameState BlitzGameEngine::getGameState()
{
    return m_state;
}

void BlitzGameEngine::handleId(InputHandler& input)
{
    //Display handliing
    if(input.isNewPlayerPressed())    // N pressed for new random playerId
    {
        m_playerIdLength = 0;
        //generate new playerID and store as m_playerId
        int attempts = 0;
        bool newPlayerIdAssigned = false;
        do
        {
            int id = random(MIN_ID,MAX_ID);                     // Assigned values will be between 200 and 1000 so it wont clash with the taekwondoPlayers list.
            snprintf(m_playerId,sizeof(m_playerId), "%03d", id);
            attempts++;
            if(!m_tkdPlayerService.getPlayerName(m_playerId, m_playerName))
            {
                newPlayerIdAssigned = true;
                break;
            }
        } while (attempts < MAX_SET_ID_ATTEMPTS);   // Allowing duplication after these many tries
        if(!newPlayerIdAssigned)
        {
           LOG_INFO(TAG, "Assigned player id already exists");
        }
        //Player name will be overwritten even if code is same
        snprintf(m_playerName, sizeof(m_playerName), "TKD%s", m_playerId);

        setGameState(GameState::READY);
    }
    else
    {
        char enteredPlayerIdValue = input.getPlayerIdDigit();
        if(m_playerIdLength < 3)
        {
            if(enteredPlayerIdValue >= '0' && enteredPlayerIdValue <= '9')
            {
                m_playerId[m_playerIdLength++]= enteredPlayerIdValue;
                if(m_playerIdLength == 3)
                {
                    m_playerId[m_playerIdLength] = '\0';
                }
            }
            else if(enteredPlayerIdValue != '\0')
            {
                LOG_INFO(TAG, "invalid digit input");
            }
        }
        
        
        if(m_playerIdLength == 3)      // if existing Player enters player ID
        {
            if(!m_tkdPlayerService.getPlayerName(m_playerId, m_playerName))
            {
                snprintf(m_playerName, sizeof(m_playerName), "TKD%s", m_playerId);
            }
            setGameState(GameState::READY);
        }

        if(input.isResetPressed())
        {
            resetGame();
        }
    } 
}

const char* BlitzGameEngine::getPlayerName()
{
    return m_playerName;
}

void BlitzGameEngine::handleReady(InputHandler& input)
{
    if(input.isConfirmPressed())
    {
        setGameState(GameState::COUNTDOWN);
        m_countdownStartTime = millis();
    }
}

void BlitzGameEngine::handleCountdown()
{
    auto countdownValue = getCountDownValue();
    if(countdownValue != m_lastCountdownValue)
    {
        //Display handling
        if(countdownValue < 0)
        {
            setGameState(GameState::PLAYING);
            m_gameStartTime = millis();
            m_score = 0;
            m_missed = 0;
            m_currentTargetPad = ALL_PADS[random(NUM_OF_PADS)];
            return;
        }

        //Sound handling
        auto event = mapCountdownValueToSoundEvent(countdownValue);
        if(event != SoundEvent::NONE)
        {
            m_soundEvent = event;
        }
    }
    m_lastCountdownValue = countdownValue;
}

int BlitzGameEngine::getCountDownValue()
{
    unsigned long timeSinceCountdownStart = (millis() - m_countdownStartTime) / (DF_PLAYER_LATENCY + 1000);
    return (3 - timeSinceCountdownStart);
}

int BlitzGameEngine::getTimeRemaining()
{
    unsigned long timeSinceGameStart = (millis() - m_gameStartTime) / 1000;
    int remainingTime = GAME_DURATION - timeSinceGameStart;
    return ((remainingTime < 0) ? 0 : remainingTime);
}

void BlitzGameEngine::handlePlaying(InputHandler& input)
{
    if(getTimeRemaining() == 0)
    {
        setGameState(GameState::GAME_OVER);
        m_scoreUploadNeeded = true;
        if(m_score > HIGH_SCORE_THRESHOLD)
        {
            m_endReason = GameEndReason::TIME_UP_HIGH_SCORE;
            m_soundEvent = SoundEvent::GAME_OVER_HIGH;
        }
        else if(m_score < LOW_SCORE_THRESHOLD)
        {
            m_endReason = GameEndReason::TIME_UP_LOW_SCORE;
            m_soundEvent = SoundEvent::GAME_OVER_FAIL;
        }
        else
        {
            m_endReason = GameEndReason::TIME_UP_AVG_SCORE;
            m_soundEvent = SoundEvent::GAME_OVER_AVG;
        }
        
    }
    else
    {
        // main GamePlay logic:
        for(const auto& pad : ALL_PADS)
        {
            if(input.isPadHit(pad))
            {
                if(pad == m_currentTargetPad)
                {
                    m_score++;
                    m_missed = 0;
                    m_currentTargetPad = ALL_PADS[random(NUM_OF_PADS)];
                }
                else
                {
                    m_missed++;
                    if(m_missed < MAX_MISSES)
                    {
                        m_soundEvent = SoundEvent::MISSED;
                    }
                    if(m_missed >= MAX_MISSES)
                    {
                        setGameState(GameState::GAME_OVER);
                        m_endReason = GameEndReason::MISSED;
                        m_soundEvent = SoundEvent::GAME_OVER_FAIL;
                        m_scoreUploadNeeded = true;
                        return;
                    }
                }
                
                
            }
        }

        if(input.isResetPressed())
        {
            setGameState(GameState::GAME_OVER);
            m_endReason = GameEndReason::QUIT;
            m_soundEvent = SoundEvent::QUIT;
        }
    }
}

void BlitzGameEngine::handleGameOver(InputHandler& input)
{
    if(input.isResetPressed())
    {
        resetGame();
    }
    
}

const char* BlitzGameEngine::getEnteredIdValue()
{
    return m_playerId;
}

int BlitzGameEngine::getMissedValue()
{
    return m_missed;
}

int BlitzGameEngine::getGameScore()
{
    return m_score;
}

GameEndReason BlitzGameEngine::getGameEndReason()
{
    LOG_INFO(TAG, "GameEndReason = %s", gameEndReasonToString(m_endReason));
    return m_endReason;
}

Pad BlitzGameEngine::getTargetPad()
{
    return m_currentTargetPad;
}

SoundEvent BlitzGameEngine::consumeSoundEvent()
{
    auto event = m_soundEvent;
    m_soundEvent = SoundEvent::NONE;
    return event;
}


SoundEvent BlitzGameEngine::mapCountdownValueToSoundEvent(int countdownValue)
{
    switch(countdownValue)
    {
        case 3:
        return SoundEvent::COUNTDOWN_3;

        case 2:
        return SoundEvent::COUNTDOWN_2;

        case 1:
        return SoundEvent::COUNTDOWN_1;

        case 0:
        return SoundEvent::COUNTDOWN_GO;
    }
    return SoundEvent::NONE;
}

bool BlitzGameEngine::consumeScoreUploadRequest()
{
    if(m_scoreUploadNeeded)
    {
        m_scoreUploadNeeded = false;
        return true;
    }
    return false;
}

void BlitzGameEngine::setGameState(GameState newState)
{
    if(m_state != newState)
    {
        m_state = newState;
        LOG_INFO(TAG, " set new state to %s", gameStateToString(newState).c_str());
    }
}

String BlitzGameEngine::gameStateToString(GameState state)
{
    String ret{};
    switch(state)
    {
        case GameState::ENTER_ID:
        ret = "ENTER_ID";
        break;

        case GameState::READY:
        ret = "READY";
        break;
        
        case GameState::COUNTDOWN:
        ret = "COUNTDOWN";
        break;
        
        case GameState::PLAYING:
        ret = "PLAYING";
        break;
        
        case GameState::GAME_OVER:
        ret = "GAME_OVER";
        break;
        
        case GameState::NONE:
        ret = "NONE";
        break;
    }
    return ret;
}

String BlitzGameEngine::soundEventToString(SoundEvent sound)
{
    String ret{};
    switch(sound)
    {
        case SoundEvent::ENTER_CODE:
        ret = "ENTER_CODE";
        break;

        case SoundEvent::READY:
        ret = "READY";
        break;
        
        case SoundEvent::COUNTDOWN_3:
        ret = "COUNTDOWN_3";
        break;
        
        case SoundEvent::COUNTDOWN_2:
        ret = "COUNTDOWN_2";
        break;
        
        case SoundEvent::COUNTDOWN_1:
        ret = "COUNTDOWN_1";
        break;
        
        case SoundEvent::COUNTDOWN_GO:
        ret = "COUNTDOWN_GO";
        break;
        
        case SoundEvent::MISSED:
        ret = "MISSED";
        break;
        
        case SoundEvent::GAME_OVER_HIGH:
        ret = "GAME_OVER_HIGH";
        break;
        
        case SoundEvent::GAME_OVER_FAIL:
        ret = "GAME_OVER_FAIL";
        break;

        case SoundEvent::QUIT:
        ret = "QUIT";
        break;

        case SoundEvent::NONE:
        ret = "NONE";
        break;
    }
    return ret;
}

String BlitzGameEngine::gameEndReasonToString(GameEndReason reason)
{
    String ret{};
    switch(reason)
    {
        case GameEndReason::MISSED:
        ret = "MISSED";
        break;

        case GameEndReason::TIME_UP_AVG_SCORE:
        ret = "TIME_UP_AVG_SCORE";
        break;
        
        case GameEndReason::TIME_UP_HIGH_SCORE:
        ret = "TIME_UP_HIGH_SCORE";
        break;
        
        case GameEndReason::TIME_UP_LOW_SCORE:
        ret = "TIME_UP_LOW_SCORE";
        break;
        
        case GameEndReason::QUIT:
        ret = "QUIT";
        break;
        
        case GameEndReason::NONE:
        ret = "NONE";
        break;
    }
    return ret;
}

void BlitzGameEngine::resetGame()
{
    m_score = 0;
    m_missed = 0;
    m_currentTargetPad = Pad::NONE;
    m_state = GameState::ENTER_ID;
    m_endReason = GameEndReason::NONE;
    m_countdownStartTime = 0;
    m_gameStartTime = 0;
    m_soundEvent = SoundEvent::NONE;
    m_lastCountdownValue = -1;
    strcpy(m_playerId, "   ") ;
    m_playerIdLength = 0;
    strcpy(m_playerName, "         ") ;
    m_previousState = GameState::NONE;
    m_scoreUploadNeeded = false;
}

