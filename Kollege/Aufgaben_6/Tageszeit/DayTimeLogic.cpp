// DayTimeLogic.cpp
// Umsetzung von Tageszeit und Sonne. Beschreibung siehe DayTimeLogic.h.
#include "DayTimeLogic.h"

#include <cmath>
#include <cstddef>

namespace
{
    // Auf [0, 24) h normieren. Rechnet in double, damit auch grosse Werte und Summen genau bleiben. Fällt das
    // Ergebnis beim Umwandeln in float auf genau 24 (z.B. bei −0.0000001), wird es 0 (Mitternacht). −0 wird +0.
    float WrapHours(double hours)
    {
        if (!std::isfinite(hours))
        {
            return 0.0f;
        }
        const double day = static_cast<double>(kHoursPerDay);
        double wrapped = std::fmod(hours, day); // genau, Vorzeichen wie hours
        if (wrapped < 0.0)
        {
            wrapped += day;
        }
        const float result = static_cast<float>(wrapped);
        if (!(result > 0.0f) || result >= kHoursPerDay)
        {
            return 0.0f;
        }
        return result;
    }
}

float NormalizeHours(float hours)
{
    return WrapHours(static_cast<double>(hours));
}

float AdvanceTime(float hours, float realSeconds)
{
    const float now = NormalizeHours(hours);
    if (!std::isfinite(realSeconds) || !(realSeconds > 0.0f))
    {
        return now; // negativ, 0, NaN, ±unendlich: die Zeit bleibt stehen
    }
    // in double: 3600 s ergeben genau 24 h (kGameHoursPerRealSecond als float wäre nicht genau 1/150)
    const double passedH = static_cast<double>(realSeconds) * static_cast<double>(kGameTimeScale) /
                           static_cast<double>(kSecondsPerHour);
    return WrapHours(static_cast<double>(now) + passedH);
}

float SunElevationDeg(float hours)
{
    const float t = NormalizeHours(hours);
    if (t < kSunriseH || t > kSunsetH)
    {
        return kNightSunElevationDeg;
    }
    // Gleiche Formel, vom Mittag aus gerechnet: sin(π × (t − 6) / 14) = sin(π × (7 − |t − 13|) / 14).
    // |t − 13| ist in float genau, so ist der Verlauf genau symmetrisch um 13:00 und um 06:00 und 20:00 genau 0
    // (sin(π) wäre in float nicht genau 0).
    const float arcH = kSunsetH - kSunriseH;      // 14 h
    const float halfArcH = kSunNoonH - kSunriseH; // 7 h
    const float fromNoonH = std::fabs(t - kSunNoonH);
    return kSunMaxElevationDeg * std::sin(kDayTimePi * (halfArcH - fromNoonH) / arcH);
}

DayPhase PhaseAt(float hours)
{
    const float t = NormalizeHours(hours);
    if (t >= kDawnStartH && t < kDayStartH)
    {
        return DayPhase::Dawn;
    }
    if (t >= kDayStartH && t < kEveningStartH)
    {
        return DayPhase::Day;
    }
    if (t >= kEveningStartH && t < kNightStartH)
    {
        return DayPhase::Evening;
    }
    return DayPhase::Night;
}

bool SunVisible(float hours, bool storm)
{
    return !storm && SunElevationDeg(hours) > 0.0f;
}

bool CanSkipToMorning(const std::vector<bool>& atCamp, const std::vector<bool>& alive)
{
    bool anyAlive = false;
    for (std::size_t i = 0; i < alive.size(); ++i)
    {
        if (!alive[i])
        {
            continue;
        }
        anyAlive = true;
        const bool inCamp = i < atCamp.size() && atCamp[i]; // fehlender Eintrag: nicht im Lager
        if (!inCamp)
        {
            return false;
        }
    }
    return anyAlive;
}

float SkipToMorning(float /*hours*/)
{
    return kMorningH;
}

float HoursUntilMorning(float hours)
{
    const float t = NormalizeHours(hours);
    if (t < kMorningH)
    {
        return kMorningH - t;
    }
    return kHoursPerDay - t + kMorningH; // genau 06:00: 24 h, bis zum nächsten Morgen
}

bool SkipEndsNextDay(float hours)
{
    return NormalizeHours(hours) >= kMorningH;
}

float SummitSunriseTime()
{
    return kSummitSunriseH;
}

float GameHoursToRealSeconds(float gameHours)
{
    const float hours = gameHours > 0.0f ? gameHours : 0.0f; // NaN zählt als 0
    return hours * (kSecondsPerHour / kGameTimeScale); // 3600 / 24 = 150, genau
}
