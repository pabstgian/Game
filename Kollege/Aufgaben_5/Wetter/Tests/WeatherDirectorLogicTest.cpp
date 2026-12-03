// WeatherDirectorLogicTest.cpp
// Tests für WeatherDirectorLogic (Übergabe 5, Teil I, optional) mit DT_Schwierigkeit.csv.
// Aufruf: weather_test <Ordner mit den CSV-Dateien>
#include "../WeatherDirectorLogic.h"
#include "../../../Aufgaben_3/Kaelte/ColdLogic.h"
#include "../../../Aufgaben_6/Tageszeit/DayTimeLogic.h"
#include "../../../Aufgaben_3/Tests/ValueTables.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cmath>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    constexpr float kLongAgo = 1000.0f; // Respawn lange her

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    void TestStorm(test::Counter& c, const DifficultyRow& easy, const DifficultyRow& normal, const DifficultyRow& hard)
    {
        test::Check(c, kStormFromAltitudeM == kCloudTopM && kStormFullAltitudeM == kSummitAltitudeM,
                    "Sturm-Höhen = Wolkendecke oben (2800 m) und Gipfel (4350 m) aus ColdLogic");
        test::Check(c, StormChancePerMinute(2000.0f, normal) == 0.0f && StormChancePerMinute(2800.0f, normal) == 0.0f,
                    "Bis 2800 m: kein Sturm");
        test::Check(c, test::Near(StormChancePerMinute(3575.0f, normal), 0.02f), "Normal, 3575 m (Mitte): 2 % pro Minute",
                    ToString(StormChancePerMinute(3575.0f, normal)));
        test::Check(c, test::Near(StormChancePerMinute(4350.0f, normal), 0.04f), "Normal, 4350 m: 4 % pro Minute",
                    ToString(StormChancePerMinute(4350.0f, normal)));
        test::Check(c, test::Near(StormChancePerMinute(5000.0f, normal), 0.04f), "Über dem Gipfel: bleibt 4 %");
        test::Check(c, test::Near(StormChancePerMinute(4350.0f, hard), 0.06f), "Expedition, 4350 m: 6 % (× 1.5)",
                    ToString(StormChancePerMinute(4350.0f, hard)));
        test::Check(c, test::Near(StormChancePerMinute(4350.0f, easy), 0.032f), "Einsteiger, 4350 m: 3.2 % (× 0.8)",
                    ToString(StormChancePerMinute(4350.0f, easy)));
        test::Check(c, StormChancePerMinute(kNaN, normal) == 0.0f, "NaN-Höhe: 0");
        DifficultyRow negative = normal;
        negative.stormFrequency = -2.0f;
        test::Check(c, StormChancePerMinute(4000.0f, negative) == 0.0f, "Negative SturmHaeufigkeit zählt als 0");

        test::Check(c, test::Near(StormChanceForInterval(4350.0f, normal, 60.0f), 0.04f), "Abschnitt 60 s: Chance pro Minute");
        {
            const float perSecond = StormChanceForInterval(4350.0f, normal, 1.0f);
            float none = 1.0f;
            for (int i = 0; i < 60; ++i)
            {
                none *= 1.0f - perSecond;
            }
            test::Check(c, test::Near(1.0f - none, 0.04f), "60 × 1 s ergibt zusammen 4 %", ToString(1.0f - none));
        }
        test::Check(c, StormChanceForInterval(4350.0f, normal, 0.0f) == 0.0f && StormChanceForInterval(4350.0f, normal, kNaN) == 0.0f,
                    "Abschnitt 0 s oder NaN: 0");
        test::Check(c, StormStarts(4350.0f, normal, 0.039f) && !StormStarts(4350.0f, normal, 0.04f), "Sturm beginnt bei Zufall unter 4 %");
        test::Check(c, !StormStarts(2500.0f, hard, 0.0f), "Unter den Wolken nie");
        test::Check(c, !StormStarts(4350.0f, normal, kNaN), "Zufall NaN: kein Sturm");

        test::Check(c, test::Near(StormDurationS(normal), 180.0f) && test::Near(StormDurationS(hard), 270.0f) &&
                           test::Near(StormDurationS(easy), 144.0f),
                    "Sturmdauer: Normal 180 s, Expedition 270 s, Einsteiger 144 s",
                    ToString(StormDurationS(normal)) + " / " + ToString(StormDurationS(hard)) + " / " + ToString(StormDurationS(easy)));
    }

    void TestHazards(test::Counter& c)
    {
        HazardState s{};
        test::Check(c, CanStartHazard(s, kLongAgo), "Ruhig: Gefahr darf beginnen");
        s = HazardStarted(s);
        test::Check(c, CanStartHazard(s, kLongAgo), "1 aktiv: eine zweite darf dazukommen");
        s = HazardStarted(s);
        test::Check(c, !CanStartHazard(s, kLongAgo), "2 aktiv: keine dritte");
        s = HazardEnded(s);
        test::Check(c, !CanStartHazard(s, kLongAgo) && s.pauseLeft == 0.0f, "Eine von zweien vorbei: noch keine neue");
        s = HazardEnded(s);
        test::Check(c, !CanStartHazard(s, kLongAgo) && s.pauseLeft == kHazardPauseS, "Beide vorbei: 60 s Pause");
        s = HazardTick(s, 59.0f);
        test::Check(c, !CanStartHazard(s, kLongAgo), "Nach 59 s: noch Pause");
        s = HazardTick(s, 1.0f);
        test::Check(c, CanStartHazard(s, kLongAgo), "Nach 60 s: wieder möglich");

        {
            HazardState one = HazardEnded(HazardStarted(HazardState{}));
            test::Check(c, one.pauseLeft == 0.0f && CanStartHazard(one, kLongAgo), "Nur eine Gefahr: keine Pause danach");
        }
        {
            HazardState paused{0, kHazardPauseS, false};
            for (int i = 0; i < 600; ++i)
            {
                paused = HazardTick(paused, 0.1f);
            }
            test::Check(c, paused.pauseLeft == 0.0f && CanStartHazard(paused, kLongAgo), "Pause in Schritten von 0.1 s: nach 60 s vorbei",
                        ToString(paused.pauseLeft));
            HazardState frames{0, kHazardPauseS, false};
            for (int i = 0; i < 3600; ++i)
            {
                frames = HazardTick(frames, 1.0f / 60.0f);
            }
            test::Check(c, frames.pauseLeft == 0.0f, "Pause mit 60 Bildern pro Sekunde: nach 3600 Bildern vorbei",
                        ToString(frames.pauseLeft));
        }
        test::Check(c, !CanStartHazard(HazardState{}, 29.9f) && CanStartHazard(HazardState{}, 30.0f),
                    "Nach einem Respawn: erst ab 30 s");
        test::Check(c, !CanStartHazard(HazardState{}, kNaN), "Respawn-Zeit NaN: keine Gefahr");
        test::Check(c, HazardEnded(HazardState{}).active == 0, "Ende ohne aktive Gefahr: bleibt 0");
        test::Check(c, HazardTick(HazardState{0, 10.0f, false}, -5.0f).pauseLeft == 10.0f &&
                           HazardTick(HazardState{0, 10.0f, false}, kNaN).pauseLeft == 10.0f,
                    "Negatives dt und NaN: Pause bleibt");
    }
}

