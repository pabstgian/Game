// WeatherDirectorLogicTest.cpp
// Tests für WeatherDirectorLogic (Übergabe 5, Teil I, optional) mit DT_Schwierigkeit.csv.
// Aufruf: weather_test <Ordner mit den CSV-Dateien>
#include "../WeatherDirectorLogic.h"
#include "../../../Aufgaben_3/Kaelte/ColdLogic.h"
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
    return test::Finish(counter, "WeatherDirectorLogic");
}
