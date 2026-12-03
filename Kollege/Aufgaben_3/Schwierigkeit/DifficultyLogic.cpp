// DifficultyLogic.cpp
// Umsetzung von Schwierigkeit und Spielerzahl. Beschreibung siehe DifficultyLogic.h.
#include "DifficultyLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Negative Faktoren ergeben keinen Sinn und zählen als 0
    double SafeFactor(float factor)
    {
        return factor > 0.0f ? static_cast<double>(factor) : 0.0;
    }

    // Kaufmännisch runden (x.5 aufwärts), mit Toleranz gegen Rechenungenauigkeit
    int RoundHalfUp(double value)
    {
        return static_cast<int>(std::floor(value + 0.5 + kRoundingTolerance));
    }

    // Abrunden, mit Toleranz gegen Rechenungenauigkeit (z.B. 10 * 0.7 = 6.9999)
    int RoundDown(double value)
    {
        return static_cast<int>(std::floor(value + kRoundingTolerance));
    }

    // Grundzahl mit Faktor skalieren. Ab Grundzahl 1 bleibt mindestens kMinScaledCount übrig.
    template <typename RoundFn>
    int ScaleCount(int base, float factor, RoundFn round)
    {
        if (base < kMinScaledCount)
        {
            return 0;
        }
        const int scaled = round(static_cast<double>(base) * SafeFactor(factor));
        return std::max(scaled, kMinScaledCount);
    }

    // Lockt diese Lärmquelle auf dieser Stufe überhaupt Gegner an?
    bool NoiseSourceAttracts(NoiseSource source, const DifficultyRow& d)
    {
        switch (source)
        {
        case NoiseSource::DrillPiton:
        case NoiseSource::Shot:
            return d.noiseDrillPitonShots;
        case NoiseSource::Hammer:
        case NoiseSource::Voice:
            return d.noiseHammerVoice;
        }
        return false; // unbekannter Wert
    }
}

float ScaledStaminaCost(float baseCost, const DifficultyRow& d)
{
    return baseCost * d.staminaCost;
}

float ScaledStaminaRecovery(float baseRecovery, const DifficultyRow& d)
{
    return baseRecovery * d.staminaRecovery;
}

float ScaledEnemyHealth(float baseHealth, const DifficultyRow& d, const PlayerCountRow& p)
{
    return baseHealth * d.enemyHealth * p.enemyHealth;
}

float ScaledEnemyDamage(float baseDamage, const DifficultyRow& d, const PlayerCountRow& p)
{
    return baseDamage * d.enemyDamage * p.enemyDamage;
}

int ScaledEnemyCount(int baseCount, const PlayerCountRow& p)
{
    return ScaleCount(baseCount, p.enemyCount, RoundHalfUp);
}

int ScaledCratePitons(int basePitons, const DifficultyRow& d)
{
    return ScaleCount(basePitons, d.cratePitons, RoundDown);
}

int ScaledCrateSupplies(int baseSupplies, const DifficultyRow& d)
{
    return ScaleCount(baseSupplies, d.crateSupplies, RoundDown);
}

float ScaledStormDuration(float baseSeconds, const DifficultyRow& d)
{
    return baseSeconds * d.stormDuration;
}

bool NoiseAttractsEnemy(float loudness01, float distanceM, NoiseSource source, const DifficultyRow& d)
{
    if (!NoiseSourceAttracts(source, d))
    {
        return false;
    }
    // NaN-Lautstärke zählt als leise, NaN-Abstand als unendlich weit weg
    const float loudness = loudness01 > 0.0f ? std::min(loudness01, 1.0f) : 0.0f;
    if (std::isnan(distanceM))
    {
        return false;
    }
    const float distance = std::max(distanceM, 0.0f);
    return distance < loudness * kMaxHearingRangeM;
}

const PlayerCountRow& RowForPlayers(const std::vector<PlayerCountRow>& rows, int players)
{
    // Unveränderliche Rückfall-Zeile, kein Zustand
    static const PlayerCountRow kNeutralRow{0, kNeutralFactor, kNeutralFactor, kNeutralFactor};

    const int wanted = std::clamp(players, kMinPlayers, kMaxPlayers);
    for (const PlayerCountRow& row : rows)
    {
        if (row.players == wanted)
        {
            return row;
        }
    }
    return kNeutralRow;
}
