#pragma once

#include <Arduino.h>


//GAME CONFIG PARAMS
const int HIGH_SCORE_THRESHOLD = 40;
const int LOW_SCORE_THRESHOLD = 10;
const int NUM_OF_PADS = 4;
const int NUM_OF_LED_STRIPS = 4;
const int NUM_LEDS_PER_STRIP = 60;
const int GAME_VOLUME = 25;   //Set volume value (0~30).
const int GAME_DURATION = 2*60;  // Set to 2 minutes.
const int MAX_MISSES = 3;
const int PAD_STRIKE_DEBOUNCE_MS = 100;
const int PAD_THRESHOLD[NUM_OF_PADS] = {2000,2000,2000,2000};
const int MIN_ID = 200;
const int MAX_ID = 1000;
const int MAX_SET_ID_ATTEMPTS = 20;
const int MAX_DFPLAYER_RETRIES = 5;
const int DF_PLAYER_LATENCY = 300;
const int MAX_NAME_LEN = 10;
const int WIFI_RETRY_INTERVAL = 5000;  // 5 seconds

//I2C Pins for LCD Display
const byte SDA_P = 13;
const byte SCL_P = 14;

//pins for FastLED

//UART pins for DFPlayer
const byte D3 = 10; 
const byte D2 = 9;

// Pins for the pressure pad
const byte FACE_PAD = 34;
const byte TORSO_PAD = 35;
const byte LEFT_PAD = 36;
const byte RIGHT_PAD = 39;

// Insert Network credentials
static const char* WIFI_SSID = "...";
static const char* WIFI_PASSWORD = "...";

// Define the user Email and password that already registerd or added in project
static const char* USER_EMAIL = "...";
static const char* USER_PASSWORD = "...";

// Firebase project API Key
static const char* API_KEY = "...";

// RTDB URL
static const char* DATABASE_URL = "..." ;