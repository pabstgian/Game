// NaturalHazardLogic.cpp
// Umsetzung der Naturgefahren. Beschreibung siehe NaturalHazardLogic.h.
#include "NaturalHazardLogic.h"

#include "../../Aufgaben_4/Abnutzung/WearLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Würfeln mit Roll, aber Chance 0 (oder weniger, NaN) trifft nie und Chance 1 (oder mehr) immer
    bool RollChance(float chance, float random01)
    {
        if (!(chance > kHazardNoChance)) // NaN besteht den Vergleich nicht
        {
            return false;
        }
        if (chance >= kHazardSureChance)
        {
            return true;
        }
        return Roll(chance, random01);
    }

    // Ausdauer negativ oder NaN zählt als 0
    float SafeStamina(float stamina)
    {
        return stamina > kHazardMinStamina ? stamina : kHazardMinStamina;
    }

    // Kosten pro Sekunde negativ oder NaN zählen als 0
    float SafeCostPerSec(float costPerSec)
    {
        return costPerSec > kAvalancheMinClingCostPerSec ? costPerSec : kAvalancheMinClingCostPerSec;
    }

    // Reicht die Ausdauer, um sich durch die ganze Lawine festzukrallen?
    bool ClingLasts(float safeStamina, float totalCost)
    {
        return std::isfinite(totalCost) && safeStamina + kHazardStaminaTolerance >= totalCost;
    }
}

// ---- Steinschlag -----------------------------------------------------------

float RockfallDamage(bool hasHelmet, bool inCover, float protectionFactor)
{
    if (inCover)
    {
        return kRockfallCoverDamage;
    }
    if (!hasHelmet)
    {
        return kRockfallDamage;
    }
    // NaN zählt als Standardfaktor, sonst auf 0..1 begrenzt (auch ±unendlich)
    const float factor = std::isnan(protectionFactor)
                             ? kRockfallProtectionFactor
                             : std::clamp(protectionFactor, kRockfallMinProtectionFactor, kRockfallMaxProtectionFactor);
    return kRockfallDamage * factor;
}

bool RockfallHits(bool inCover, float random01)
{
    return !inCover && RollChance(kRockfallHitChance, random01);
}

// ---- Brüchiger Fels --------------------------------------------------------

float BrittleHoldChance(const DifficultyRow& d)
{
    const float chance = kBrittleHoldBaseChance * d.brittleRock;
    if (!(chance > kHazardNoChance)) // Faktor 0, negativ oder NaN
    {
        return kHazardNoChance;
    }
    return std::min(chance, kHazardSureChance); // unendlich: 1
}

bool BrittleHoldBreaks(const DifficultyRow& d, float random01)
{
    return RollChance(BrittleHoldChance(d), random01);
}

// ---- Eisbruch --------------------------------------------------------------

float IceScrewHoldChance(bool iceBreaking)
{
    return iceBreaking ? kIceScrewHoldChanceBreaking : kIceScrewHoldChanceSolid;
}

bool IceScrewHolds(bool iceBreaking, float random01)
{
    return RollChance(IceScrewHoldChance(iceBreaking), random01);
}

// ---- Lawine ----------------------------------------------------------------

AvalancheResult Avalanche(bool secured, bool clinging, float stamina, float& staminaAfter, float clingCostPerSec)
{
    const float safeStamina = SafeStamina(stamina);
    staminaAfter = safeStamina;
    if (secured)
    {
        return AvalancheResult::Holds; // gesichert kostet nichts zusätzlich
    }
    if (!clinging)
    {
        return AvalancheResult::Swept;
    }

    const float cost = AvalancheClingCost(clingCostPerSec);
    if (ClingLasts(safeStamina, cost))
    {
        // Nie unter 0 (Toleranz), und unendlich minus endlich bleibt unendlich
        staminaAfter = std::max(safeStamina - cost, kHazardMinStamina);
        return AvalancheResult::Holds;
    }
    staminaAfter = kHazardMinStamina; // beim Festkrallen aufgebraucht
    return AvalancheResult::Swept;
}

float AvalancheClingCost(float clingCostPerSec)
{
    return SafeCostPerSec(clingCostPerSec) * kAvalancheDurationS;
}

float AvalancheClingSeconds(float stamina, float clingCostPerSec)
{
    const float safeStamina = SafeStamina(stamina);
    const float costPerSec = SafeCostPerSec(clingCostPerSec);
    const float totalCost = AvalancheClingCost(costPerSec);
    if (ClingLasts(safeStamina, totalCost))
    {
        return kAvalancheDurationS;
    }
    if (!std::isfinite(totalCost))
    {
        return kAvalancheNoClingS; // unendliche Kosten: sofort loslassen, wie in Avalanche (auch kein inf / inf)
    }
    // Hier sind Ausdauer und Kosten endlich und costPerSec > 0 (sonst wären die Kosten 0 und es würde reichen)
    return std::min(safeStamina / costPerSec, kAvalancheDurationS);
}

Piton AvalanchePiton(const Piton& p)
{
    return ApplyFall(p);
}

float AvalancheFallDistanceM(AvalancheResult result)
{
    switch (result)
    {
    case AvalancheResult::Swept:
        return kAvalancheSweptFallM;
    case AvalancheResult::Holds:
        return kAvalancheHeldFallM;
    }
    return kAvalancheHeldFallM; // unbekannter Wert
}

// ---- Beben -----------------------------------------------------------------

float QuakeSlipChance(bool secured, bool clinging)
{
    return (secured || clinging) ? kQuakeHeldSlipChance : kQuakeSlipChance;
}

bool QuakeSlips(bool secured, bool clinging, float random01)
{
    return RollChance(QuakeSlipChance(secured, clinging), random01);
}
