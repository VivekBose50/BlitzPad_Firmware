#pragma once

#include <Arduino.h>
#include "BlitzConfig.h"

struct Player
{
    char id[4];
    char name[MAX_NAME_LEN];
};



class TaekwondoPlayerService 
{
public:
    bool getPlayerName(const char* playerId, char* outputPlayerName);

private:
    static const Player playersList[];
};