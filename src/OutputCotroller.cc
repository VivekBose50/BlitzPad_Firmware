#define TAG "OUTPUT_CONTROLLER"

#include "OutputController.h"
#include "Logger.h"

void OutputController::init()
{
    LOG_INFO(TAG, "Initializing....");
    initLED();
    initLCD();
    initSound();
}

void OutputController::initLED()
{
    LOG_INFO(TAG, "Initializing LED....");
    // tell FastLED there's 60 padLED on pin 32 FaceLED
    FastLED.addLeds<NEOPIXEL, 32>(FaceLED, NUM_LEDS_PER_STRIP);
    // tell FastLED there's 60 padLED on pin 33 TorsoLED
    FastLED.addLeds<NEOPIXEL, 33>(TorsoLED, NUM_LEDS_PER_STRIP);
    // tell FastLED there's 60 padLED on pin 25 LeftLED
    FastLED.addLeds<NEOPIXEL, 25>(LeftLED, NUM_LEDS_PER_STRIP);
    // tell FastLED there's 60 padLED on pin 26 RightLED
    FastLED.addLeds<NEOPIXEL, 26>(RightLED, NUM_LEDS_PER_STRIP);
}

void OutputController::initLCD()
{
    LOG_INFO(TAG, "Initializing LCD....");

    Wire.begin(SDA_P, SCL_P); // attach the IIC pin
    lcd.init();               // LCD driver initialization
    lcd.backlight();          // Open the backlight
}

bool OutputController::initSound()
{
    LOG_INFO(TAG, "Initializing DFPlayer ...");
    delay(500);
    Serial1.begin(9600, SERIAL_8N1, /*rx =*/D3, /*tx =*/D2);
    delay(1000); // Startup Delay

    for (int i = 0; i < MAX_DFPLAYER_RETRIES; i++)
    {
        if (!myDFPlayer.begin(Serial1, /*isACK = */ false, /*doReset = */ true))
        {
            LOG_ERROR(TAG, "DFPlayer Failed");
            delay(500);
            myDFPlayer.reset(); // Reset the module
        }
        else
        {
            LOG_INFO(TAG, "DFPlayer Mini online.");
            //----Set volume----
            myDFPlayer.volume(GAME_VOLUME);
            // myDFPlayer.volumeUp(); //Volume Up
            // myDFPlayer.volumeDown(); //Volume Down

            //----Set different EQ----
            //  myDFPlayer.EQ(DFPLAYER_EQ_NORMAL);
            //  myDFPlayer.EQ(DFPLAYER_EQ_POP);
            //  myDFPlayer.EQ(DFPLAYER_EQ_ROCK);
            //  myDFPlayer.EQ(DFPLAYER_EQ_JAZZ);
            //  myDFPlayer.EQ(DFPLAYER_EQ_CLASSIC);
            myDFPlayer.EQ(DFPLAYER_EQ_BASS);
            myDFPlayer.outputDevice(DFPLAYER_DEVICE_SD);
            //----Mp3 control----
            //  myDFPlayer.sleep();     //sleep
            //  myDFPlayer.reset();     //Reset the module
            //  myDFPlayer.enableDAC();  //Enable On-chip DAC
            //  myDFPlayer.disableDAC();  //Disable On-chip DAC
            //  myDFPlayer.outputSetting(true, 15); //output setting, enable the output and set the gain to 15

            // myDFPlayer.setTimeOut(500); //Set serial communictaion time out 500ms
            myDFPlayer.play(1);
            return true;
        }
    }
    return false;
}

