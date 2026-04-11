#pragma once

#include <Arduino.h>


#if LOG_LEVEL >= 2
    #define LOG_INFO(TAG, message, ...) \
    do{ \
    Serial.print("[INFO]: ["); \
    Serial.print( TAG "]: "); \
    Serial.printf( message, ##__VA_ARGS__); \
    Serial.println(); \
}while(0)

#else
    #define LOG_INFO(TAG, message, ...)
#endif

#if LOG_LEVEL >= 1
    #define LOG_ERROR(TAG, message, ...) \
    do{ \
    Serial.print("[ERROR]: ["); \
    Serial.printf(TAG "]: "); \
    Serial.printf(message, ##__VA_ARGS__); \
    Serial.println(); \
}while(0)
#else
    #define LOG_ERROR(TAG, message, ...)
#endif
