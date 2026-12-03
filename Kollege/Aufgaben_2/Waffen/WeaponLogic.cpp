// WeaponLogic.cpp
// Umsetzung der Waffen-Logik. Beschreibung siehe WeaponLogic.h.
#include "WeaponLogic.h"

#include <algorithm>

float BreathHoldCost(float seconds)
{
    // NaN besteht den Vergleich nicht und kostet darum nichts
    if (!(seconds > 0.0f))
    {
        return 0.0f;
    }
    return std::min(seconds, kBreathHoldMaxSec) * kBreathHoldCostPerSec;
}

bool CanFire(const WeaponSpec& w, float stamina, bool secured, int ammo)
{
    const bool hasAmmo = ammo > 0;
    const bool needsSecuring = w.hands >= kTwoHanded || w.usableOnlyWhenSecured;
    const bool handsOk = !needsSecuring || secured;
    const bool staminaOk = stamina >= w.staminaPerShot;
    return hasAmmo && handsOk && staminaOk;
}

bool CanReload(const WeaponSpec& w, bool secured)
{
    return !w.reloadOnlyWhenSecured || secured;
}

float ReloadTime(const WeaponSpec& w, bool secured)
{
    return secured ? w.reloadTime : w.reloadTime * kHangingReloadFactor;
}

bool IsJammed(float wear, float jamThreshold)
{
    return wear >= jamThreshold;
}
