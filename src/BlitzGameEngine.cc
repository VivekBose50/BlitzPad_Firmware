#include "BlitzGameEngine.h"
#include "TaekwondoPlayers.h"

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
            int id = random(MIN_ID,MAX_ID);                     // Assigned values will be between 100 and 1000 so it wont clash with the taekwondoPlayers list.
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
            Serial.println("Assigned player id already exists");
        }
        //Player name will be overwritten even if code is same
        snprintf(m_playerName, sizeof(m_playerName), "TKD%s", m_playerId);

        Serial.println("READY...");
        m_state = GameState::READY;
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
                Serial.println("invalid digit input");
            }
        }
        
        
        if(m_playerIdLength == 3)      // if existing Player enters player ID
        {
            if(!m_tkdPlayerService.getPlayerName(m_playerId, m_playerName))
            {
                snprintf(m_playerName, sizeof(m_playerName), "TKD%s", m_playerId);
            }
            Serial.println("READY...");
            m_state = GameState::READY;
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
        Serial.println("COUNTDOWN...");
        m_state = GameState::COUNTDOWN;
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
            Serial.println("PLAYING...");
            m_state = GameState::PLAYING;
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
    unsigned long timeSinceCountdownStart = (millis() - m_countdownStartTime) / 1000;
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
        Serial.println("GAME_OVER...");
        m_state = GameState::GAME_OVER;
        m_scoreUploadNeeded = true;
        if(m_score > HIGH_SCORE_THRESHOLD)
        {
            m_endReason = GameEndReason::TIME_UP_HIGH_SCORE;
        }
        else
        {
            m_endReason = GameEndReason::TIME_UP_LOW_SCORE;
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
                        m_soundEvent = SoundEvent::MISS_LIGHT;
                    }
                    if(m_missed >= MAX_MISSES)
                    {
                        m_state = GameState::GAME_OVER;
                        m_endReason = GameEndReason::MISSED;
                        m_soundEvent = SoundEvent::MISS_HEAVY;
                        m_scoreUploadNeeded = true;
                        return;
                    }
                }
                
                
            }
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
        Serial.printf(" set new state to %s \n", toString(newState).c_str());
    }
}

String BlitzGameEngine::toString(GameState state)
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
    strcpy(m_playerId, "") ;
    m_playerIdLength = 0;
    strcpy(m_playerName, "") ;
    m_previousState = GameState::NONE;
    m_scoreUploadNeeded = false;
}