void OutputController::update(BlitzGameEngine &game)
{
    // State change updates
    if (game.getGameState() != lastGameState)
    {
        lastGameState = game.getGameState();
        switch (lastGameState)
        {
        case GameState::ENTER_ID:
            showEnterPlayerIdUI();
            break;

        case GameState::READY:
            showReadyConfirmUI(game);
            break;

        case GameState::COUNTDOWN:
            showCountdownUI(game);
            break;

        case GameState::PLAYING:
            showPlayingBaseUI();
            m_lastTargetPad = Pad::NONE;
            break;

        case GameState::GAME_OVER:
            showGameOverUI(game);
            clearAllLEDs();
            break;
        }
    }
    // Continuous updates
    if (game.getGameState() == GameState::ENTER_ID)
    {
        showEnteredIdValue(game);
    }
    else if (game.getGameState() == GameState::COUNTDOWN)
    {
        showCountdownUI(game);
    }
    else if (game.getGameState() == GameState::PLAYING)
    {
        updatePlayingUI(game);
        updateLEDs(game);
    }
    auto sound = game.consumeSoundEvent();
    if (sound != SoundEvent::NONE)
    {
        playSound(sound);
    }
    updateSoundPlay();
}

void OutputController::showEnterPlayerIdUI()
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ENTER ID:       ");
}

void OutputController::showReadyConfirmUI(BlitzGameEngine &game)
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Hi ");
    lcd.print(game.getPlayerName());
    lcd.setCursor(0, 1);
    lcd.print("PRESS > to BEGIN");
}

void OutputController::showCountdownUI(BlitzGameEngine &game)
{
    int countDownValue = game.getCountDownValue();
    if (countDownValue != m_lastCountdownValue)
    {
        LOG_INFO(TAG, "  LCD SHOW CountDown value %i", countDownValue);
        if (countDownValue > 0)
        {
            lcd.setCursor(0, 1);
            lcd.print("        ");
            lcd.print(countDownValue);
            lcd.print("       ");
        }
        else
        {
            lcd.setCursor(0, 0);
            lcd.print("   LET'S GO !!  ");
            lcd.setCursor(0, 1);
            lcd.print("                ");
        }
        m_lastCountdownValue = countDownValue;
    }
}
void OutputController::showPlayingBaseUI()
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("TIME:       X:  ");
    lcd.setCursor(0, 1);
    lcd.print("SCORE:          ");
}
void OutputController::showGameOverUI(BlitzGameEngine &game)
{
    int score = game.getGameScore();
    switch (game.getGameEndReason())
    {
    case GameEndReason::MISSED:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("   GAME OVER!!  ");
        lcd.setCursor(0, 1);
        lcd.print("SCORE =");
        lcd.print(score);
        lcd.print("       ");
        break;

    case GameEndReason::QUIT:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("  YOU EXITED!!  ");
        lcd.setCursor(0, 1);
        lcd.print("SCORE =");
        lcd.print(score);
        lcd.print("       ");
        break;

    case GameEndReason::TIME_UP_AVG_SCORE:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("  GOOD EFFORT!  ");
        lcd.setCursor(0, 1);
        lcd.print("SCORE =");
        lcd.print(score);
        lcd.print("       ");
        break;

    case GameEndReason::TIME_UP_LOW_SCORE:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("   TRY AGAIN!   ");
        lcd.setCursor(0, 1);
        lcd.print("SCORE =");
        lcd.print(score);
        lcd.print("       ");
        break;

    case GameEndReason::TIME_UP_HIGH_SCORE:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("  BRA JOBBAT!!  ");
        lcd.setCursor(0, 1);
        lcd.print("SCORE =");
        lcd.print(score);
        lcd.print("      ");
        break;

    case GameEndReason::NONE:
        LOG_ERROR(TAG, "Abnormal gameOver");
        break;
    }
}

void OutputController::showEnteredIdValue(BlitzGameEngine &game)
{
    lcd.setCursor(10, 0);
    lcd.print(game.getEnteredIdValue());
}

void OutputController::updatePlayingUI(BlitzGameEngine &game)
{
    char outputCharBuffer[6];

    // TIME
    snprintf(outputCharBuffer, sizeof(outputCharBuffer), "%4d", game.getTimeRemaining());
    lcd.setCursor(6, 0);
    lcd.print(outputCharBuffer);

    // MISSSED
    snprintf(outputCharBuffer, sizeof(outputCharBuffer), "%1d", game.getMissedValue());
    lcd.setCursor(15, 0);
    lcd.print(outputCharBuffer);

    // SCORE
    snprintf(outputCharBuffer, sizeof(outputCharBuffer), "%4d", game.getGameScore());
    lcd.setCursor(7, 1);
    lcd.print(outputCharBuffer);
}

