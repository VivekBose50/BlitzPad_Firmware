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
            m_playerIdValue.clear();
            m_playerName.clear();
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
        //generate new playerID and store as m_playerIdValue
        do
        {
            m_playerIdValue = String(random(100,1000));
        } while (m_tkdPlayerService.checkIfIdExists(m_playerIdValue));
        
        m_playerName = m_tkdPlayerService.getPlayerName(m_playerIdValue);
        if(m_playerName.isEmpty())
        {
            m_playerName = "TKD" + m_playerIdValue;
        }

        Serial.println("READY...");
        m_state = GameState::READY;
    }
    else
    {
        m_playerIdValue += String(input.getPlayerIdDigit());
        if(isIdComplete())      // if existing Player enters player ID
        {
            m_playerName = m_tkdPlayerService.getPlayerName(m_playerIdValue);
            if(m_playerName.isEmpty())
            {
                m_playerName = "TKD" + m_playerIdValue;
            }

            Serial.println("READY...");
            m_state = GameState::READY;
        }
    } 
}

bool BlitzGameEngine::isIdComplete()
{
    return (m_playerIdValue.length() == 3);
}

String BlitzGameEngine::getPlayerName()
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
            m_currentTargetPad = static_cast<Pad>(random(NUM_OF_PADS));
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
    unsigned long timeSinceCountdownStart = millis() - m_countdownStartTime / 1000;
    return (3 - timeSinceCountdownStart);
}

int BlitzGameEngine::getTimeRemaining()
{
    unsigned long timeSinceGameStart = millis() - m_gameStartTime / 1000;
    return (GAME_DURATION - timeSinceGameStart);
}

void BlitzGameEngine::handlePlaying(InputHandler& input)
{
    if(getTimeRemaining() < 0)
    {
        Serial.println("GAME_OVER...");
        m_state = GameState::GAME_OVER;
        m_scoreUploadNeeded = true;
        if(m_score > 50)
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
        for(auto pad : ALL_PADS)
        {
            if(input.isPadHit(pad))
            {
                if(pad == m_currentTargetPad)
                {
                    m_score++;
                    m_missed = 0;
                    m_currentTargetPad = static_cast<Pad>(random(NUM_OF_PADS));
                }
                else
                {
                    m_missed++;
                    if(m_missed && m_missed < MAX_MISSES)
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
        m_state = GameState::ENTER_ID;
    }
    
}

String BlitzGameEngine::getEnteredIdValue()
{
    return m_playerIdValue;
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
    m_playerIdValue.clear();
    m_playerName.clear();
}

