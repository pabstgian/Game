// FixedRopeLogic.cpp
// Umsetzung von Fixseil und Steigklemme. Beschreibung siehe FixedRopeLogic.h.
#include "FixedRopeLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }
}

bool CanAnchorFixedRope(bool secured, int pitonsHeld)
{
    return secured && pitonsHeld >= kFixedRopeAnchorPitons;
}

float AscenderSpeed()
{
    return kClimbSpeedMps * kAscenderSpeedFactor;
}

float AscenderTime(float distanceM)
{
    return NonNegative(distanceM) / AscenderSpeed();
}

float AscenderStaminaCost(float distanceM, const StaminaRow& ascenderRow)
{
    return AscenderTime(distanceM) * NonNegative(ascenderRow.costPerSecond);
}

float FixedRopeLength(int rolls)
{
    return rolls > 0 ? static_cast<float>(rolls) * kFixedRopeRollLengthM : 0.0f;
}

int FixedRopeRollsNeeded(float distanceM)
{
    // Obergrenze, damit riesige Werte (und unendlich) keinen int-Überlauf geben
    constexpr float kMaxDistanceM = 1.0e6f;
    const float distance = std::min(NonNegative(distanceM), kMaxDistanceM);
    // Kleine Toleranz, damit 100.00001 m (Rundung in Unreal) nicht 3 Rollen braucht
    constexpr float kTolerance = 1e-4f;
    return static_cast<int>(std::ceil(distance / kFixedRopeRollLengthM - kTolerance));
}

bool BackWithinAMinute(float distanceM)
{
    return AscenderTime(distanceM) < kBackToTeamLimitS;
}
