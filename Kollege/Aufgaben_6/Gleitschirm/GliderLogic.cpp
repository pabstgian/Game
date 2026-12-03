// GliderLogic.cpp
// Umsetzung des Gleitschirms. Beschreibung siehe GliderLogic.h.
#include "GliderLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Wind entlang der Flugrichtung: nur NaN zählt als kein Wind. ±unendlich läuft durch die Formel
    // max(12 + Wind, 0) und gibt 0 bzw. +unendlich.
    float UsableWind(float windAlongMps)
    {
        return std::isnan(windAlongMps) ? 0.0f : windAlongMps;
    }

    // Abnutzung auf 0..1 begrenzen. NaN zählt als neu (0), wie ClampWear in WearLogic.cpp.
    float ClampGliderWear(float wear)
    {
        return wear > kNewWear ? std::min(wear, kBrokenWear) : kNewWear;
    }
}

bool CanOpenGlider(float freeFallM, float clearanceBelowM, bool packed, float wear)
{
    // Vergleiche mit NaN sind false: NaN bei Fall oder Luft öffnet nie. NaN-Abnutzung zählt als neu (GliderBroken).
    return freeFallM >= kGliderMinFreeFallM && clearanceBelowM >= kGliderMinClearanceM && packed && !GliderBroken(wear);
}

float GlideTime(float heightM)
{
    // NaN, 0, negativ und −unendlich: 0. +unendlich / 2 bleibt +unendlich (kein Boden: der Flug endet nie).
    if (!(heightM > 0.0f))
    {
        return 0.0f;
    }
    return heightM / kGliderSinkRateMps;
}

float GlideForwardSpeed(float windAlongMps)
{
    // 12 + Wind ist nie NaN (Wind nicht NaN, 12 endlich): −unendlich → 0, +unendlich → +unendlich
    return std::max(kGliderForwardSpeedMps + UsableWind(windAlongMps), kGliderMinForwardSpeedMps);
}

float GlideDistance(float heightM, float windAlongMps)
{
    // Beide Faktoren sind nie negativ und nie NaN, können aber +unendlich sein. 0 × unendlich wäre NaN:
    // darum gibt Tempo 0 (auch bei unendlicher Zeit) oder Zeit 0 (auch bei unendlichem Tempo) immer 0 m.
    const float speed = GlideForwardSpeed(windAlongMps);
    const float time = GlideTime(heightM);
    if (speed == 0.0f || time == 0.0f)
    {
        return 0.0f;
    }
    return speed * time;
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
    return wear >= kBrokenWear; // NaN: false, zählt als neu (wie WearLogic.h)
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
