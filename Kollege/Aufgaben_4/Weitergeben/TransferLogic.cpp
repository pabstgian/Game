// TransferLogic.cpp
// Umsetzung von Items weitergeben. Beschreibung siehe TransferLogic.h.
#include "TransferLogic.h"

#include <cmath>

namespace
{
    float HandsFactor(Hands hands)
    {
        switch (hands)
        {
        case Hands::BothFree:
            return kBothHandsCatchFactor;
        case Hands::OneFree:
            return kOneHandCatchFactor;
        case Hands::NoneFree:
            return kNoHandCatchFactor;
        }
        return kNoHandCatchFactor; // unbekannter Wert
    }

    // Fang-Chance nur nach Entfernung (beide Hände frei, nach unten oder gleich hoch, kein Sturm)
    float DistanceChance(float distanceM)
    {
        const float distance = distanceM > 0.0f ? distanceM : 0.0f;
        if (distance > kMaxThrowDistanceM)
        {
            return 0.0f;
        }
        if (distance <= kSureCatchDistanceM)
        {
            return kCatchChanceNear;
        }
        const float share = (distance - kSureCatchDistanceM) / (kMaxThrowDistanceM - kSureCatchDistanceM);
        return kCatchChanceNear + (kCatchChanceFar - kCatchChanceNear) * share;
    }
}

bool CanSendOnRope(bool sameRope, bool senderSecured)
{
    return sameRope && senderSecured;
}

float RopeTransferTime(float distanceM)
{
    const float distance = distanceM > 0.0f ? distanceM : 0.0f; // NaN zählt als 0
    return distance / kRopeTransferSpeedMps;
}

float CatchChance(float distanceM, bool throwingUp, Hands receiverHands, bool storm,
                  bool throwerHanging, bool catchPressed)
{
    if (!catchPressed || std::isnan(distanceM))
    {
        return 0.0f;
    }
    float chance = DistanceChance(distanceM) * HandsFactor(receiverHands);
    chance *= throwingUp ? kThrowUpCatchFactor : 1.0f;
    chance *= storm ? kStormCatchFactor : 1.0f;
    chance *= throwerHanging ? kThrowFromHangingFactor : 1.0f;
    return chance;
}
