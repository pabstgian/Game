// WeatherDirectorLogic.cpp
// Umsetzung der Wetter-Regie. Beschreibung siehe WeatherDirectorLogic.h.
#include "WeatherDirectorLogic.h"

#include "../../Aufgaben_3/Schwierigkeit/DifficultyLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }

    // 1 − (1 − Chance pro Minute)^(Sekunden / 60)
    float ChanceForInterval(float perMinute, float intervalS)
    {
        const float interval = NonNegative(intervalS);
        if (interval <= 0.0f)
        {
            return 0.0f;
        }
        const double minutes = static_cast<double>(interval) / static_cast<double>(kSecondsPerMinute);
        return static_cast<float>(1.0 - std::pow(1.0 - static_cast<double>(perMinute), minutes));
    }

    bool InWindow(float hours, float startH, float endH)
    {
        return hours >= startH && hours < endH;
    }

    bool IsNight(float hours)
    {
        return hours >= kHazardNightStartH || hours < kHazardNightEndH;
    }

    // Faktor nach Tageszeit: Spitze, Nacht oder 1.0. NaN: 1.0.
    float DayTimeFactor(float hours, float peakStartH, float peakEndH)
    {
        if (!std::isfinite(hours))
        {
            return 1.0f;
        }
        float h = std::fmod(hours, kHazardHoursPerDay);
        if (h < 0.0f)
        {
            h += kHazardHoursPerDay;
        }
        if (InWindow(h, peakStartH, peakEndH))
        {
            return kHazardPeakFactor;
        }
        return IsNight(h) ? kHazardNightFactor : 1.0f;
    }
}

float StormChancePerMinute(float altitudeM, const DifficultyRow& d)
{
    if (!(altitudeM > kStormFromAltitudeM))
    {
        return 0.0f; // auch NaN
    }
    const float share = std::min((altitudeM - kStormFromAltitudeM) / (kStormFullAltitudeM - kStormFromAltitudeM), 1.0f);
    return std::min(share * kStormMaxChancePerMin * NonNegative(d.stormFrequency), 1.0f);
}

float StormChanceForInterval(float altitudeM, const DifficultyRow& d, float intervalS)
{
    const float interval = NonNegative(intervalS);
    if (interval <= 0.0f)
    {
        return 0.0f;
    }
    const double perMinute = static_cast<double>(StormChancePerMinute(altitudeM, d));
    const double minutes = static_cast<double>(interval) / static_cast<double>(kSecondsPerMinute);
    return static_cast<float>(1.0 - std::pow(1.0 - perMinute, minutes));
}

bool StormStarts(float altitudeM, const DifficultyRow& d, float random01, float intervalS)
{
    return random01 < StormChanceForInterval(altitudeM, d, intervalS); // NaN: false
}

float StormDurationS(const DifficultyRow& d)
{
    return ScaledStormDuration(kStormBaseDurationS, d);
}

bool CanStartHazard(const HazardState& s, float secondsSinceRespawn)
{
    return s.active < kMaxSimultaneousHazards && !s.hadTwo && s.pauseLeft <= 0.0f &&
           secondsSinceRespawn >= kRespawnHazardProtectionS; // NaN: false
}

HazardState HazardStarted(HazardState s)
{
    s.active = std::max(s.active, 0) + 1;
    if (s.active >= kMaxSimultaneousHazards)
    {
        s.hadTwo = true;
    }
    return s;
}

HazardState HazardEnded(HazardState s)
{
    s.active = std::max(s.active - 1, 0);
    if (s.active == 0 && s.hadTwo)
    {
        s.hadTwo = false;
        s.pauseLeft = kHazardPauseS;
    }
    return s;
}

HazardState HazardTick(HazardState s, float dt)
{
    const float left = s.pauseLeft - NonNegative(dt);
    s.pauseLeft = left > kHazardTimerTolerance ? left : 0.0f;
    return s;
}

float HazardChancePerMinute(Hazard h, float altitudeM, float hours, float secondsSinceStormEnd)
{
    if (std::isnan(altitudeM))
    {
        return 0.0f;
    }
    switch (h)
    {
    case Hazard::Rockfall:
        return altitudeM < kIceZoneFromM
                   ? kRockfallChancePerMin * DayTimeFactor(hours, kRockfallPeakStartH, kRockfallPeakEndH)
                   : 0.0f;
    case Hazard::IceBreak:
        return altitudeM >= kIceZoneFromM
                   ? kIceBreakChancePerMin * DayTimeFactor(hours, kIceBreakPeakStartH, kIceBreakPeakEndH)
                   : 0.0f;
    case Hazard::Avalanche:
    {
        if (altitudeM < kAvalancheFromM)
        {
            return 0.0f;
        }
        const bool afterStorm = secondsSinceStormEnd >= 0.0f && secondsSinceStormEnd < kAvalancheAfterStormS;
        return kAvalancheChancePerMin * (afterStorm ? kAvalancheAfterStormFactor : 1.0f);
    }
    }
    return 0.0f; // unbekannter Wert
}

float HazardChanceForInterval(Hazard h, float altitudeM, float hours, float intervalS, float secondsSinceStormEnd)
{
    return ChanceForInterval(HazardChancePerMinute(h, altitudeM, hours, secondsSinceStormEnd), intervalS);
}

bool HazardStarts(Hazard h, float altitudeM, float hours, float random01, float intervalS, float secondsSinceStormEnd)
{
    return random01 < HazardChanceForInterval(h, altitudeM, hours, intervalS, secondsSinceStormEnd); // NaN: false
}
