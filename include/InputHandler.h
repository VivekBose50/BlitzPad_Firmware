#pragma once

#include <Arduino.h>
#include <Keypad.h>

#include "BlitzConfig.h"

enum class Pad
{
    NONE = -1,
    FACE = 0,
    TORSO,
    LEFT,
    RIGHT
};

inline constexpr Pad ALL_PADS[] = {
    Pad::FACE,
    Pad::TORSO,
    Pad::LEFT,
    Pad::RIGHT
};

class InputHandler
{
private:

    //Number Keypad:
    char nKeys[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
    };
    byte nRowPins[3] = {15,2,0}; //connect to the row pinouts of the kpd
    byte nColPins[3] = {4,5,18}; //connect to the column pinouts of the kpd
    Keypad numberKeypad;

    // Function Keypad:
    char fKeys[3][1] = {
    {'N'},
    {'X'},
    {'>'}
    };
    byte fRowPins[3] = {15,2,0}; //connect to the row pinouts of the kpd
    byte fColPins[1] = {19}; //connect to the column pinouts of the kpd

    Keypad functionKeypad;

    char m_lastKey = '\0';

    //Pads
    const byte padPins[NUM_OF_PADS] = {
        FACE_PAD,
        TORSO_PAD,
        LEFT_PAD,
        RIGHT_PAD
    };
    int padValues[NUM_OF_PADS] = {0};
    bool padPressed[NUM_OF_PADS] = {false};
    bool padTriggered[NUM_OF_PADS] = {false};
    unsigned long m_lastHitTime[NUM_OF_PADS] = {0};

public:
    InputHandler();
    void init();
    void update();
    char getPlayerIdDigit();
    bool isNewPlayerPressed();
    bool isConfirmPressed();
    bool isResetPressed();
    bool isPadHit(Pad padId);
};
