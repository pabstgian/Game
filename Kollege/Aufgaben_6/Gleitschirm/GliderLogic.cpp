// GliderLogic.cpp
// Umsetzung des Gleitschirms. Beschreibung siehe GliderLogic.h.
#include "GliderLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Wind entlang der Flugrichtung: NaN und ±unendlich zählen als kein Wind
    float UsableWind(float windAlongMps)
    {
        return std::isfinite(windAlongMps) ? windAlongMps : 0.0f;
    }

    // Abnutzung auf 0..1 begrenzen. NaN zählt als kaputt (wie GliderBroken).
    float ClampGliderWear(float wear)
    {
        if (std::isnan(wear))
        {
            return kBrokenWear;
        }
        return std::min(std::max(wear, kNewWear), kBrokenWear);
    }
}

bool CanOpenGlider(float freeFallM, float clearanceBelowM, bool packed, float wear)
{
    // Vergleiche mit NaN sind false: NaN bei Fall oder Luft öffnet nie, NaN-Abnutzung zählt als kaputt
    return freeFallM >= kGliderMinFreeFallM && clearanceBelowM >= kGliderMinClearanceM && packed && !GliderBroken(wear);
}

float GlideTime(float heightM)
{
    if (!std::isfinite(heightM) || heightM <= 0.0f)
    {
        return 0.0f;
    }
    return heightM / kGliderSinkRateMps;
}

float GlideForwardSpeed(float windAlongMps)
{
    return std::max(kGliderForwardSpeedMps + UsableWind(windAlongMps), kGliderMinForwardSpeedMps);
}

float GlideDistance(float heightM, float windAlongMps)
{
    // Beide Faktoren sind endlich und nie negativ: kein NaN, auch nicht bei 0 × riesig
    return GlideForwardSpeed(windAlongMps) * GlideTime(heightM);
}

float WallImpactDamage()
{
    return kGliderWallImpactDamage;
}

float WallImpactWear()
{
    return kGliderWallImpactWear;
}

bool GliderBroken(float wear)
{
    return !(wear < kBrokenWear); // NaN: true
}

GliderLanding LandGlider(GliderSurface surface, float wear)
{
    switch (surface)
    {
    case GliderSurface::Ledge:
    case GliderSurface::Ground:
        return GliderLanding{true, 0.0f, ClampGliderWear(wear)};
    case GliderSurface::Wall:
        break;
    }
    // Wand oder unbekannte Fläche
    return GliderLanding{false, WallImpactDamage(), WallImpactWear()};
}

bool CanRepackGlider(bool inCamp)
{
    return inCamp;
}
