// RopeLogic.cpp
// Umsetzung der Seil-Logik (Schritte 3.2 und 3.3). Beschreibung siehe RopeLogic.h.
#include "RopeLogic.h"

#include <algorithm>
#include <cmath>

Vec3 ComputeRopeCorrection(Vec3 posA, Vec3 posB, float maxLength, float stiffness)
{
    const Vec3 noCorrection{0.0f, 0.0f, 0.0f};

    // Richtung von A nach B und Abstand
    const float dx = posB.x - posA.x;
    const float dy = posB.y - posA.y;
    const float dz = posB.z - posA.z;
    const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

    const float allowedLength = std::max(maxLength, 0.0f);

    // Im Rahmen, oder beide am gleichen Ort: nichts tun.
    // Die zweite Bedingung schützt vor einer Division durch 0 (z.B. bei maxLength = 0).
    if (distance <= allowedLength || distance < kRopeDistanceEpsilon)
    {
        return noCorrection;
    }

    // Um wie viel B zu weit weg ist, und welcher Anteil davon jetzt korrigiert wird
    const float excess = distance - allowedLength;
    const float pull = excess * std::clamp(stiffness, 0.0f, 1.0f);

    // Korrektur entlang der Linie B -> A (darum negativ), Länge = pull
    const float scale = -pull / distance;
    return Vec3{dx * scale, dy * scale, dz * scale};
}

float StaminaAfterCling(float stamina, float dt, float clingCostPerSec)
{
    const float safeDt = std::max(dt, 0.0f);
    const float safeCost = std::max(clingCostPerSec, 0.0f);
    return std::max(stamina - safeCost * safeDt, 0.0f);
}

bool CanKeepClinging(float stamina)
{
    return stamina > kMinStaminaToCling;
}
