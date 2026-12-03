// ColdLogicTest.cpp
// Tests für ColdLogic (Übergabe 3, Abschnitt 5, plus einige Randfälle).
// Der Schwierigkeits-Faktor fürs Auskühlen kommt aus DT_Schwierigkeit.csv.
// Aufruf: cold_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../ColdLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/ValueTables.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    // Testwerte (keine Spielwerte)
    constexpr float kBelowClouds = 2000.0f;
    constexpr float kMidAltitude = 3000.0f;
    constexpr float kFrameTime = 0.1f;

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    std::string ToString(const ColdEffects& e)
    {
        std::ostringstream out;
        out << "Ausdauer " << e.staminaCostMultiplier << ", Zielen " << e.aimShakeMultiplier << ", Schaden "
            << e.frostbiteDamagePerSec;
        return out.str();
    }

    // Tag, kein Wind, trocken, keine Ausrüstung, keine Wärmequelle
    ColdInputs Calm(float altitude)
    {
        ColdInputs in{};
        in.altitudeM = altitude;
        return in;
    }

    ColdInputs SummitStorm(bool jacket = false)
    {
        ColdInputs in = Calm(kSummitAltitudeM);
        in.storm = true;
        in.jacket = jacket;
        return in;
    }

    void TestColdness(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, Coldness(Calm(kBelowClouds)) == 0.0f, "2000 m, Tag, kein Wind, trocken: Kälte 0",
                    ToString(Coldness(Calm(kBelowClouds))));
        ColdInputs night = Calm(kBelowClouds);
        night.night = true;
        test::Check(c, test::Near(Coldness(night), 0.3f), "2000 m, Nacht: Kälte 0.3", ToString(Coldness(night)));
        test::Check(c, test::Near(Coldness(Calm(kSummitAltitudeM)), 1.0f), "4350 m, Tag, kein Wind: Kälte 1.0",
                    ToString(Coldness(Calm(kSummitAltitudeM))));
        test::Check(c, test::Near(Coldness(SummitStorm()), 1.6f), "4350 m, Sturm: Kälte 1.6",
                    ToString(Coldness(SummitStorm())));
        ColdInputs sun = Calm(kMidAltitude);
        sun.inSun = true;
        test::Check(c, Coldness(sun) == 0.0f, "3000 m in der Sonne, kein Wind: Kälte nie unter 0",
                    ToString(Coldness(sun)));

        // Zusätzlich
        test::Check(c, Coldness(Calm(kColdStartAltitudeM)) == 0.0f, "2500 m (Wolkendecke): Kälte 0");
        test::Check(c, test::Near(Coldness(Calm(3425.0f)), 0.5f), "3425 m (halbe Strecke bis zum Gipfel): Kälte 0.5",
                    ToString(Coldness(Calm(3425.0f))));
        test::Check(c, test::Near(Coldness(Calm(5000.0f)), 1.0f), "Über dem Gipfel: wie am Gipfel (1.0)");
        ColdInputs windy = Calm(kBelowClouds);
        windy.wind01 = 0.5f;
        test::Check(c, test::Near(Coldness(windy), 0.15f), "Wind 0.5: +0.15", ToString(Coldness(windy)));
        windy.wind01 = 3.0f;
        test::Check(c, test::Near(Coldness(windy), 0.3f), "Wind über 1 wird auf 1 begrenzt: +0.3");
        ColdInputs all = Calm(kSummitAltitudeM);
        all.night = true;
        all.wind01 = 1.0f;
        all.storm = true;
        all.shade = true;
        all.wet = true;
        test::Check(c, test::Near(Coldness(all), 2.7f), "Gipfel, Nacht, voller Wind, Sturm, Schatten, nass: 2.7",
                    ToString(Coldness(all)));
        ColdInputs gear = Calm(kSummitAltitudeM);
        gear.jacket = true;
        gear.gloves = true;
        test::Check(c, test::Near(Coldness(gear), 1.0f), "Jacke und Handschuhe ändern den Kälte-Wert nicht");
        test::Check(c, Coldness(Calm(std::numeric_limits<float>::quiet_NaN())) == 0.0f, "Höhe NaN: keine Höhen-Kälte");
    }

    void TestWarmth(test::Counter& c, float normalCold, float expeditionCold)
    {
        // Aus der Übergabe-Tabelle
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(), 10.0f, normalCold);
            test::Check(c, test::Near(w, 84.0f), "4350 m, Sturm, ohne Jacke, Normal, 10 s, Start 100: 84", ToString(w));
        }
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(true), 10.0f, normalCold);
            test::Check(c, test::Near(w, 90.4f), "gleich, mit Jacke: 90.4", ToString(w));
        }
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(), 10.0f, expeditionCold);
            test::Check(c, test::Near(w, 79.2f), "gleich, Expedition (1.3), ohne Jacke: 79.2",
                        ToString(w) + ", Faktor aus CSV " + ToString(expeditionCold));
        }
        ColdInputs fire = SummitStorm();
        fire.nearFire = true;
        {
            const float w = WarmthAfter(50.0f, fire, 3.0f, normalCold);
            test::Check(c, test::Near(w, 80.0f), "Lagerfeuer, Start 50, 3 s: 80", ToString(w));
        }
        {
            const float w = WarmthAfter(95.0f, fire, 3.0f, normalCold);
            test::Check(c, w == kMaxWarmth, "Lagerfeuer, Start 95, 3 s: 100 (nie über 100)", ToString(w));
        }
        test::Check(c, test::Near(DrinkTea(80.0f), 100.0f), "Tee bei 80: 100", ToString(DrinkTea(80.0f)));
        test::Check(c, test::Near(DrinkTea(50.0f), 80.0f), "Tee bei 50: 80", ToString(DrinkTea(50.0f)));
        {
            const float w = WarmthAfter(5.0f, SummitStorm(), 100.0f, expeditionCold);
            test::Check(c, w == kMinWarmth, "Wärme nie unter 0", ToString(w));
        }

        // Zusätzlich
        ColdInputs shelter = SummitStorm();
        shelter.inShelter = true;
        test::Check(c, test::Near(WarmthAfter(50.0f, shelter, 3.0f, normalCold), 65.0f),
                    "Biwakschachtel, Start 50, 3 s: 65 (statt Auskühlen)");
        ColdInputs both = shelter;
        both.nearFire = true;
        test::Check(c, test::Near(WarmthAfter(50.0f, both, 3.0f, normalCold), 80.0f),
                    "Lagerfeuer in der Biwakschachtel: zählt wie das Feuer (80), nicht 95");
        {
            float w = kStartWarmth;
            for (int i = 0; i < 100; ++i)
            {
                w = WarmthAfter(w, SummitStorm(), kFrameTime, normalCold);
            }
            test::Check(c, test::Near(w, 84.0f, 0.01f), "100 Schritte zu 0.1 s ergeben dasselbe wie 10 s auf einmal",
                        ToString(w));
        }
        ColdInputs gloves = SummitStorm();
        gloves.gloves = true;
        test::Check(c, WarmthAfter(kStartWarmth, gloves, 10.0f, normalCold) ==
                           WarmthAfter(kStartWarmth, SummitStorm(), 10.0f, normalCold),
                    "Handschuhe ändern das Auskühlen nicht");
        test::Check(c, WarmthAfter(70.0f, SummitStorm(), -5.0f, normalCold) == 70.0f, "Negatives dt: keine Änderung");
        test::Check(c, WarmthAfter(70.0f, SummitStorm(), 10.0f, -1.0f) == 70.0f,
                    "Negativer Schwierigkeits-Faktor zählt als 0");
        test::Check(c, WarmthAfter(70.0f, Calm(kBelowClouds), 60.0f, normalCold) == 70.0f,
                    "Kälte 0: Wärme bleibt gleich (keine Erholung ohne Wärmequelle)");
        test::Check(c, WarmthAfter(150.0f, Calm(kBelowClouds), 1.0f, normalCold) == kMaxWarmth,
                    "Wärme über 100 wird auf 100 begrenzt");
        test::Check(c, DrinkTea(100.0f) == kMaxWarmth && DrinkTea(-10.0f) == kTeaWarmth,
                    "Tee bei 100 bleibt 100, Tee bei -10 (ungültig) gibt 30");
    }

    void TestEffects(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        {
            const ColdEffects e = GetColdEffects(50.0f, false);
            test::Check(c, e.staminaCostMultiplier == 1.0f && e.aimShakeMultiplier == 1.0f && e.frostbiteDamagePerSec == 0.0f,
                        "GetColdEffects(50, false): alles 1.0, Schaden 0", ToString(e));
        }
        {
            const ColdEffects e = GetColdEffects(30.0f, false);
            test::Check(c, test::Near(e.staminaCostMultiplier, 1.2f) && test::Near(e.aimShakeMultiplier, 1.3f),
                        "GetColdEffects(30, false): Ausdauer 1.2, Zielen 1.3", ToString(e));
        }
        {
            const ColdEffects e = GetColdEffects(30.0f, true);
            test::Check(c, e.staminaCostMultiplier == 1.0f && test::Near(e.aimShakeMultiplier, 1.1f),
                        "GetColdEffects(30, true): Ausdauer 1.0, Zielen 1.1", ToString(e));
        }
        {
            const ColdEffects e = GetColdEffects(20.0f, true);
            test::Check(c, test::Near(e.staminaCostMultiplier, 1.2f) && test::Near(e.aimShakeMultiplier, 1.3f * 1.1f),
                        "GetColdEffects(20, true): Ausdauer 1.2, Zielen 1.3 × 1.1", ToString(e));
        }
        {
            const ColdEffects e = GetColdEffects(10.0f, false);
            test::Check(c, e.frostbiteDamagePerSec == 1.0f, "GetColdEffects(10, false): Schaden 1.0 pro Sekunde",
                        ToString(e));
        }

        // Zusätzlich
        test::Check(c, GetColdEffects(40.0f, false).staminaCostMultiplier == 1.0f &&
                           GetColdEffects(39.9f, false).staminaCostMultiplier > 1.0f,
                    "Grenze ohne Handschuhe: 40 noch nicht steif, 39.9 schon");
        test::Check(c, GetColdEffects(25.0f, true).staminaCostMultiplier == 1.0f &&
                           GetColdEffects(24.9f, true).staminaCostMultiplier > 1.0f,
                    "Grenze mit Handschuhen: 25 noch nicht steif, 24.9 schon");
        test::Check(c, GetColdEffects(15.0f, false).frostbiteDamagePerSec == 0.0f &&
                           GetColdEffects(14.9f, true).frostbiteDamagePerSec == 1.0f,
                    "Erfrierung erst unter 15, auch mit Handschuhen");
        test::Check(c, test::Near(GetColdEffects(100.0f, true).aimShakeMultiplier, 1.1f),
                    "Handschuhe bei voller Wärme: Zielen 1.1");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    int bad = 0;
    const std::vector<DifficultyRow> difficulties = test::LoadDifficulties(dir, bad);
    const DifficultyRow* normal = test::FindDifficulty(difficulties, "Normal");
    const DifficultyRow* expedition = test::FindDifficulty(difficulties, "Expedition");
    std::cout << "== Kälte: DT_Schwierigkeit.csv ==\n";
    test::Check(counter, normal && expedition && bad == 0, "Normal und Expedition in DT_Schwierigkeit.csv gefunden", dir);
    if (!(normal && expedition))
    {
        return test::Finish(counter, "ColdLogic");
    }

    std::cout << "\n== Kälte: Kälte-Wert ==\n";
    TestColdness(counter);
    std::cout << "\n== Kälte: Körperwärme ==\n";
    TestWarmth(counter, normal->coldRate, expedition->coldRate);
    std::cout << "\n== Kälte: Wirkungen ==\n";
    TestEffects(counter);
    return test::Finish(counter, "ColdLogic");
}
