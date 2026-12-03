// WearLogic.cpp
// Umsetzung von Abnutzung und Reparatur. Beschreibung siehe WearLogic.h.
#include "WearLogic.h"

#include <algorithm>

namespace
{
    // Abnutzung auf 0..1 begrenzen, NaN zählt als 0
    float ClampWear(float wear)
    {
        return wear > kNewWear ? std::min(wear, kBrokenWear) : kNewWear;
    }

    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }
}

float WearAfterUse(float wear, const WearRow& row, int uses)
{
    const float count = static_cast<float>(std::max(uses, 0));
    return ClampWear(ClampWear(wear) + count * NonNegative(row.wearPerUse));
}

float WearEffectShare(float wear, const WearRow& row)
{
    const float span = kBrokenWear - row.effectFrom;
    if (!(span > 0.0f))
    {
        return 0.0f; // WirkungAb 1 oder mehr: wirkt nie
    }
    const float share = (ClampWear(wear) - row.effectFrom) / span;
    return share > 0.0f ? std::min(share, 1.0f) : 0.0f;
}

float CramponSlipChance(float wear, const WearRow& row)
{
    return WearEffectShare(wear, row) * row.effectMax;
}

float KnifeCutTimeFactor(float wear, const WearRow& row)
{
    return kNoFactor + WearEffectShare(wear, row) * row.effectMax;
}

float RopeBreakChance(float wear, const WearRow& row)
{
    return WearEffectShare(wear, row) * row.effectMax;
}

float Repair(float wear, bool inCamp)
{
    return inCamp ? kNewWear : ClampWear(wear);
}

float BrokenFindWear(const WearRow& row)
{
    return ClampWear(row.brokenFindStart);
}

bool Roll(float chance, float random01)
{
    return random01 < chance; // NaN auf einer Seite: false
}

float WeaponJamChance(float wear, const WearRow& row)
{
    return WearEffectShare(wear, row) * row.effectMax;
}
