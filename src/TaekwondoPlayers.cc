#include "TaekwondoPlayers.h"

String TaekwondoPlayerService::getPlayerName(const String& playerId)
{
    auto it = playerIdMap.find(playerId);
    if(it != playerIdMap.end())
    {
        return it->second;
    }
    return "";
}

bool TaekwondoPlayerService::checkIfIdExists(const String& playerId)
{
    auto it = playerIdMap.find(playerId);
    if(it == playerIdMap.end())
    {
        return true;
    }
    return false;
}