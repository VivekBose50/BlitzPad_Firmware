#define TAG "INPUT_HANDLER"

#include "Logger.h"
#include "InputHandler.h"



InputHandler::InputHandler() : numberKeypad( makeKeymap(nKeys), nRowPins, nColPins, 3, 3 ), functionKeypad( makeKeymap(fKeys), fRowPins, fColPins, 3, 1 )
{
}

void InputHandler::init()
{
    for(const byte pad : padPins)
    {
        pinMode(pad, INPUT_PULLUP);
    }
    
}

void InputHandler::update()
{
    //Keypad logic
    m_lastKey = '\0';
    char functionKey = functionKeypad.getKey();
    if(functionKey)
    {
        m_lastKey = functionKey;
    }
    else
    {
        char numberKey = numberKeypad.getKey();
        if(numberKey)
        {
            m_lastKey = numberKey;
        }
    }

    //Pad logic
    for(int i = 0 ; i < NUM_OF_PADS ; i++)
    {
        int padValue = analogRead(padPins[i]);
        padValues[i] = padValue;

        bool isPressed = (padValue < PAD_THRESHOLD[i]);

        //detect hit event
        if(isPressed && !padPressed[i] && ((millis() - m_lastHitTime[i]) > PAD_STRIKE_DEBOUNCE_MS))
        {
            padTriggered[i] = true;
            m_lastHitTime[i] = millis();
        }
        else
        {
            padTriggered[i] = false;
        }
        padPressed[i] = isPressed;
    }
}

bool InputHandler::isNewPlayerPressed()
{
    return m_lastKey == 'N';
}

bool InputHandler::isConfirmPressed()
{
    return m_lastKey == '>';
}

bool InputHandler::isResetPressed() 
{
    return m_lastKey == 'X';
}

bool InputHandler::isPadHit(Pad padId)
{
    int padIndex = static_cast<int>(padId);
    return padTriggered[padIndex];
}

char InputHandler::getPlayerIdDigit()
{
    if(m_lastKey >= '0' && m_lastKey <= '9')
    {
        return m_lastKey;
    }
    return '\0';
}
