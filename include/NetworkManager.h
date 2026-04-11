#pragma once


#include <Arduino.h>
#include <FirebaseESP32.h>
#include <WiFi.h>
#include <vector>

#include "BlitzConfig.h"

class NetworkManager
{
private:
    bool m_isWifiConnected = false;
    unsigned long m_lastWifiConnectionAttemptTime{};
    bool m_firebaseInitialized = false;
    FirebaseData m_firebaseData;
    FirebaseJsonArray m_scoreArray; 
    FirebaseAuth m_auth;
    FirebaseConfig m_config;

    void sortAndTrimScoreData(FirebaseJsonArray& scoreData);

public:
    void init();
    void update();

    void syncLeaderboard(const char* name, int score);
};