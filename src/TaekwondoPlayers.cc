#include "TaekwondoPlayers.h"


const Player TaekwondoPlayerService::playersList[]  = {
    // MAX 10 Characters for name & no 0's in the ID
    {"111","Vivek"},
    {"112", "Wilma"},
    {"113", "Niklas"}
};

bool TaekwondoPlayerService::getPlayerName(const char* playerId, char* outputPlayerName)
{
    for(const auto& player : playersList)
    {
        if(strcmp(player.id, playerId)  == 0)
        {
            strncpy(outputPlayerName, player.name, MAX_NAME_LEN);
            outputPlayerName[MAX_NAME_LEN - 1];
            return true;
        }
    }
    outputPlayerName[0] = '\0' ;
    return false;
}
