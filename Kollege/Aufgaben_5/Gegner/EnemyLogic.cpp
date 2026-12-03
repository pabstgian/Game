// EnemyLogic.cpp
// Umsetzung der Gegner-Logik. Beschreibung siehe EnemyLogic.h.
#include "EnemyLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }

    // Abstand gemeldet (nicht negativ, nicht NaN) und höchstens range?
    bool Within(float distanceM, float rangeM)
    {
        return distanceM >= 0.0f && distanceM <= rangeM;
    }

    bool TimeUp(float phaseTime, float limit)
    {
        return phaseTime + kTimerTolerance >= limit;
    }

    template <typename StateT, typename PhaseT>
    StateT Enter(StateT s, PhaseT phase)
    {
        s.phase = phase;
        s.phaseTime = 0.0f;
        return s;
    }

    bool DiverIsAttacking(DiverPhase phase)
    {
        return phase == DiverPhase::Warning || phase == DiverPhase::Diving || phase == DiverPhase::Grabbing;
    }

    // Angriff vorbei: zurück zu Circling (oder in einen anderen Zustand) mit voller Pause
    DiverState EndAttack(DiverState s, DiverPhase next)
    {
        s = Enter(s, next);
        s.cooldownLeft = kDiverAttackCooldownS;
        return s;
    }
}

EnemyRow ScaledEnemyRow(const EnemyRow& row, const DifficultyRow& d, const PlayerCountRow& p)
{
    EnemyRow scaled = row;
    scaled.health = ScaledEnemyHealth(row.health, d, p);
    scaled.damage = ScaledEnemyDamage(row.damage, d, p);
    return scaled;
}

// ---- Sturzflieger ----------------------------------------------------------

DiverState Next(DiverState s, const DiverInputs& in, float dt, const EnemyRow& row)
{
    const float step = NonNegative(dt);
    s.phaseTime += step;
    s.cooldownLeft = NonNegative(s.cooldownLeft - step);

    if (Within(in.flareDistanceM, kFlareScareRangeM))
    {
        // Auch im Fleeing: die Flucht beginnt von vorn
        return DiverIsAttacking(s.phase) ? EndAttack(s, DiverPhase::Fleeing) : Enter(s, DiverPhase::Fleeing);
    }

    switch (s.phase)
    {
    case DiverPhase::Circling:
        if (s.cooldownLeft <= 0.0f && Within(in.targetDistanceM, row.perception))
        {
            return Enter(s, DiverPhase::Warning);
        }
        return s;
    case DiverPhase::Warning:
        return TimeUp(s.phaseTime, kDiverWarningTimeS) ? Enter(s, DiverPhase::Diving) : s;
    case DiverPhase::Diving:
        if (in.hit)
        {
            return EndAttack(s, DiverPhase::Stunned);
        }
        if (Within(in.targetDistanceM, row.attackDistance))
        {
            return Enter(s, DiverPhase::Grabbing);
        }
        if (!Within(in.targetDistanceM, row.perception))
        {
            return EndAttack(s, DiverPhase::Circling); // Ziel verloren
        }
        return s;
    case DiverPhase::Grabbing:
        return TimeUp(s.phaseTime, kDiverGrabTimeS) ? EndAttack(s, DiverPhase::Circling) : s;
    case DiverPhase::Stunned:
        return TimeUp(s.phaseTime, kDiverStunTimeS) ? Enter(s, DiverPhase::Circling) : s;
    case DiverPhase::Fleeing:
        return TimeUp(s.phaseTime, kDiverFleeTimeS) ? Enter(s, DiverPhase::Circling) : s;
    }
    return Enter(s, DiverPhase::Circling); // unbekannter Wert
}

// ---- Felskrabbler ----------------------------------------------------------

CrawlerState Next(CrawlerState s, const CrawlerInputs& in, float dt, const EnemyRow& row)
{
    if (s.phase == CrawlerPhase::Dead)
    {
        return s;
    }
    s.phaseTime += NonNegative(dt);

    if (s.phase == CrawlerPhase::PulledOff)
    {
        return TimeUp(s.phaseTime, kCrawlerPullOffTimeS) ? Enter(s, CrawlerPhase::Dead) : s;
    }
    if (in.harpoonHit)
    {
        return Enter(s, CrawlerPhase::PulledOff);
    }

    switch (s.phase)
    {
    case CrawlerPhase::Hidden:
        if (in.grabbed || (in.playerDistanceM >= 0.0f && in.playerDistanceM < kCrawlerRevealDistanceM))
        {
            return Enter(s, CrawlerPhase::Revealed);
        }
        return s;
    case CrawlerPhase::Revealed:
        if (!TimeUp(s.phaseTime, kCrawlerRevealTimeS))
        {
            return s;
        }
        return in.grabbed || Within(in.playerDistanceM, row.attackDistance) ? Enter(s, CrawlerPhase::Attacking)
                                                                             : Enter(s, CrawlerPhase::Retreating);
    case CrawlerPhase::Attacking:
        return TimeUp(s.phaseTime, kCrawlerAttackTimeS) ? Enter(s, CrawlerPhase::Retreating) : s;
    case CrawlerPhase::Retreating:
        return TimeUp(s.phaseTime, kCrawlerRetreatTimeS) ? Enter(s, CrawlerPhase::Hidden) : s;
    case CrawlerPhase::PulledOff:
    case CrawlerPhase::Dead:
        return s; // oben behandelt
    }
    return Enter(s, CrawlerPhase::Hidden); // unbekannter Wert
}