namespace
{
    void TestHazardFrequency(test::Counter& c)
    {
        constexpr float kNoon = 12.0f;
        constexpr float kAfternoon = 15.0f;
        constexpr float kMidnight = 0.0f;

        // Steinschlag
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, kNoon), 0.06f),
                    "Steinschlag 2000 m, Mittag: 6 % pro Minute");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, kAfternoon), 0.09f),
                    "Steinschlag 15 Uhr: × 1.5 = 9 %");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, kMidnight), 0.03f),
                    "Steinschlag nachts: × 0.5 = 3 %");
        test::Check(c, HazardChancePerMinute(Hazard::Rockfall, 3100.0f, kNoon) == 0.0f &&
                           HazardChancePerMinute(Hazard::Rockfall, 3099.0f, kNoon) > 0.0f,
                    "Steinschlag nur unter 3100 m");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, 13.0f), 0.09f) &&
                           test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, 18.0f), 0.06f),
                    "Steinschlag: 13 Uhr gehört zur Spitze, 18 Uhr nicht mehr");

        // Eisbruch
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::IceBreak, 3400.0f, 8.0f), 0.04f) &&
                           test::Near(HazardChancePerMinute(Hazard::IceBreak, 3400.0f, 11.0f), 0.06f) &&
                           test::Near(HazardChancePerMinute(Hazard::IceBreak, 3400.0f, 22.0f), 0.02f),
                    "Eisbruch 3400 m: 8 Uhr 4 %, 11 Uhr 6 %, 22 Uhr 2 %");
        test::Check(c, HazardChancePerMinute(Hazard::IceBreak, 3000.0f, kNoon) == 0.0f, "Eisbruch nicht unter 3100 m");

        // Lawine
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Avalanche, 2900.0f, kNoon), 0.02f) &&
                           HazardChancePerMinute(Hazard::Avalanche, 2700.0f, kNoon) == 0.0f,
                    "Lawine: 2 % ab 2800 m, darunter nicht");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Avalanche, 2900.0f, kNoon, 0.0f), 0.06f) &&
                           test::Near(HazardChancePerMinute(Hazard::Avalanche, 2900.0f, kNoon, 1799.0f), 0.06f) &&
                           test::Near(HazardChancePerMinute(Hazard::Avalanche, 2900.0f, kNoon, 1800.0f), 0.02f),
                    "Lawine nach Sturm: × 3 für 30 min");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Avalanche, 2900.0f, kMidnight), 0.02f),
                    "Lawine: Tageszeit egal");

        // Uhrzeit und Randfälle
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, 39.0f), 0.09f) &&
                           test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, -9.0f), 0.09f),
                    "Uhrzeit wird auf 0..24 gebracht (39 und −9 = 15 Uhr)");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, kNaN), 0.06f) &&
                           HazardChancePerMinute(Hazard::Rockfall, kNaN, kNoon) == 0.0f,
                    "NaN-Uhrzeit: Faktor 1, NaN-Höhe: 0");
        test::Check(c, kHazardNightStartH == kNightStartH && kHazardNightEndH == kDawnStartH,
                    "Nacht wie in DayTimeLogic.h (20:30 bis 05:30)");
        test::Check(c, test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, 20.5f), 0.03f) &&
                           test::Near(HazardChancePerMinute(Hazard::Rockfall, 2000.0f, 5.5f), 0.06f),
                    "Nacht beginnt um 20:30 und endet um 05:30");

        // Intervall und Würfeln
        test::Check(c, test::Near(HazardChanceForInterval(Hazard::Rockfall, 2000.0f, kNoon, 60.0f), 0.06f),
                    "60 s: genau die Chance pro Minute");
        const float half = HazardChanceForInterval(Hazard::Rockfall, 2000.0f, kNoon, 30.0f);
        test::Check(c, test::Near(1.0f - (1.0f - half) * (1.0f - half), 0.06f), "Zweimal 30 s = einmal 60 s");
        test::Check(c, HazardChanceForInterval(Hazard::Rockfall, 2000.0f, kNoon, -5.0f) == 0.0f &&
                           HazardChanceForInterval(Hazard::Rockfall, 2000.0f, kNoon, kNaN) == 0.0f,
                    "Intervall negativ und NaN: 0");
        test::Check(c, HazardStarts(Hazard::Rockfall, 2000.0f, kNoon, 0.05f) &&
                           !HazardStarts(Hazard::Rockfall, 2000.0f, kNoon, 0.07f) &&
                           !HazardStarts(Hazard::Rockfall, 2000.0f, kNoon, kNaN),
                    "HazardStarts: 0.05 ja, 0.07 nein, NaN nein");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    int bad = 0;
    const std::vector<DifficultyRow> difficulties = test::LoadDifficulties(dir, bad);
    const DifficultyRow* easy = test::FindDifficulty(difficulties, "Einsteiger");
    const DifficultyRow* normal = test::FindDifficulty(difficulties, "Normal");
    const DifficultyRow* hard = test::FindDifficulty(difficulties, "Expedition");
    test::Check(counter, easy && normal && hard && bad == 0, "DT_Schwierigkeit.csv gelesen", dir);
    if (!easy || !normal || !hard)
    {
        return test::Finish(counter, "WeatherDirectorLogic");
    }

    std::cout << "\n== Wetter: Sturm (10.6) ==\n";
    TestStorm(counter, *easy, *normal, *hard);
    std::cout << "\n== Wetter: Gefahren nie gehäuft (10.6) ==\n";
    TestHazards(counter);
    std::cout << "\n== Wetter: Häufigkeit der Gefahren (10.1 bis 10.3) ==\n";
    TestHazardFrequency(counter);
    return test::Finish(counter, "WeatherDirectorLogic");
}