void OutputController::setStripColor(Pad pad, CRGB color)
{
    switch (pad)
    {
    case Pad::FACE:
        fill_solid(FaceLED, NUM_LEDS_PER_STRIP, color);
        break;

    case Pad::TORSO:
        fill_solid(TorsoLED, NUM_LEDS_PER_STRIP, color);
        break;

    case Pad::LEFT:
        fill_solid(LeftLED, NUM_LEDS_PER_STRIP, color);
        break;

    case Pad::RIGHT:
        fill_solid(RightLED, NUM_LEDS_PER_STRIP, color);
        break;

    case Pad::NONE:
        return;
    }
}

void OutputController::updateLEDs(BlitzGameEngine &game)
{
    Pad targetPad = game.getTargetPad();
    if (targetPad != m_lastTargetPad)
    {
        if (m_lastTargetPad != Pad::NONE)
        {
            setStripColor(m_lastTargetPad, CRGB::Black);
        }
        setStripColor(targetPad, CRGB::Blue);
        m_lastTargetPad = targetPad;
        FastLED.show();
    }
}
void OutputController::clearAllLEDs()
{
    for (auto pad : ALL_PADS)
    {
        setStripColor(pad, CRGB::Black);
    }
    FastLED.show();
}

bool OutputController::isHighPrioritySound(SoundEvent sound)
{
    return (
            sound == SoundEvent::MISSED ||
            sound == SoundEvent::COUNTDOWN_3 ||
            sound == SoundEvent::COUNTDOWN_2 ||
            sound == SoundEvent::COUNTDOWN_1 ||
            sound == SoundEvent::COUNTDOWN_GO ||
            sound == SoundEvent::GAME_OVER_FAIL ||
            sound == SoundEvent::GAME_OVER_AVG ||
            sound == SoundEvent::GAME_OVER_HIGH);
}

void OutputController::playSound(SoundEvent sound)
{
    if (m_soundPlaying)
    {
        if (!isHighPrioritySound(sound))
        {
            return;
        }
    }

    switch (sound)
    {
    case SoundEvent::ENTER_CODE:
        myDFPlayer.play(4);
        m_soundDuration = 1000;
        break;

    case SoundEvent::READY:
        myDFPlayer.play(5); // are you ready?!!
        m_soundDuration = 2000;
        break;

    case SoundEvent::COUNTDOWN_3:
        myDFPlayer.play(15);
        m_soundDuration = 900;
        break;

    case SoundEvent::COUNTDOWN_2:
        myDFPlayer.play(16);
        m_soundDuration = 900;
        break;

    case SoundEvent::COUNTDOWN_1:
        myDFPlayer.play(17);
        m_soundDuration = 900;
        break;

    case SoundEvent::COUNTDOWN_GO:
        myDFPlayer.play(6);
        m_soundDuration = 900;
        break;

    case SoundEvent::MISSED:
        myDFPlayer.play(7); // oops
        m_soundDuration = 900;
        break;

    case SoundEvent::GAME_OVER_AVG:
        myDFPlayer.play(11); // Congratilations
        m_soundDuration = 3000;
        break;

    case SoundEvent::GAME_OVER_HIGH:
        myDFPlayer.play(12); // Hell yeaah!!
        m_soundDuration = 3000;
        break;

    case SoundEvent::GAME_OVER_FAIL:
        myDFPlayer.play(9);
        m_soundDuration = 3000;
        break;

    case SoundEvent::QUIT:
        myDFPlayer.play(8);
        m_soundDuration = 3000;
        break;

    case SoundEvent::NONE:
        break;
    }
    m_lastSoundStartTime = millis();
    m_soundPlaying = true;
}

void OutputController::updateSoundPlay()
{
    if (m_soundPlaying && ((millis() - m_lastSoundStartTime) > m_soundDuration))
    {
        m_soundPlaying = false;
    }
}