// RespawnLogic.cpp
// Umsetzung von Respawn im Lager. Beschreibung siehe RespawnLogic.h.
#include "RespawnLogic.h"

#include <algorithm>

int ClampCamp(int camp)
{
    return std::clamp(camp, kStartCamp, kLastCamp);
}

int TeamLastCamp(const std::vector<int>& highestCampPerPlayer)
{
    int last = kStartCamp;
    for (int camp : highestCampPerPlayer)
    {
        last = std::max(last, ClampCamp(camp));
    }
    return last;
}

int RespawnCamp(int teamLastCamp)
{
    return ClampCamp(teamLastCamp);
}

bool TeamWiped(const std::vector<bool>& alive)
{
    if (alive.empty())
    {
        return false;
    }
    return std::none_of(alive.begin(), alive.end(), [](bool isAlive) { return isAlive; });
}

int WaitingPlayerJoinCamp(int teamLastCampNow)
{
    return ClampCamp(teamLastCampNow);
}

bool WaitingPlayerCanJoin(int waitingAtCamp, int teamLastCampNow)
{
    return ClampCamp(teamLastCampNow) > ClampCamp(waitingAtCamp);
}
