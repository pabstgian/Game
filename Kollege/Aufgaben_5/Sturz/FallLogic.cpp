// FallLogic.cpp
// Umsetzung von Fallhöhe, Aufprall-Schaden und Notfallschirm. Beschreibung siehe FallLogic.h.
#include "FallLogic.h"

namespace
{
    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }
}

float FallDistance(float heightAboveAnchorM, float slackM)
{
    return kFallDistanceFactor * NonNegative(heightAboveAnchorM) + NonNegative(slackM);
}

FallSeverity ClassifyFall(float fallDistanceM)
{
    if (fallDistanceM >= kHardFallFromM)
    {
        return FallSeverity::Hard;
    }
    if (fallDistanceM >= kMediumFallFromM)
    {
        return FallSeverity::Medium;
    }
    return FallSeverity::Light; // auch NaN
}

bool IsHardFall(FallSeverity severity)
{
    return severity == FallSeverity::Hard;
}

bool LoadsPiton(FallSeverity severity)
{
    return severity == FallSeverity::Medium || severity == FallSeverity::Hard;
}

float ImpactDamage(float freeFallM, bool parachuteOpened)
{
    if (parachuteOpened)
    {
        return 0.0f;
    }
    return NonNegative((freeFallM - kImpactSafeFallM) * kImpactDamagePerM);
}

float CaughtFallDamage(FallSeverity severity)
{
    return IsHardFall(severity) ? kHardCaughtFallDamage : 0.0f;
}

bool ParachuteCanOpen(float freeFallM)
{
    return freeFallM >= kParachuteMinFreeFallM;
}

bool IsDeadlyImpact(float freeFallM, bool parachuteOpened, float health)
{
    if (!(health > 0.0f))
    {
        return true;
    }
    return ImpactDamage(freeFallM, parachuteOpened) >= health;
}
