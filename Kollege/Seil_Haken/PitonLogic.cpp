// PitonLogic.cpp
// Umsetzung der Haken-Logik (Schritte 4.1 und 4.4). Beschreibung siehe PitonLogic.h.
#include "PitonLogic.h"

#include <algorithm>
#include <cmath>

Piton NewPiton(float randomValue01, bool brittleRock)
{
    if (brittleRock)
    {
        return Piton{kBrittleRockFalls, false};
    }

    // NaN und Werte ausserhalb 0..1 abfangen (NaN besteht den Vergleich >= 0 nicht)
    float r = randomValue01;
    if (!(r >= 0.0f))
    {
        r = 0.0f;
    }
    r = std::min(r, 1.0f);

    // Gleich grosse Abschnitte pro Haltbarkeit. r = 1.0 gehört noch zum letzten Abschnitt.
    const int choices = kMaxFalls - kMinFalls + 1;
    const int step = std::min(static_cast<int>(std::floor(r * static_cast<float>(choices))), choices - 1);

    return Piton{kMinFalls + step, false};
}

Piton ApplyFall(Piton p)
{
    p.fallsLeft = std::max(p.fallsLeft - 1, 0);
    if (p.fallsLeft <= kWarningFallsLeft)
    {
        p.bent = true;
    }
    return p;
}

bool PitonBroke(const Piton& p)
{
    return p.fallsLeft <= 0;
}

bool PitonHoldsFall(const Piton& before)
{
    return before.fallsLeft >= 1;
}

bool PitonWarning(const Piton& p)
{
    return !PitonBroke(p) && (p.bent || p.fallsLeft <= kWarningFallsLeft);
}

bool CanPlacePiton(int pitonsHeld, bool onRockOrCrack)
{
    return onRockOrCrack && pitonsHeld > 0;
}

bool CanTakePiton(int pitonsHeld)
{
    return pitonsHeld >= 0 && pitonsHeld < kMaxPitonsPerPerson;
}

bool CanRemovePiton(bool isLastInRope)
{
    return isLastInRope;
}
