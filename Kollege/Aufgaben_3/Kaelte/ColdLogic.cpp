// ColdLogic.cpp
// Umsetzung des Kälte-Systems. Beschreibung siehe ColdLogic.h.
#include "ColdLogic.h"

#include <algorithm>

namespace
{
    // Wert auf 0..1 begrenzen, NaN zählt als 0
    float Clamp01(float value)
    {
        return value > 0.0f ? std::min(value, 1.0f) : 0.0f;
    }

    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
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

    // Anteil für Nacht, Schatten und Nässe: kBelowCloudsShare unter den Wolken, linear bis 1 über den Wolken
    float WeatherShare(float altitudeM)
    {
        const float through = Clamp01((altitudeM - kCloudBottomM) / (kCloudTopM - kCloudBottomM));
        return kBelowCloudsShare + (1.0f - kBelowCloudsShare) * through;
    }

    // Stärkste Wärmequelle pro Sekunde, 0 ohne Wärmequelle
    float WarmingPerSec(const ColdInputs& in, float coldness)
    {
        if (in.nearFire)
        {
            return kFireWarmingPerSec;
        }
        if (in.inShelter)
        {
            return kShelterWarmingPerSec;
        }
        if (in.inSun && coldness <= 0.0f)
        {
            return kSunWarmingPerSec;
        }
        return 0.0f;
    }
}

float Coldness(const ColdInputs& in)
{
    float cold = AltitudeCold(in.altitudeM);

    float weather = 0.0f;
    weather += in.night ? kNightCold : 0.0f;
    weather += in.shade ? kShadeCold : 0.0f;
    weather += in.wet ? kWetCold : 0.0f;
    cold += WeatherShare(in.altitudeM) * weather;

    // Der Sturm enthält den Wind
    cold += in.storm ? kStormCold : kWindCold * Clamp01(in.wind01);

    cold -= in.inSun ? kSunWarmth : 0.0f;
    return std::max(cold, 0.0f);
}

float WarmthAfter(float warmth, const ColdInputs& in, float dt, float difficultyColdMultiplier)
{
    const float current = ClampWarmth(warmth);
    const float seconds = NonNegative(dt);
    const float coldness = Coldness(in);

    const float warming = WarmingPerSec(in, coldness);
    if (warming > 0.0f)
    {
        return ClampWarmth(current + warming * seconds);
    }

    const float cooling =
        coldness * kCoolingPerColdPerSec * NonNegative(in.jacketFactor) * NonNegative(difficultyColdMultiplier);
    return ClampWarmth(current - cooling * seconds);
}

float DrinkTea(float warmth)
{
    return ClampWarmth(ClampWarmth(warmth) + kTeaWarmth);
}

ColdEffects GetColdEffects(float warmth, bool gloves)
{
    const float w = ClampWarmth(warmth);
    ColdEffects effects{kNoEffect, kNoEffect, 0.0f, kStageWarm};

    if (w < kFreezingBelow)
    {
        effects.stage = kStageFreezing;
    }
    const float stiffBelow = gloves ? kStiffFingersBelowWithGloves : kStiffFingersBelow;
    if (w < stiffBelow)
    {
        effects.staminaCostMultiplier = kStiffStaminaMultiplier;
        effects.aimShakeMultiplier = kStiffAimMultiplier;
        effects.stage = kStageStiffFingers;
    }
    if (gloves)
    {
        effects.aimShakeMultiplier *= kGlovesAimMultiplier;
    }
    if (w < kFrostbiteBelow)
    {
        effects.frostbiteDamagePerSec = kFrostbiteDamagePerSec;
        effects.stage = kStageFrostbite;
    }
    return effects;
}
