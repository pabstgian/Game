// RopeOrderLogic.cpp
// Umsetzung der Reihenfolge am Seil. Beschreibung siehe RopeOrderLogic.h.
#include "RopeOrderLogic.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>

namespace
{
    // Wie viele Plätze überhaupt in Frage kommen: die kürzere der beiden Listen, höchstens so viele, wie int fasst
    int PlayerSlots(const std::vector<float>& heights, const std::vector<bool>& alive)
    {
        const std::size_t slots = std::min(heights.size(), alive.size());
        const std::size_t maxSlots = static_cast<std::size_t>(std::numeric_limits<int>::max());
        return static_cast<int>(std::min(slots, maxSlots));
    }

    // Höhe von Spieler index (0 <= index < PlayerSlots vorausgesetzt)
    float HeightOf(const std::vector<float>& heights, int index)
    {
        return heights[static_cast<std::size_t>(index)];
    }

    // Zählt Spieler index mit? Lebt und hat eine endliche Höhe (0 <= index < PlayerSlots vorausgesetzt).
    bool Counts(const std::vector<float>& heights, const std::vector<bool>& alive, int index)
    {
        return alive[static_cast<std::size_t>(index)] && std::isfinite(HeightOf(heights, index));
    }
}

int LeaderIndex(const std::vector<float>& heights, const std::vector<bool>& alive)
{
    int leader = kNoRopePlayer;
    const int slots = PlayerSlots(heights, alive);
    for (int i = 0; i < slots; ++i)
    {
        if (!Counts(heights, alive, i))
        {
            continue;
        }
        // Nur wer echt höher ist, löst ab: bei Gleichstand bleibt der kleinere Index Vorsteiger
        if (leader == kNoRopePlayer || HeightOf(heights, i) > HeightOf(heights, leader))
        {
            leader = i;
        }
    }
    return leader;
}

int LastIndex(const std::vector<float>& heights, const std::vector<bool>& alive)
{
    int last = kNoRopePlayer;
    const int slots = PlayerSlots(heights, alive);
    for (int i = 0; i < slots; ++i)
    {
        if (!Counts(heights, alive, i))
        {
            continue;
        }
        // Gleich hoch oder tiefer löst ab: bei Gleichstand wird der grössere Index Letzter
        if (last == kNoRopePlayer || HeightOf(heights, i) <= HeightOf(heights, last))
        {
            last = i;
        }
    }
    return last;
}

bool IsLastInRope(int playerIndex, const std::vector<float>& heights, const std::vector<bool>& alive)
{
    return playerIndex >= 0 && playerIndex == LastIndex(heights, alive);
}

bool IsLeader(int playerIndex, const std::vector<float>& heights, const std::vector<bool>& alive)
{
    return playerIndex >= 0 && playerIndex == LeaderIndex(heights, alive);
}

std::vector<int> RopeOrder(const std::vector<float>& heights, const std::vector<bool>& alive)
{
    std::vector<int> order;
    const int slots = PlayerSlots(heights, alive);
    for (int i = 0; i < slots; ++i)
    {
        if (Counts(heights, alive, i))
        {
            order.push_back(i);
        }
    }
    // Nur endliche Höhen, also eine saubere Ordnung. Stabil: gleich hoch bleibt der kleinere Index vorne.
    std::stable_sort(order.begin(), order.end(),
                     [&heights](int a, int b) { return HeightOf(heights, a) > HeightOf(heights, b); });
    return order;
}
