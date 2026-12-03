// DayTimeLogicTest.cpp
// Tests für DayTimeLogic (Übergabe 6, Teil A, plus Randfälle und ganze Abläufe).
// Aufruf: daytime_test   (braucht keine CSV-Dateien)
#include "../DayTimeLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cmath>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();

    constexpr float kOneMinuteH = 1.0f / kMinutesPerHour;
    constexpr int kMinutesPerDay = 24 * 60;
    constexpr int kFramesPerSecond = 60;

    std::string ToString(float f)
    {
        std::ostringstream out;
        out.precision(9);
        out << f;
        return out.str();
    }

    const char* PhaseName(DayPhase phase)
    {
        switch (phase)
        {
        case DayPhase::Night:
            return "Nacht";
        case DayPhase::Dawn:
            return "Morgengrauen";
        case DayPhase::Day:
            return "Tag";
        case DayPhase::Evening:
            return "Abend";
        }
        return "?";
    }

    bool InDay(float hours)
    {
        return hours >= 0.0f && hours < kHoursPerDay;
    }

    // Uhrzeit hh:mm als Stunden
    float Clock(int hour, int minute)
    {
        return static_cast<float>(hour) + static_cast<float>(minute) / kMinutesPerHour;
    }

    void TestNormalize(test::Counter& c)
    {
        test::Check(c, test::Near(NormalizeHours(25.0f), 1.0f) && test::Near(NormalizeHours(-1.0f), 23.0f) &&
                           test::Near(NormalizeHours(-0.001f), 23.999f),
                    "25 h wird 1, −1 h wird 23, −0.001 h wird 23.999",
                    ToString(NormalizeHours(25.0f)) + " / " + ToString(NormalizeHours(-1.0f)));
        test::Check(c, NormalizeHours(24.0f) == 0.0f && NormalizeHours(48.0f) == 0.0f && NormalizeHours(0.0f) == 0.0f &&
                           NormalizeHours(-24.0f) == 0.0f && NormalizeHours(-0.0f) == 0.0f &&
                           !std::signbit(NormalizeHours(-0.0f)),
                    "24, 48, 0, −24 und −0 werden 0 (ohne Minus-Vorzeichen)");
        const float justBelowMidnight = std::nextafter(kHoursPerDay, 0.0f);
        test::Check(c, NormalizeHours(-1e-7f) == 0.0f && NormalizeHours(justBelowMidnight) == justBelowMidnight,
                    "Rundung bei Mitternacht: −0.0000001 h wird 0 (nicht 24), 23.999998 h bleibt",
                    ToString(NormalizeHours(-1e-7f)) + " / " + ToString(NormalizeHours(justBelowMidnight)));
        test::Check(c, NormalizeHours(kNaN) == 0.0f && NormalizeHours(kInf) == 0.0f && NormalizeHours(-kInf) == 0.0f,
                    "NaN, +unendlich und −unendlich: 0");
        test::Check(c, test::Near(NormalizeHours(240.5f), 0.5f) && test::Near(NormalizeHours(-25.0f), 23.0f) &&
                           InDay(NormalizeHours(1e30f)) && InDay(NormalizeHours(-1e30f)),
                    "Grosse Werte: 240.5 → 0.5, −25 → 23, ±1e30 im Bereich [0, 24)");
        bool allInRange = true;
        std::string firstBad;
        for (int i = -300; i <= 300; ++i)
        {
            const float values[] = {0.37f * static_cast<float>(i), -1e-6f * static_cast<float>(i),
                                    24.0f * static_cast<float>(i) - 1e-6f};
            for (const float value : values)
            {
                if (!InDay(NormalizeHours(value)) && firstBad.empty())
                {
                    firstBad = ToString(value);
                }
                allInRange = allInRange && InDay(NormalizeHours(value));
            }
        }
        test::Check(c, allInRange, "1803 Werte von −7200 bis 7200 h, auch knapp unter Vielfachen von 24: immer in [0, 24)",
                    firstBad);
    }

    void TestAdvance(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, test::Near(AdvanceTime(23.9f, 60.0f), 0.3f), "23.9 h + 60 echte Sekunden: 0.3 h, über Mitternacht (Übergabe)",
                    ToString(AdvanceTime(23.9f, 60.0f)));

        // Zusätzlich
        test::Check(c, test::Near(AdvanceTime(12.0f, 1.0f) - 12.0f, 24.0f / kSecondsPerHour, 1e-5f) &&
                           test::Near(AdvanceTime(kStartTimeH, 150.0f), 5.5f),
                    "1 echte Sekunde = 24 Spielsekunden, 150 echte Sekunden = 1 Spielstunde (04:30 → 05:30)",
                    ToString(AdvanceTime(12.0f, 1.0f)) + " / " + ToString(AdvanceTime(kStartTimeH, 150.0f)));
        test::Check(c, AdvanceTime(12.0f, kRealSecondsPerGameDay) == 12.0f && kRealSecondsPerGameDay == 3600.0f,
                    "Ein Spieltag = 3600 s (60 min) Echtzeit: wieder genau 12:00", ToString(AdvanceTime(12.0f, 3600.0f)));
        test::Check(c, test::Near(AdvanceTime(kStartTimeH, 225.0f), kSunriseH),
                    "Start 04:30 bis Sonnenaufgang 06:00: 225 s Echtzeit", ToString(AdvanceTime(kStartTimeH, 225.0f)));
        test::Check(c, AdvanceTime(10.0f, 0.0f) == 10.0f && AdvanceTime(10.0f, -5.0f) == 10.0f &&
                           AdvanceTime(10.0f, kNaN) == 10.0f && AdvanceTime(10.0f, kInf) == 10.0f &&
                           AdvanceTime(10.0f, -kInf) == 10.0f,
                    "0 s, negative Sekunden, NaN und ±unendlich: Zeit bleibt stehen (nie rückwärts)");
        test::Check(c, test::Near(AdvanceTime(25.0f, 0.0f), 1.0f) && test::Near(AdvanceTime(kNaN, 150.0f), 1.0f) &&
                           test::Near(AdvanceTime(-1.0f, -3.0f), 23.0f),
                    "Uhrzeit wird immer normiert: 25 h + 0 s → 1, NaN h + 150 s → 1, −1 h − 3 s → 23");
        const float before = 23.99f;
        const float oneStep = AdvanceTime(before, 1.0f);
        const float midnight = AdvanceTime(before, 3.0f);
        test::Check(c, oneStep > before && midnight < before && test::Near(midnight, 0.01f),
                    "Kurz vor Mitternacht: +1 s bleibt 23.997, +3 s wird 0.01 (kleiner als vorher = neuer Tag)",
                    ToString(oneStep) + " / " + ToString(midnight));
        test::Check(c, test::Near(AdvanceTime(12.0f, 10.0f * kRealSecondsPerGameDay + 150.0f), 13.0f),
                    "Grosser Zeitschritt genau: 10 Spieltage + 150 s ab 12:00 → 13:00",
                    ToString(AdvanceTime(12.0f, 10.0f * kRealSecondsPerGameDay + 150.0f)));

        // Ganzer Spieltag in 1-s-Schritten
        float now = kStartTimeH;
        int midnights = 0;
        bool forward = true;
        for (int second = 0; second < static_cast<int>(kRealSecondsPerGameDay); ++second)
        {
            const float next = AdvanceTime(now, 1.0f);
            if (next < now)
            {
                ++midnights;
                // kleiner nur, wenn der Schritt über Mitternacht geht
                forward = forward && test::Near(next, now + kGameHoursPerRealSecond - kHoursPerDay, 1e-3f);
            }
            else
            {
                forward = forward && next > now;
            }
            now = next;
        }
        test::Check(c, test::Near(now, kStartTimeH, 1e-3f) && midnights == 1,
                    "3600 Schritte zu 1 s: einmal über Mitternacht, wieder 04:30",
                    ToString(now) + ", Mitternacht " + std::to_string(midnights) + "-mal");
        test::Check(c, forward, "Bei jedem Schritt vorwärts, kleiner nur beim Überschreiten von Mitternacht");

        // Ganzer Spieltag mit 60 Bildern pro Sekunde: die float-Rundung sammelt sich auf (Hinweis im Header)
        now = kStartTimeH;
        const float frame = 1.0f / static_cast<float>(kFramesPerSecond);
        for (int step = 0; step < static_cast<int>(kRealSecondsPerGameDay) * kFramesPerSecond; ++step)
        {
            now = AdvanceTime(now, frame);
        }
        test::Check(c, test::Near(now, kStartTimeH, kOneMinuteH),
                    "60 Bilder pro Sekunde, ein ganzer Spieltag: höchstens 1 Spielminute daneben", ToString(now));

        // Empfohlener Weg (Hinweis im Header): echte Sekunden seit dem Stellen der Uhr in double zählen
        double secondsSinceSet = 0.0;
        for (int step = 0; step < static_cast<int>(kRealSecondsPerGameDay) * kFramesPerSecond; ++step)
        {
            secondsSinceSet += static_cast<double>(frame);
            now = AdvanceTime(kStartTimeH, static_cast<float>(secondsSinceSet));
        }
        test::Check(c, test::Near(now, kStartTimeH, 0.001f * kOneMinuteH),
                    "Zähler in double, 60 Bilder pro Sekunde, ein ganzer Spieltag: unter 0.001 Spielminuten daneben",
                    ToString(now));

        // Sehr kleine Schritte pro Aufruf (Hinweis im Header, z.B. Zeitlupe)
        const float lost = AdvanceTime(16.0f, 1e-4f);
        const float stillLost = AdvanceTime(20.0f, 1.4e-4f);
        const float rounded = AdvanceTime(20.0f, 1.5e-4f);
        test::Check(c, lost == 16.0f && stillLost == 20.0f && rounded == std::nextafter(20.0f, kHoursPerDay),
                    "Ab 16:00 bleibt die Uhr bei 0.0001 s und 0.00014 s stehen, 0.00015 s gibt 0.0000019 h statt 0.000001 h",
                    ToString(lost) + " / " + ToString(stillLost) + " / " + ToString(rounded));
        const float tinyStep = 1e-4f;
        double tinySeconds = 0.0;
        float tinyNow = 20.0f;
        for (int step = 0; step < 10000; ++step)
        {
            tinySeconds += static_cast<double>(tinyStep);
            tinyNow = AdvanceTime(20.0f, static_cast<float>(tinySeconds));
        }
        test::Check(c, test::Near(tinyNow - 20.0f, kGameHoursPerRealSecond, 1e-5f),
                    "Zähler in double: 10000 Schritte zu 0.0001 s ab 20:00 ergeben 1 s = 24 Spielsekunden",
                    ToString(tinyNow));
    }

    void TestSun(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, test::Near(SunElevationDeg(13.0f), 40.0f), "Sonnenhöhe 13:00: 40° (Übergabe)",
                    ToString(SunElevationDeg(13.0f)));
        test::Check(c, test::Near(SunElevationDeg(6.0f), 0.0f), "Sonnenhöhe 06:00: 0° (Übergabe)",
                    ToString(SunElevationDeg(6.0f)));
        test::Check(c, test::Near(SunElevationDeg(9.5f), 28.28f, 0.005f), "Sonnenhöhe 09:30: 28.28° (Übergabe)",
                    ToString(SunElevationDeg(9.5f)));
        test::Check(c, SunElevationDeg(3.0f) == -10.0f, "Sonnenhöhe 03:00: −10° (Übergabe)", ToString(SunElevationDeg(3.0f)));

        // Zusätzlich
        test::Check(c, SunElevationDeg(6.0f) == 0.0f && SunElevationDeg(20.0f) == 0.0f,
                    "06:00 und 20:00 (Grenzen inklusiv): genau 0°", ToString(SunElevationDeg(20.0f)));
        test::Check(c, SunElevationDeg(Clock(5, 59)) == -10.0f && SunElevationDeg(Clock(20, 1)) == -10.0f &&
                           test::Near(SunElevationDeg(Clock(6, 1)), 0.1496f, 1e-3f),
                    "Knapp daneben: 05:59 und 20:01 −10° (Sprung), 06:01 0.15°", ToString(SunElevationDeg(Clock(6, 1))));
        // Abstände in 1/64 h (knapp 1 min), damit 13 − x und 13 + x in float genau gespiegelt sind
        constexpr int kStepsPerHour = 64;
        bool symmetric = kSunNoonH == 13.0f;
        for (int step = 0; step <= 7 * kStepsPerHour; ++step)
        {
            const float offset = static_cast<float>(step) / static_cast<float>(kStepsPerHour);
            symmetric = symmetric && SunElevationDeg(kSunNoonH - offset) == SunElevationDeg(kSunNoonH + offset);
        }
        test::Check(c, symmetric && SunElevationDeg(9.5f) == SunElevationDeg(16.5f) &&
                           SunElevationDeg(7.0f) == SunElevationDeg(19.0f),
                    "Genau symmetrisch um 13:00 (alle 1/64 h bis ±7 h, z.B. 09:30 wie 16:30, 07:00 wie 19:00)");
        test::Check(c, test::Near(SunElevationDeg(6.5f), 4.479f, 0.01f) && test::Near(SunElevationDeg(19.0f), 8.901f, 0.01f),
                    "Tag beginnt 06:30 bei 4.48°, Abend beginnt 19:00 bei 8.90°",
                    ToString(SunElevationDeg(6.5f)) + " / " + ToString(SunElevationDeg(19.0f)));
        bool inRange = true;
        bool risesThenSets = true;
        float previous = SunElevationDeg(0.0f);
        float previousT = 0.0f;
        for (int minute = 1; minute < kMinutesPerDay; ++minute)
        {
            const float t = static_cast<float>(minute) * kOneMinuteH;
            const float elevation = SunElevationDeg(t);
            inRange = inRange && elevation >= kNightSunElevationDeg && elevation <= kSunMaxElevationDeg;
            if (previousT >= kSunriseH && t <= kSunNoonH)
            {
                risesThenSets = risesThenSets && elevation > previous;
            }
            else if (previousT >= kSunNoonH && t <= kSunsetH)
            {
                risesThenSets = risesThenSets && elevation < previous;
            }
            previous = elevation;
            previousT = t;
        }
        test::Check(c, inRange && risesThenSets,
                    "Ganzer Tag in 1-min-Schritten: immer zwischen −10° und 40°, steigt bis 13:00, fällt bis 20:00");
        test::Check(c, test::Near(SunElevationDeg(37.0f), 40.0f) && test::Near(SunElevationDeg(-11.0f), 40.0f) &&
                           SunElevationDeg(kNaN) == -10.0f && SunElevationDeg(kInf) == -10.0f,
                    "37 h und −11 h wie 13:00: 40°; NaN und unendlich wie 00:00: −10°");
    }

    void TestPhase(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, PhaseAt(6.0f) == DayPhase::Dawn, "Phase 06:00: Morgengrauen (Übergabe)", PhaseName(PhaseAt(6.0f)));
        test::Check(c, PhaseAt(12.0f) == DayPhase::Day, "Phase 12:00: Tag (Übergabe)", PhaseName(PhaseAt(12.0f)));
        test::Check(c, PhaseAt(19.5f) == DayPhase::Evening, "Phase 19:30: Abend (Übergabe)", PhaseName(PhaseAt(19.5f)));
        test::Check(c, PhaseAt(22.0f) == DayPhase::Night, "Phase 22:00: Nacht (Übergabe)", PhaseName(PhaseAt(22.0f)));

        // Zusätzlich
        test::Check(c, PhaseAt(5.5f) == DayPhase::Dawn && PhaseAt(6.5f) == DayPhase::Day &&
                           PhaseAt(19.0f) == DayPhase::Evening && PhaseAt(20.5f) == DayPhase::Night,
                    "Untere Grenze inklusiv: 05:30 Morgengrauen, 06:30 Tag, 19:00 Abend, 20:30 Nacht");
        test::Check(c, PhaseAt(5.49f) == DayPhase::Night && PhaseAt(6.49f) == DayPhase::Dawn &&
                           PhaseAt(18.99f) == DayPhase::Day && PhaseAt(20.49f) == DayPhase::Evening,
                    "Knapp davor: 5.49 h Nacht, 6.49 h Morgengrauen, 18.99 h Tag, 20.49 h Abend");
        test::Check(c, PhaseAt(kStartTimeH) == DayPhase::Night && PhaseAt(0.0f) == DayPhase::Night &&
                           PhaseAt(std::nextafter(kHoursPerDay, 0.0f)) == DayPhase::Night,
                    "Start 04:30, Mitternacht und 23.999998 h: Nacht");
        test::Check(c, PhaseAt(30.0f) == DayPhase::Dawn && PhaseAt(-2.0f) == DayPhase::Night &&
                           PhaseAt(kNaN) == DayPhase::Night && PhaseAt(-kInf) == DayPhase::Night,
                    "30 h (06:00) Morgengrauen, −2 h (22:00) Nacht, NaN und unendlich Nacht");
    }

    void TestVisible(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, !SunVisible(13.0f, true), "Sturm um 13:00: Sonne nicht sichtbar (Übergabe)");

        // Zusätzlich
        test::Check(c, !SunVisible(6.0f, false) && !SunVisible(20.0f, false) && SunVisible(Clock(6, 1), false) &&
                           SunVisible(Clock(19, 59), false),
                    "06:00 und 20:00 (0°) nicht sichtbar, 06:01 und 19:59 schon");
        test::Check(c, !SunVisible(3.0f, false) && !SunVisible(22.0f, false) && !SunVisible(kNaN, false),
                    "Nachts nicht sichtbar, auch ohne Sturm (03:00, 22:00, NaN)");
        bool matches = true;
        for (int minute = 0; minute < kMinutesPerDay; ++minute)
        {
            const float t = static_cast<float>(minute) * kOneMinuteH;
            const bool expected = t > kSunriseH && t < kSunsetH;
            matches = matches && SunVisible(t, false) == expected && !SunVisible(t, true);
        }
        test::Check(c, matches, "Ganzer Tag in 1-min-Schritten: ohne Sturm sichtbar genau zwischen 06:00 und 20:00, im Sturm nie");
    }

    void TestRest(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, SkipToMorning(21.0f) == 6.0f, "Rasten ab 21:00: 06:00 (Übergabe)", ToString(SkipToMorning(21.0f)));
        test::Check(c, SkipToMorning(5.0f) == 6.0f, "Rasten ab 05:00: 06:00 (Übergabe)", ToString(SkipToMorning(5.0f)));
        test::Check(c, !CanSkipToMorning({true, false, true}, {true, true, true}),
                    "Einer der Lebenden nicht im Lager: kein Rasten (Übergabe)");

        // Zusätzlich: wer darf rasten
        test::Check(c, CanSkipToMorning({true, true, true, true}, {true, true, true, true}) && CanSkipToMorning({true}, {true}),
                    "Alle Lebenden im Lager: Rasten erlaubt (auch allein)");
        test::Check(c, CanSkipToMorning({true, false, true}, {true, false, true}), "Ein Toter ausserhalb des Lagers zählt nicht");
        test::Check(c, !CanSkipToMorning({true, true}, {false, false}) && !CanSkipToMorning({}, {}) &&
                           !CanSkipToMorning({true}, {}),
                    "Niemand lebt oder keine Spieler: kein Rasten");
        test::Check(c, !CanSkipToMorning({true}, {true, true}) && !CanSkipToMorning({}, {true}) &&
                           CanSkipToMorning({true}, {true, false}),
                    "atCamp kürzer: fehlender Lebender gilt als nicht im Lager, fehlender Toter zählt nicht");
        test::Check(c, CanSkipToMorning({true, false, false}, {true}), "atCamp länger: überzählige Einträge zählen nicht");

        // Zusätzlich: wie lange und welcher Tag
        test::Check(c, HoursUntilMorning(21.0f) == 9.0f && SkipEndsNextDay(21.0f) && HoursUntilMorning(5.0f) == 1.0f &&
                           !SkipEndsNextDay(5.0f),
                    "21:00: 9 h Rast bis zum nächsten Tag, 05:00: 1 h am selben Tag");
        test::Check(c, HoursUntilMorning(6.0f) == 24.0f && SkipEndsNextDay(6.0f),
                    "Genau 06:00: 24 h Rast bis 06:00 am nächsten Tag", ToString(HoursUntilMorning(6.0f)));
        test::Check(c, test::Near(HoursUntilMorning(Clock(5, 59)), kOneMinuteH, 1e-5f) && !SkipEndsNextDay(Clock(5, 59)) &&
                           test::Near(HoursUntilMorning(Clock(6, 1)), 24.0f - kOneMinuteH, 1e-4f) &&
                           SkipEndsNextDay(Clock(6, 1)),
                    "05:59: 1 Minute am selben Tag, 06:01: fast 24 h bis zum nächsten Tag");
        test::Check(c, HoursUntilMorning(0.0f) == 6.0f && !SkipEndsNextDay(0.0f) &&
                           test::Near(HoursUntilMorning(23.99f), 6.01f) && SkipEndsNextDay(23.99f),
                    "Mitternacht: 6 h am selben Tag, 23.99 h: 6.01 h bis zum nächsten Tag");
        test::Check(c, HoursUntilMorning(kNaN) == 6.0f && !SkipEndsNextDay(kNaN) && HoursUntilMorning(kInf) == 6.0f &&
                           SkipToMorning(kNaN) == 6.0f && SkipToMorning(-kInf) == 6.0f && test::Near(HoursUntilMorning(30.0f), 24.0f),
                    "NaN und unendlich wie 00:00 (6 h, selber Tag), SkipToMorning immer 06:00, 30 h wie 06:00");
        bool consistent = true;
        for (int quarter = 0; quarter < 96; ++quarter)
        {
            const float t = 0.25f * static_cast<float>(quarter);
            const float rest = HoursUntilMorning(t);
            consistent = consistent && rest > 0.0f && rest <= kHoursPerDay &&
                         test::Near(NormalizeHours(t + rest), SkipToMorning(t)) &&
                         SkipEndsNextDay(t) == (t + rest >= kHoursPerDay);
        }
        test::Check(c, consistent,
                    "Alle Viertelstunden: Rast in (0, 24] h, Uhrzeit + Rast = 06:00, nächster Tag genau wenn über Mitternacht");
    }

    void TestSummit(test::Counter& c)
    {
        const float summit = SummitSunriseTime();
        test::Check(c, test::Near(summit, 5.833333f) && test::Near(summit, Clock(5, 50)), "Gipfel: Uhr auf 05:50 (5.8333 h)",
                    ToString(summit));
        test::Check(c, PhaseAt(summit) == DayPhase::Dawn && SunElevationDeg(summit) == -10.0f && !SunVisible(summit, false),
                    "05:50: Morgengrauen, Sonne noch unter dem Horizont (−10°)");
        test::Check(c, test::Near(GameHoursToRealSeconds(kSunriseH - summit), 25.0f, 1e-3f),
                    "Vom Gipfel bis Sonnenaufgang: 10 Spielminuten = 25 s Echtzeit",
                    ToString(GameHoursToRealSeconds(kSunriseH - summit)));
        test::Check(c, !SunVisible(AdvanceTime(summit, 24.0f), false) && test::Near(AdvanceTime(summit, 25.0f), kSunriseH) &&
                           SunVisible(AdvanceTime(summit, 26.0f), false) && !SunVisible(AdvanceTime(summit, 26.0f), true),
                    "Ablauf am Gipfel: nach 24 s dunkel, nach 25 s 06:00, nach 26 s Sonne (ausser im Sturm)");
        test::Check(c, PhaseAt(AdvanceTime(summit, 99.0f)) == DayPhase::Dawn && PhaseAt(AdvanceTime(summit, 101.0f)) == DayPhase::Day,
                    "Morgengrauen am Gipfel dauert noch 100 s Echtzeit bis zum Tag (06:30)");
    }

    void TestConversion(test::Counter& c)
    {
        test::Check(c, GameHoursToRealSeconds(1.0f) == 150.0f && GameHoursToRealSeconds(kHoursPerDay) == 3600.0f &&
                           GameHoursToRealSeconds(0.0f) == 0.0f,
                    "Spielzeit in Echtzeit: 1 h = 150 s, 24 h = 3600 s (60 min), 0 h = 0 s");
        test::Check(c, GameHoursToRealSeconds(-2.0f) == 0.0f && GameHoursToRealSeconds(kNaN) == 0.0f &&
                           std::isinf(GameHoursToRealSeconds(kInf)) && GameHoursToRealSeconds(-kInf) == 0.0f,
                    "Negativ und NaN: 0 s, +unendlich bleibt unendlich");
        bool roundTrip = true;
        for (int quarter = 0; quarter < 96; ++quarter)
        {
            const float t = 0.25f * static_cast<float>(quarter);
            const float hours = 0.1f * static_cast<float>(quarter);
            roundTrip = roundTrip && test::Near(AdvanceTime(t, GameHoursToRealSeconds(hours)), NormalizeHours(t + hours), 1e-3f);
        }
        test::Check(c, roundTrip, "AdvanceTime(t, GameHoursToRealSeconds(h)) = t + h (passt zusammen)");
    }

    void TestWholeDay(test::Counter& c)
    {
        // Ablauf: Start 04:30, klettern bis in die Nacht, im Lager rasten, weiter bis zum Gipfel.
        float now = kStartTimeH;
        int day = 1;
        std::vector<DayPhase> phases{PhaseAt(now)};
        int sunnySeconds = 0;
        for (int second = 0; second < 2415; ++second) // gut 40 min Echtzeit = 16.1 Spielstunden
        {
            const float next = AdvanceTime(now, 1.0f);
            day += next < now ? 1 : 0;
            now = next;
            if (PhaseAt(now) != phases.back())
            {
                phases.push_back(PhaseAt(now));
            }
            sunnySeconds += SunVisible(now, false) ? 1 : 0;
        }
        const std::vector<DayPhase> expected{DayPhase::Night, DayPhase::Dawn, DayPhase::Day, DayPhase::Evening, DayPhase::Night};
        test::Check(c, phases == expected && test::Near(now, 20.6f, 1e-3f) && day == 1,
                    "2415 s Echtzeit ab 04:30: Nacht, Morgengrauen, Tag, Abend, Nacht, dann 20:36 am selben Tag", ToString(now));
        test::Check(c, sunnySeconds >= 2098 && sunnySeconds <= 2100,
                    "Davon scheint die Sonne 14 Spielstunden = etwa 2100 s Echtzeit", std::to_string(sunnySeconds) + " s");

        const std::vector<bool> alive{true, true, false};
        const std::vector<bool> atCamp{true, true, false};
        const bool canRest = CanSkipToMorning(atCamp, alive);
        const float rested = HoursUntilMorning(now);
        day += SkipEndsNextDay(now) ? 1 : 0;
        now = canRest ? SkipToMorning(now) : now;
        test::Check(c, canRest && test::Near(rested, 9.4f, 1e-3f) && now == 6.0f && day == 2,
                    "Rasten um 20:36 (zwei Lebende im Lager, ein Toter draussen): 9.4 h, 06:00 am Tag 2", ToString(rested));

        now = AdvanceTime(now, 600.0f); // 10 min Echtzeit = 4 Spielstunden, 10:00
        const bool sunnyBeforeSummit = SunVisible(now, false);
        now = SummitSunriseTime(); // Gipfel erreicht: die Uhr springt von 10:00 zurück auf 05:50
        test::Check(c, sunnyBeforeSummit && PhaseAt(now) == DayPhase::Dawn && !SunVisible(now, false) &&
                           SunVisible(AdvanceTime(now, 30.0f), false),
                    "Gipfel um 10:00 erreicht: Uhr auf 05:50, wieder dunkel, 30 s später scheint die Sonne");
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Tageszeit: Uhrzeit normieren ==\n";
    TestNormalize(counter);
    std::cout << "\n== Tageszeit: Zeit vorwärts (1 Spieltag = 60 min) ==\n";
    TestAdvance(counter);
    std::cout << "\n== Tageszeit: Sonnenhöhe ==\n";
    TestSun(counter);
    std::cout << "\n== Tageszeit: Phasen ==\n";
    TestPhase(counter);
    std::cout << "\n== Tageszeit: Sonne sichtbar, Sturm ==\n";
    TestVisible(counter);
    std::cout << "\n== Tageszeit: im Lager bis zum Morgen rasten ==\n";
    TestRest(counter);
    std::cout << "\n== Tageszeit: Gipfel bei Sonnenaufgang ==\n";
    TestSummit(counter);
    std::cout << "\n== Tageszeit: Spielzeit in Echtzeit ==\n";
    TestConversion(counter);
    std::cout << "\n== Tageszeit: ganzer Ablauf ==\n";
    TestWholeDay(counter);
    return test::Finish(counter, "DayTimeLogic");
}
