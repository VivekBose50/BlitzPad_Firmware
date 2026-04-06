#pragma once

#include "InputHandler.h"
#include "BlitzConfig.h"
#include "TaekwondoPlayers.h"

#include <Arduino.h>

enum class GameState
{
    NONE,
    ENTER_ID,
    READY,
    COUNTDOWN,
    PLAYING,
    GAME_OVER
};

enum class GameEndReason
{
    NONE,
    TIME_UP_LOW_SCORE,
    TIME_UP_HIGH_SCORE,
    MISSED,
};

enum class SoundEvent
{
    NONE,
    ENTER_CODE,
    READY,
    COUNTDOWN_3,
    COUNTDOWN_2,
    COUNTDOWN_1,
    COUNTDOWN_GO,
    MISS_LIGHT,
    MISS_HEAVY,
    GAME_OVER_LOW,
    GAME_OVER_HIGH,
    GAME_OVER_FAIL,
};

class BlitzGameEngine
{
    private:
    GameState m_previousState{GameState::NONE};
    GameState m_state{GameState::ENTER_ID};
    GameEndReason m_endReason{GameEndReason::NONE};
    SoundEvent m_soundEvent{SoundEvent::NONE};
    String m_playerIdValue = "";
    String m_playerName = "";
    TaekwondoPlayerService m_tkdPlayerService;
    unsigned long m_countdownStartTime{};
    unsigned long m_gameStartTime{};
    int m_lastCountdownValue = -1;
    int m_score = 0;
    int m_missed = 0;
    Pad m_currentTargetPad = static_cast<Pad>(random(NUM_OF_PADS));
    bool m_scoreUploadNeeded = false;

    void handleId(InputHandler& input);
    void handleCountdown(); 
    void handleReady(InputHandler& input);
    void handlePlaying(InputHandler& input);
    void handleGameOver(InputHandler& input);
    bool isIdComplete();
    SoundEvent mapCountdownValueToSoundEvent(int countdownValue);

    public:
    GameState getGameState();
    GameEndReason getGameEndReason();
    String getPlayerName();
    int getGameScore();
    int getMissedValue();
    int getTimeRemaining();
    int getCountDownValue();
    String getEnteredIdValue();
    Pad getTargetPad();
    SoundEvent consumeSoundEvent();
    void resetGame();
    void update(InputHandler& input);
    bool consumeScoreUploadRequest();
};
