// ColdLogic.cpp
// Umsetzung des Kälte-Systems. Beschreibung siehe ColdLogic.h.
#include "ColdLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Wert auf 0..1 begrenzen, NaN zählt als 0
    float Clamp01(float value)
    {
        return value > 0.0f ? std::min(value, 1.0f) : 0.0f;
    }

    // Körperwärme auf 0..100 begrenzen, NaN zählt als 0
    float ClampWarmth(float warmth)
    {
        return warmth > kMinWarmth ? std::min(warmth, kMaxWarmth) : kMinWarmth;
    }

    float AltitudeCold(float altitudeM)
    {
        const float share = (altitudeM - kColdStartAltitudeM) / (kSummitAltitudeM - kColdStartAltitudeM);
        return Clamp01(share) * kAltitudeColdAtSummit;
    }
}

float Coldness(const ColdInputs& in)
{
    float cold = AltitudeCold(in.altitudeM);
    cold += in.night ? kNightCold : 0.0f;
    cold += kWindCold * Clamp01(in.wind01);
    cold += in.storm ? kStormCold : 0.0f;
    cold += in.shade ? kShadeCold : 0.0f;
    cold += in.wet ? kWetCold : 0.0f;
    cold -= in.inSun ? kSunWarmth : 0.0f;
    return std::max(cold, 0.0f);
}

float WarmthAfter(float warmth, const ColdInputs& in, float dt, float difficultyColdMultiplier)
{
    const float current = ClampWarmth(warmth);
    const float seconds = std::max(dt, 0.0f);

    // Wärmequelle: statt Auskühlen, die stärkere zählt
    if (in.nearFire || in.inShelter)
    {
        const float warming = in.nearFire ? kFireWarmingPerSec : kShelterWarmingPerSec;
        return ClampWarmth(current + warming * seconds);
    }

    const float jacket = in.jacket ? kJacketCoolingFactor : 1.0f;
    const float difficulty = std::max(difficultyColdMultiplier, 0.0f);
    const float cooling = Coldness(in) * kCoolingPerColdPerSec * jacket * difficulty;
    return ClampWarmth(current - cooling * seconds);
}

float DrinkTea(float warmth)
{
    return ClampWarmth(ClampWarmth(warmth) + kTeaWarmth);
}

ColdEffects GetColdEffects(float warmth, bool gloves)
{
    ColdEffects effects{kNoEffect, kNoEffect, 0.0f};

    const float stiffBelow = gloves ? kStiffFingersBelowWithGloves : kStiffFingersBelow;
    if (warmth < stiffBelow)
    {
        effects.staminaCostMultiplier = kStiffStaminaMultiplier;
        effects.aimShakeMultiplier = kStiffAimMultiplier;
    }
    if (gloves)
    {
        effects.aimShakeMultiplier *= kGlovesAimMultiplier;
    }
    if (warmth < kFrostbiteBelow)
    {
        effects.frostbiteDamagePerSec = kFrostbiteDamagePerSec;
    }
    return effects;
}
