#pragma once

#include <map>
#include <Arduino.h>

class TaekwondoPlayerService 
{
    public:
        String getPlayerName(const String& playerId);
        bool checkIfIdExists(const String& playerId);

    private:
        std::map<String, String> playerIdMap{
            {"001","Vivek"},
            {"002", "Wilma"},
            {"003", "Niklas"}
        };
};