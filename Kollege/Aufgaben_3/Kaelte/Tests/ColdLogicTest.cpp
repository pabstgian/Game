// ColdLogicTest.cpp
// Tests für ColdLogic: Übergabe 3, Abschnitt 5, mit den Korrekturen und Kontrollwerten aus Übergabe 4
// (A3 bis A7), plus einige Randfälle. Der Schwierigkeits-Faktor fürs Auskühlen kommt aus DT_Schwierigkeit.csv.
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
    constexpr float kStormZone = 4000.0f;
    constexpr float kFrameTime = 0.1f;
    constexpr float kRoundedTolerance = 0.005f;   // für die in der Übergabe gerundeten Werte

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
            << e.frostbiteDamagePerSec << ", Stufe " << e.stage;
        return out.str();
    }

    // Tag, kein Wind, trocken, ohne Jacke, keine Wärmequelle
    ColdInputs Calm(float altitude)
    {
        ColdInputs in{};
        in.altitudeM = altitude;
        return in;
    }

    ColdInputs Night(float altitude)
    {
        ColdInputs in = Calm(altitude);
        in.night = true;
        return in;
    }

    ColdInputs SummitStorm(float jacketFactor = kNoJacket)
    {
        ColdInputs in = Calm(kSummitAltitudeM);
        in.storm = true;
        in.jacketFactor = jacketFactor;
        return in;
    }

    void TestColdness(test::Counter& c)
    {
        // Kontrollwerte aus Übergabe 4
        test::Check(c, test::Near(Coldness(Night(kBelowClouds)), 0.075f), "2000 m, Nacht: Kälte 0.075 (0.3 × 25 %)",
                    ToString(Coldness(Night(kBelowClouds))));
        test::Check(c, test::Near(Coldness(Night(2650.0f)), 0.27f, kRoundedTolerance),
                    "2650 m, Nacht: 0.081 + 0.1875 = 0.27 (gerundet)", ToString(Coldness(Night(2650.0f))));
        test::Check(c, test::Near(Coldness(Night(kMidAltitude)), 0.57f, kRoundedTolerance),
                    "3000 m, Nacht: 0.27 + 0.3 = 0.57 (gerundet)", ToString(Coldness(Night(kMidAltitude))));
        ColdInputs stormWind = SummitStorm();
        stormWind.wind01 = 1.0f;
        test::Check(c, test::Near(Coldness(stormWind), 1.6f), "4350 m, Sturm, voller Wind: Kälte 1.6 (Wind zählt nicht)",
                    ToString(Coldness(stormWind)));

        // Aus Übergabe 3, Werte unverändert
        test::Check(c, Coldness(Calm(kBelowClouds)) == 0.0f, "2000 m, Tag, kein Wind, trocken: Kälte 0",
                    ToString(Coldness(Calm(kBelowClouds))));
        test::Check(c, test::Near(Coldness(Calm(kSummitAltitudeM)), 1.0f), "4350 m, Tag, kein Wind: Kälte 1.0",
                    ToString(Coldness(Calm(kSummitAltitudeM))));
        test::Check(c, test::Near(Coldness(SummitStorm()), 1.6f), "4350 m, Sturm: Kälte 1.6",
                    ToString(Coldness(SummitStorm())));
        ColdInputs sun = Calm(kMidAltitude);
        sun.inSun = true;
        test::Check(c, Coldness(sun) == 0.0f, "3000 m in der Sonne, kein Wind: Kälte nie unter 0",
                    ToString(Coldness(sun)));
        test::Check(c, Coldness(Calm(kColdStartAltitudeM)) == 0.0f, "2500 m (Wolkendecke): Kälte 0");
        test::Check(c, test::Near(Coldness(Calm(3425.0f)), 0.5f), "3425 m (halbe Strecke bis zum Gipfel): Kälte 0.5",
                    ToString(Coldness(Calm(3425.0f))));
        test::Check(c, test::Near(Coldness(Calm(5000.0f)), 1.0f), "Über dem Gipfel: wie am Gipfel (1.0)");
        ColdInputs windy = Calm(kBelowClouds);
        windy.wind01 = 0.5f;
        test::Check(c, test::Near(Coldness(windy), 0.15f), "Wind 0.5 unter den Wolken: +0.15 (Wind wird nicht abgeschwächt)",
                    ToString(Coldness(windy)));
        windy.wind01 = 3.0f;
        test::Check(c, test::Near(Coldness(windy), 0.3f), "Wind über 1 wird auf 1 begrenzt: +0.3");

        // Geändert gegenüber Übergabe 3 (vorher 2.7): Sturm enthält den Wind
        ColdInputs all = Calm(kSummitAltitudeM);
        all.night = true;
        all.wind01 = 1.0f;
        all.storm = true;
        all.shade = true;
        all.wet = true;
        test::Check(c, test::Near(Coldness(all), 2.4f),
                    "Gipfel, Nacht, voller Wind, Sturm, Schatten, nass: 2.4 (1.0 + 0.3 + 0.2 + 0.3 + 0.6)",
                    ToString(Coldness(all)));

        // Zusätzlich zu Übergabe 4
        ColdInputs shadeWet = Calm(kBelowClouds);
        shadeWet.shade = true;
        shadeWet.wet = true;
        test::Check(c, test::Near(Coldness(shadeWet), 0.125f), "2000 m, Schatten und nass: (0.2 + 0.3) × 25 % = 0.125",
                    ToString(Coldness(shadeWet)));
        ColdInputs lowStorm = Calm(kBelowClouds);
        lowStorm.storm = true;
        test::Check(c, test::Near(Coldness(lowStorm), 0.6f), "2000 m, Sturm: 0.6 (Sturm wird nicht abgeschwächt)",
                    ToString(Coldness(lowStorm)));
        test::Check(c, test::Near(Coldness(Night(kCloudTopM)), (kCloudTopM - kColdStartAltitudeM) / (kSummitAltitudeM - kColdStartAltitudeM) + 0.3f),
                    "2800 m, Nacht: Nacht zählt schon voll", ToString(Coldness(Night(kCloudTopM))));
        test::Check(c, test::Near(Coldness(Night(kCloudBottomM)), 0.075f), "2500 m, Nacht: noch 25 %",
                    ToString(Coldness(Night(kCloudBottomM))));
        ColdInputs gear = Calm(kSummitAltitudeM);
        gear.jacketFactor = kFeatherJacket;
        gear.gloves = true;
        test::Check(c, test::Near(Coldness(gear), 1.0f), "Jacke und Handschuhe ändern den Kälte-Wert nicht");
        test::Check(c, Coldness(Calm(std::numeric_limits<float>::quiet_NaN())) == 0.0f, "Höhe NaN: keine Höhen-Kälte");
        test::Check(c, ColdInputs{}.jacketFactor == kNoJacket && !ColdInputs{}.storm,
                    "ColdInputs{}: ohne Jacke, kein Sturm (Standardwerte)");
    }

    void TestWarmth(test::Counter& c, float normalCold, float expeditionCold)
    {
        // Kontrollwerte aus Übergabe 4
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(), 10.0f, normalCold);
            test::Check(c, test::Near(w, 92.0f), "4350 m, Sturm, ohne Jacke, Normal, 10 s, Start 100: 92", ToString(w));
        }
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(kDownJacket), 10.0f, normalCold);
            test::Check(c, test::Near(w, 95.2f), "gleich, normale Jacke: 95.2", ToString(w));
        }
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(kFeatherJacket), 10.0f, normalCold);
            test::Check(c, test::Near(w, 96.4f), "gleich, Federjacke: 96.4", ToString(w));
        }
        ColdInputs sun = Calm(kMidAltitude);
        sun.inSun = true;
        {
            const float w = WarmthAfter(50.0f, sun, 5.0f, normalCold);
            test::Check(c, test::Near(w, 60.0f), "Sonne, Kälte 0, Start 50, 5 s: 60", ToString(w));
        }
        ColdInputs sunFire = sun;
        sunFire.nearFire = true;
        {
            const float w = WarmthAfter(50.0f, sunFire, 2.0f, normalCold);
            test::Check(c, test::Near(w, 70.0f), "Sonne und Lagerfeuer, Start 50, 2 s: 70 (Feuer zählt, nicht beides)",
                        ToString(w));
        }

        // Aus Übergabe 3: Expedition (vorher 79.2, jetzt halbes Grund-Auskühlen)
        {
            const float w = WarmthAfter(kStartWarmth, SummitStorm(), 10.0f, expeditionCold);
            test::Check(c, test::Near(w, 89.6f), "4350 m, Sturm, ohne Jacke, Expedition (1.3), 10 s: 89.6 (vorher 79.2)",
                        ToString(w) + ", Faktor aus CSV " + ToString(expeditionCold));
        }
        // Aus Übergabe 3, unverändert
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
            test::Check(c, test::Near(w, 92.0f, 0.01f), "100 Schritte zu 0.1 s ergeben dasselbe wie 10 s auf einmal",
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
                    "Kälte 0 ohne Sonne: Wärme bleibt gleich");
        test::Check(c, WarmthAfter(150.0f, Calm(kBelowClouds), 1.0f, normalCold) == kMaxWarmth,
                    "Wärme über 100 wird auf 100 begrenzt");
        test::Check(c, DrinkTea(100.0f) == kMaxWarmth && DrinkTea(-10.0f) == kTeaWarmth,
                    "Tee bei 100 bleibt 100, Tee bei -10 (ungültig) gibt 30");

        // Zusätzlich zu Übergabe 4
        {
            // A6: Erfrierung (unter 15) nach etwa 99 s, mit normaler Jacke nach etwa 166 s
            ColdInputs zone = Night(kStormZone);
            zone.storm = true;
            zone.wind01 = 1.0f;
            const bool bare = WarmthAfter(kStartWarmth, zone, 99.0f, normalCold) > kFrostbiteBelow &&
                              WarmthAfter(kStartWarmth, zone, 100.0f, normalCold) < kFrostbiteBelow;
            test::Check(c, bare, "4000 m, Sturm, Nacht, ohne Jacke, Normal: Erfrierung zwischen 99 und 100 s",
                        ToString(WarmthAfter(kStartWarmth, zone, 99.0f, normalCold)) + " nach 99 s");
            zone.jacketFactor = kDownJacket;
            const bool jacket = WarmthAfter(kStartWarmth, zone, 165.0f, normalCold) > kFrostbiteBelow &&
                                WarmthAfter(kStartWarmth, zone, 166.0f, normalCold) < kFrostbiteBelow;
            test::Check(c, jacket, "gleich, mit normaler Jacke: Erfrierung zwischen 165 und 166 s",
                        ToString(WarmthAfter(kStartWarmth, zone, 165.0f, normalCold)) + " nach 165 s");
        }
        ColdInputs summitSun = Calm(kSummitAltitudeM);
        summitSun.inSun = true;
        test::Check(c, test::Near(WarmthAfter(50.0f, summitSun, 10.0f, normalCold), 46.5f),
                    "Sonne am Gipfel (Kälte 0.7): kühlt trotzdem aus, 50 → 46.5 in 10 s");
        ColdInputs sunShelter = sun;
        sunShelter.inShelter = true;
        test::Check(c, test::Near(WarmthAfter(50.0f, sunShelter, 2.0f, normalCold), 60.0f),
                    "Sonne und Biwakschachtel: Biwakschachtel zählt (+5/s), nicht beides");
        test::Check(c, WarmthAfter(99.0f, sun, 5.0f, normalCold) == kMaxWarmth, "Sonne: nie über 100");
        ColdInputs badJacket = SummitStorm(-1.0f);
        test::Check(c, WarmthAfter(70.0f, badJacket, 10.0f, normalCold) == 70.0f, "Negativer Jacken-Faktor zählt als 0");
    }

    void TestEffects(test::Counter& c)
    {
        // Stufen aus Übergabe 4
        struct StageCase
        {
            float warmth;
            bool gloves;
            int stage;
            const char* name;
        };
        const std::vector<StageCase> stages{
            {70.0f, false, kStageWarm, "GetColdEffects(70, false).stage: 0"},
            {50.0f, false, kStageFreezing, "GetColdEffects(50, false).stage: 1"},
            {30.0f, true, kStageFreezing, "GetColdEffects(30, true).stage: 1 (Handschuhe: noch keine steifen Finger)"},
            {30.0f, false, kStageStiffFingers, "GetColdEffects(30, false).stage: 2"},
            {10.0f, true, kStageFrostbite, "GetColdEffects(10, true).stage: 3"},
        };
        for (const StageCase& s : stages)
        {
            const ColdEffects e = GetColdEffects(s.warmth, s.gloves);
            test::Check(c, e.stage == s.stage, s.name, ToString(e));
        }

        // Aus Übergabe 3, unverändert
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

        // Zusätzlich zu Übergabe 4
        test::Check(c, GetColdEffects(60.0f, false).stage == kStageWarm && GetColdEffects(59.9f, false).stage == kStageFreezing,
                    "Grenze Stufe 1: 60 noch warm, 59.9 frierend");
        test::Check(c, GetColdEffects(20.0f, true).stage == kStageStiffFingers && GetColdEffects(15.0f, false).stage == kStageStiffFingers,
                    "Stufe 2: mit Handschuhen unter 25, und genau 15 noch keine Erfrierung");
        test::Check(c, GetColdEffects(-5.0f, false).stage == kStageFrostbite && GetColdEffects(150.0f, false).stage == kStageWarm,
                    "Werte ausserhalb 0..100 werden begrenzt");
        test::Check(c, GetColdEffects(std::numeric_limits<float>::quiet_NaN(), false).stage == kStageFrostbite,
                    "NaN zählt als 0 (wie in WarmthAfter)");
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
    std::cout << "\n== Kälte: Wirkungen und Stufen ==\n";
    TestEffects(counter);
    return test::Finish(counter, "ColdLogic");
}
