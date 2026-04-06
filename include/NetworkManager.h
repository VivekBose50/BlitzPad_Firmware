#pragma once


#include <Arduino.h>
#include <FirebaseESP32.h>
#include <WiFi.h>      

#include "BlitzConfig.h"

class NetworkManager
{
private:
    bool m_isWifiConnected = false;
    FirebaseData m_firebaseData;
    FirebaseJsonArray m_scoreArray; 
    FirebaseAuth m_auth;
    FirebaseConfig m_config;

    void sortAndTrimScoreData(FirebaseJsonArray& scoreData);

public:
    void init();
    void update();

    void syncLeaderboard(const String& name, int score);
};