// ---- Seilnager -------------------------------------------------------------

GnawerState Next(GnawerState s, const GnawerInputs& in, float dt, const EnemyRow& row)
{
    const float step = NonNegative(dt);
    s.phaseTime += step;
    s.ropeDamageThisTick = 0.0f;

    if (s.phase == GnawerPhase::Fleeing)
    {
        return s;
    }
    if (in.hit || in.knife || Within(in.flareDistanceM, kFlareScareRangeM))
    {
        return Enter(s, GnawerPhase::Fleeing);
    }

    const bool atRope = Within(in.ropeDistanceM, row.attackDistance);
    switch (s.phase)
    {
    case GnawerPhase::Approaching:
        return atRope ? Enter(s, GnawerPhase::Gnawing) : s;
    case GnawerPhase::Gnawing:
        if (!atRope)
        {
            return Enter(s, GnawerPhase::Approaching);
        }
        s.ropeDamageThisTick = RopeDamageAfter(step, in.ropeProtector, row.damage);
        return s;
    case GnawerPhase::Fleeing:
        return s; // oben behandelt
    }
    return Enter(s, GnawerPhase::Approaching); // unbekannter Wert
}

float RopeDamageAfter(float seconds, bool hasRopeProtector, float damagePerSecond, float protectorFactor)
{
    const float damage = NonNegative(seconds) * NonNegative(damagePerSecond);
    return hasRopeProtector ? damage * NonNegative(protectorFactor) : damage;
}

bool RopeSnaps(float totalRopeDamage)
{
    return totalRopeDamage + kTimerTolerance >= kRopeSnapDamage;
}

// ---- Nest ------------------------------------------------------------------

NestState Next(NestState s, const NestInputs& in, float dt)
{
    s.spawnNow = false;
    if (s.destroyed || in.destroyed)
    {
        s.destroyed = true;
        return s;
    }
    s.sinceLastSpawn += NonNegative(dt);
    if (NestShouldSpawn(s.sinceLastSpawn, in.activeSpawned, s.destroyed))
    {
        s.spawnNow = true;
        s.sinceLastSpawn = 0.0f;
    }
    return s;
}

bool NestShouldSpawn(float secondsSinceLastSpawn, int activeSpawned, bool destroyed)
{
    return !destroyed && TimeUp(secondsSinceLastSpawn, kNestSpawnIntervalS) && activeSpawned < kNestMaxActive;
}

bool NestLootAvailable(const NestState& s)
{
    return s.destroyed;
}

// ---- Beute -----------------------------------------------------------------

int LootAmount(int min, int max, float random01)
{
    const int low = std::max(min, 0);
    const int high = std::max(max, low);
    float r = random01 > 0.0f ? random01 : 0.0f; // NaN zählt als 0
    r = std::min(r, 1.0f);
    // In double und long long rechnen, damit auch riesige Werte nicht überlaufen
    const double span = static_cast<double>(high) - static_cast<double>(low) + 1.0;
    const long long amount = static_cast<long long>(low) + static_cast<long long>(std::floor(static_cast<double>(r) * span));
    return static_cast<int>(std::min(amount, static_cast<long long>(high)));
}

std::vector<LootDrop> RollLoot(const EnemyRow& row, float random1, float random2)
{
    std::vector<LootDrop> drops;
    const int amount1 = LootAmount(row.lootMin1, row.lootMax1, random1);
    if (!row.loot1.empty() && amount1 > 0)
    {
        drops.push_back(LootDrop{row.loot1, amount1});
    }
    const int amount2 = LootAmount(row.lootMin2, row.lootMax2, random2);
    if (!row.loot2.empty() && amount2 > 0)
    {
        drops.push_back(LootDrop{row.loot2, amount2});
    }
    return drops;
}
