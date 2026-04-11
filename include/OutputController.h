#pragma once

#include "BlitzGameEngine.h"
#include "BlitzConfig.h"

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <FastLED.h>
#include <DFRobotDFPlayerMini.h>


class OutputController
{
private:
    int m_lastCountdownValue = -1;
    GameState lastGameState = GameState::NONE;
    Pad m_lastTargetPad{Pad::NONE};
    bool m_soundPlaying{false};
    unsigned long m_lastSoundStartTime{};
    int m_soundDuration{};
    LiquidCrystal_I2C lcd{0x27,16,2};
    DFRobotDFPlayerMini myDFPlayer;
    CRGB FaceLED[NUM_LEDS_PER_STRIP];
    CRGB TorsoLED[NUM_LEDS_PER_STRIP];
    CRGB LeftLED[NUM_LEDS_PER_STRIP];
    CRGB RightLED[NUM_LEDS_PER_STRIP];

    void initLCD();
    void initLED();
    bool initSound();

    //LCD
    void showEnterPlayerIdUI();
    void showReadyConfirmUI(BlitzGameEngine& game);
    void showCountdownUI(BlitzGameEngine& game);
    void showPlayingBaseUI();
    void showGameOverUI(BlitzGameEngine& game);
    void updatePlayingUI(BlitzGameEngine& game);
    void showEnteredIdValue(BlitzGameEngine& game);

    //LED
    void setStripColor(Pad pad, CRGB color);
    void updateLEDs(BlitzGameEngine& game);
    void clearAllLEDs();

    //Sound
    void playSound(SoundEvent sound);
    void updateSoundPlay();
    bool isHighPrioritySound(SoundEvent sound);

public:
    void init();
    void update(BlitzGameEngine& gameEngine);
};