#define TAG "NETWORK_MANAGER"

#include "Logger.h"
#include "NetworkManager.h"

void NetworkManager::init()
{
    //WiFi Connection
    WiFi.disconnect(true);
    delay(100);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    m_lastWifiConnectionAttemptTime = millis();
    Serial.print("Connecting to Wi-Fi---");
    int wifiConnectAttempts = 0;
    while (WiFi.status() != WL_CONNECTED && wifiConnectAttempts < 5){
    Serial.print(".");
    // Serial.print(wifiConnectAttempts);
    delay(1000);
    wifiConnectAttempts++;
    }

    m_isWifiConnected = (WiFi.status() == WL_CONNECTED);
    if(m_isWifiConnected)
    {
        LOG_INFO(TAG, "WiFi Connected!");
        m_config.api_key = API_KEY;
        m_config.database_url = DATABASE_URL;

        m_auth.user.email = USER_EMAIL;
        m_auth.user.password = USER_PASSWORD;
        
        Firebase.begin(&m_config, &m_auth); 
        Firebase.reconnectNetwork(true);
        m_firebaseInitialized = true;
    }
    else
    {
    LOG_ERROR(TAG, "WiFi Connection FAILED!");
    }
}


void NetworkManager::update()
{
    m_isWifiConnected = (WiFi.status() == WL_CONNECTED);
    if(!m_isWifiConnected)
    {
        if(((millis() - m_lastWifiConnectionAttemptTime) > WIFI_RETRY_INTERVAL))    //Retry every 5 seconds
        {
            LOG_INFO(TAG, "WiFi Reconnect attempt... ");
            WiFi.reconnect();
            m_lastWifiConnectionAttemptTime = millis();
        }
        m_firebaseInitialized = false;
    } 

    if(m_isWifiConnected && !m_firebaseInitialized)
    {
        Firebase.begin(&m_config, &m_auth); 
        Firebase.reconnectWiFi(true);
        m_firebaseInitialized = true;
    }
}

void NetworkManager::syncLeaderboard(const char* name, int score)
{
    FirebaseJson newScore;
    newScore.set("name", name);
    newScore.set("score", score);
    m_scoreArray.add(newScore);

    if(!m_isWifiConnected || !Firebase.ready())
    {
        LOG_INFO(TAG, "Offline - Score stored locally");
        return;
    }

    FirebaseJsonArray leaderboard;
    
    Serial.printf("Get data... %s\n", Firebase.getArray(m_firebaseData, "/BlitzPad/") ? "ok" : m_firebaseData.errorReason().c_str());
    if (m_firebaseData.dataAvailable())
    {
        leaderboard = m_firebaseData.jsonArray();
    }
    else
    {
        LOG_INFO(TAG, "New Leaderboard created");
    }

    // Append locally saved data to leaderboard
    int localArraySize = m_scoreArray.size();
    for(int i = 0; i < localArraySize ; i++)
    {
        FirebaseJsonData data;
        m_scoreArray.get(data,i);

        if(!data.success)
        {
            continue;
        }

        FirebaseJson newEntry;
        newEntry.setJsonData(data.to<String>());
        FirebaseJsonData nameData, scoreData;
        newEntry.get(nameData, "name");
        newEntry.get(scoreData, "score");

        if(!scoreData.success || !nameData.success)
        {
            continue;
        }

        String newName = nameData.to<String>();
        int newScore = scoreData.to<int>();

        //check if score already exists in leaderboard
        bool nameFound = false;
        for(int j = 0; j < leaderboard.size(); j++)
        {
            FirebaseJsonData leaderboardJD;
            leaderboard.get(leaderboardJD, j);

            if(!leaderboardJD.success)
            {
                continue;
            }
            FirebaseJson leaderboardEntry;
            leaderboardJD.getJSON(leaderboardEntry);

            FirebaseJsonData leaderboardNameD, leaderboardScoreD;
            leaderboardEntry.get(leaderboardNameD, "name");
            leaderboardEntry.get(leaderboardScoreD, "score");

            if(!leaderboardNameD.success || !leaderboardScoreD.success)
            {
                continue;
            }

            String leaderboardName = leaderboardNameD.to<String>();
            int leaderboardScore = leaderboardScoreD.to<int>();

            if(leaderboardName == newName)
            {
                nameFound = true;
                //Replace existing score if new score is higher
                if(newScore > leaderboardScore)
                {
                    leaderboardEntry.set("score", newScore);
                    leaderboard.set(j, leaderboardEntry);
                }
                break;
            }

        }
        if(!nameFound)
        {
            leaderboard.add(newEntry);
        }
    }
    //sort and trim the leaderboard
    sortAndTrimScoreData(leaderboard);

    if( Firebase.set(m_firebaseData, F("/BlitzPad/"), leaderboard) )
    {
        m_scoreArray.clear();
        LOG_INFO(TAG, "Score data is set ...");
    }
    else
    {
        Serial.printf("Error: Failed to Set score data ...  :  %s\n", m_firebaseData.errorReason().c_str());
    }
}

void NetworkManager::sortAndTrimScoreData(FirebaseJsonArray& scoreData)
{
    LOG_INFO(TAG, "---scoreData to sort-----");
    scoreData.toString(Serial, true);
    LOG_INFO(TAG, "----------------------");
    FirebaseJsonData firstJD,nextJD;
    FirebaseJson firstJ;
    bool sorted = false;
    size_t scoreCount = scoreData.size();
    // LOG_INFO(scoreCount);
    do 
    {
        sorted = true;
        for (size_t i = 0; i < scoreCount - 1; i++)
        {
            char jsonPath[20];
            snprintf(jsonPath,sizeof(jsonPath), "[%d]/score", i);
            scoreData.get(firstJD, jsonPath);
            snprintf(jsonPath,sizeof(jsonPath), "[%d]/score", i + 1);
            scoreData.get(nextJD,jsonPath);
            // Serial.printf("-----first %d  second %d----",firstJD.to<int>(),nextJD.to<int>());
            if (firstJD.to<int>() < nextJD.to<int>())
            {
                LOG_INFO(TAG, "----sorting-----");
                scoreData.get(firstJD, i);
                scoreData.get(nextJD, i+1);
                if(!firstJD.success || !nextJD.success)
                {
                    sorted = false;
                    continue;
                }
                FirebaseJson obj1, obj2;
                firstJD.getJSON(obj1);
                nextJD.getJSON(obj2);
                scoreData.set(i, obj2);
                scoreData.set(i+1, obj1);
                sorted = false;
            }
        }
    // scoreData.toString(Serial, true);
    } while (!sorted);

    LOG_INFO(TAG, "n----sorted scoreData-----");
    scoreData.toString(Serial, true);
    LOG_INFO(TAG, "---------------------");

    while(scoreData.size() > 10)
    {
        scoreData.remove(10); // remove 11th element.
    }
}

