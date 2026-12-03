// LineLogic.cpp
// Umsetzung von Harpunen-Leine und Enterhaken. Beschreibung siehe LineLogic.h.
#include "LineLogic.h"

namespace
{
    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }
}

bool CanSpanLine(float distanceM, bool anchorAIsRock, bool anchorBIsRock)
{
    return anchorAIsRock && anchorBIsRock && distanceM > 0.0f && distanceM <= kMaxLineLengthM;
}

bool HasBoltsForLine(int boltsHeld, bool ownPitonAsFirstAnchor)
{
    const int needed = ownPitonAsFirstAnchor ? kBoltsPerLine - 1 : kBoltsPerLine;
    return boltsHeld >= needed;
}

bool LineHolds(int playersOnLine)
{
    return playersOnLine <= kMaxPlayersOnLine;
}

LineUse ClassifyLine(float slopeDegrees)
{
    if (slopeDegrees > kZiplineMinSlopeDeg)
    {
        return LineUse::Zipline;
    }
    if (slopeDegrees >= -kTraverseMaxSlopeDeg && slopeDegrees <= kTraverseMaxSlopeDeg)
    {
        return LineUse::Traverse;
    }
    return LineUse::Unusable; // steil aufwärts oder NaN
}

float LineTravelTime(float lengthM, LineUse use)
{
    const float length = NonNegative(lengthM);
    switch (use)
    {
    case LineUse::Zipline:
        return length / kZiplineSpeedMps;
    case LineUse::Traverse:
        return length / kTraverseSpeedMps;
    case LineUse::Unusable:
        return kLineNotUsable;
    }
    return kLineNotUsable; // unbekannter Wert
}

float LineStaminaPerSecond(LineUse use)
{
    switch (use)
    {
    case LineUse::Zipline:
        return kZiplineStaminaPerSec;
    case LineUse::Traverse:
        return kTraverseStaminaPerSec;
    case LineUse::Unusable:
        return 0.0f;
    }
    return 0.0f;
}

float LineStaminaCost(float lengthM, LineUse use)
{
    const float time = LineTravelTime(lengthM, use);
    return time > 0.0f ? time * LineStaminaPerSecond(use) : 0.0f;
}

bool CanShootOnLine(LineUse use)
{
    switch (use)
    {
    case LineUse::Zipline:
        return kCanShootOnZipline;
    case LineUse::Traverse:
        return kCanShootOnTraverse;
    case LineUse::Unusable:
        return false; // man ist gar nicht auf der Leine
    }
    return false;
}

bool CanRetrieveBolt(float distanceM, int boltsHeld)
{
    return distanceM >= 0.0f && distanceM <= kBoltRetrieveRangeM && boltsHeld >= 0 && boltsHeld < kMaxBoltsHeld;
}

bool CanGrapple(float distanceM, bool targetIsLedge)
{
    return targetIsLedge && distanceM > 0.0f && distanceM <= kGrappleRangeM;
}

float GrappleTime(float distanceM)
{
    return NonNegative(distanceM) / kGrappleSpeedMps;
}

float GrappleStaminaCost()
{
    return kGrappleStaminaCost;
}
