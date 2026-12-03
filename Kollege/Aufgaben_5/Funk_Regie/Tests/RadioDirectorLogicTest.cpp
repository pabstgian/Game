// RadioDirectorLogicTest.cpp
// Tests für RadioDirectorLogic (Übergabe 5, Teil G, plus Randfälle) mit den Keys aus Strings_DE.csv.
// Aufruf: radio_director_test <Ordner mit Strings_DE.csv>
#include "../RadioDirectorLogic.h"
#include "../../Tests/StringKeys.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <limits>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultTextsDir = "../../Vorbereitung/Texte";
    const float kNaN = std::numeric_limits<float>::quiet_NaN();

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    bool StartsWith(const std::string& text, const std::string& prefix)
    {
        return text.compare(0, prefix.size(), prefix) == 0;
    }

    void TestStage(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, FunkStage(2000.0f) == 1, "2000 m: Funk-Höhe 1", std::to_string(FunkStage(2000.0f)));
        test::Check(c, FunkStage(4200.0f) == 5, "4200 m: Funk-Höhe 5", std::to_string(FunkStage(4200.0f)));

        // Zusätzlich: Grenzen
        test::Check(c, FunkStage(2299.9f) == 1 && FunkStage(2300.0f) == 2, "Grenze 2300 m: 1 → 2");
        test::Check(c, FunkStage(2799.9f) == 2 && FunkStage(2800.0f) == 3, "Grenze 2800 m: 2 → 3");
        test::Check(c, FunkStage(3399.9f) == 3 && FunkStage(3400.0f) == 4, "Grenze 3400 m: 3 → 4");
        test::Check(c, FunkStage(4099.9f) == 4 && FunkStage(4100.0f) == 5, "Grenze 4100 m: 4 → 5");
        test::Check(c, FunkStage(-100.0f) == 1 && FunkStage(kNaN) == 1 && FunkStage(9000.0f) == 5,
                    "Negativ und NaN: 1, sehr hoch: 5");
    }

    void TestTriggered(test::Counter& c, const std::vector<std::string>& keys)
    {
        // Aus der Übergabe
        std::set<std::string> played;
        const std::string first = NextTriggeredLine(2, played, keys);
        played.insert(first);
        const std::string second = NextTriggeredLine(2, played, keys);
        test::Check(c, first == "FUNK_H2_01" && second == "FUNK_H2_02", "Erster Auslöser in Höhe 2: FUNK_H2_01, danach FUNK_H2_02",
                    first + ", " + second);

        // Zusätzlich: ganze Höhe 4 ohne Variante und Drohungen
        {
            std::set<std::string> p;
            std::string sequence;
            bool onlyPlain = true;
            for (int i = 0; i < 10; ++i)
            {
                const std::string key = NextTriggeredLine(4, p, keys);
                if (key.empty())
                {
                    break;
                }
                onlyPlain = onlyPlain && key.find("VARIANTE") == std::string::npos && key.find("DROHUNG") == std::string::npos;
                sequence += key + " ";
                p.insert(key);
            }
            test::Check(c, onlyPlain && sequence == "FUNK_H4_01 FUNK_H4_02 FUNK_H4_03 FUNK_H4_04 ",
                        "Höhe 4: 01 bis 04 der Reihe nach, nie Variante oder Drohung, dann leer", sequence);
        }
        {
            std::set<std::string> p;
            int count = 0;
            for (std::string key = NextTriggeredLine(1, p, keys); !key.empty(); key = NextTriggeredLine(1, p, keys))
            {
                p.insert(key);
                ++count;
            }
            test::Check(c, count == 7, "Höhe 1: 7 Sätze", std::to_string(count));
        }
        {
            // Lücken: schon gespielte Sätze werden übersprungen, auch mitten in der Reihe
            const std::set<std::string> p{"FUNK_H3_01", "FUNK_H3_02"};
            test::Check(c, NextTriggeredLine(3, p, keys) == "FUNK_H3_03", "Höhe 3, 01 und 02 gespielt: FUNK_H3_03");
            const std::set<std::string> gap{"FUNK_H5_01", "FUNK_H5_03"};
            test::Check(c, NextTriggeredLine(5, gap, keys) == "FUNK_H5_02", "Höhe 5, 01 und 03 gespielt: FUNK_H5_02");
        }
        {
            // Sortiert nach Nummer, nicht nach Reihenfolge in der Liste; Höhe 1 ist nicht Höhe 10
            const std::vector<std::string> shuffled{"FUNK_H1_10", "FUNK_H1_02", "FUNK_H1_01", "FUNK_H10_01", "FUNK_H1_X"};
            test::Check(c, NextTriggeredLine(1, {}, shuffled) == "FUNK_H1_01" &&
                               NextTriggeredLine(1, {"FUNK_H1_01", "FUNK_H1_02"}, shuffled) == "FUNK_H1_10",
                        "Reihenfolge nach Nummer; FUNK_H10_01 und FUNK_H1_X zählen nicht zu Höhe 1");
        }
        test::Check(c, NextTriggeredLine(0, {}, keys) == "FUNK_H1_01" && NextTriggeredLine(8, {}, keys) == "FUNK_H5_01",
                    "Höhe ausserhalb 1..5 wird begrenzt");
        test::Check(c, NextTriggeredLine(2, {}, {}).empty(), "Keine Keys: leer");
    }

    void TestCamp(test::Counter& c, const std::vector<std::string>& keys)
    {
        // Aus der Übergabe
        std::set<std::string> played;
        const std::string first = CampLine(2, played);
        played.insert(first);
        test::Check(c, first == "FUNK_LAGER_02" && CampLine(2, played).empty(), "Lager 2: FUNK_LAGER_02, beim zweiten Mal leer",
                    first);

        // Zusätzlich
        bool allInCsv = true;
        for (int camp = 1; camp <= 4; ++camp)
        {
            allInCsv = allInCsv && CampLine(camp, {}, keys) == "FUNK_LAGER_0" + std::to_string(camp);
        }
        test::Check(c, allInCsv, "Lager 1 bis 4: FUNK_LAGER_01 bis _04 stehen in Strings_DE.csv");
        test::Check(c, CampLine(0, {}).empty() && CampLine(5, {}).empty() && CampLine(-1, {}).empty(),
                    "Start (0) und Lager ausserhalb 1..4: leer");
        test::Check(c, CampLine(3, {}, {"FUNK_LAGER_01"}).empty(), "Key fehlt in allKeys: leer");
    }

    void TestRandomDue(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, !RandomFunkDue(100.0f, 0.0f), "100 s nach dem letzten Funk: kein Zufallsfunk fällig");

        // Zusätzlich
        test::Check(c, !RandomFunkDue(119.9f, 0.0f), "119.9 s: noch nicht");
        test::Check(c, RandomFunkDue(120.0f, 0.05f) && RandomFunkDue(500.0f, 0.099f), "Ab 120 s mit Zufall unter 0.1: fällig");
        test::Check(c, !RandomFunkDue(120.0f, 0.1f) && !RandomFunkDue(500.0f, 0.5f), "Zufall ab 0.1: nicht fällig");
        test::Check(c, !RandomFunkDue(kNaN, 0.0f) && !RandomFunkDue(200.0f, kNaN), "NaN: nicht fällig");
        test::Check(c, test::Near(RandomFunkChance(10.0f), 0.1f), "Chance bei 10 s Abstand: 10 %", ToString(RandomFunkChance(10.0f)));
        test::Check(c, test::Near(RandomFunkChance(20.0f), 0.19f), "Chance bei 20 s Abstand: 19 % (1 − 0.9²)",
                    ToString(RandomFunkChance(20.0f)));
        test::Check(c, test::Near(RandomFunkChance(1.0f), 0.010481f), "Chance bei 1 s Abstand: etwa 1.05 %",
                    ToString(RandomFunkChance(1.0f)));
        test::Check(c, RandomFunkChance(0.0f) == 0.0f && RandomFunkChance(-1.0f) == 0.0f && RandomFunkChance(kNaN) == 0.0f,
                    "Abstand 0, negativ, NaN: Chance 0");
        test::Check(c, RandomFunkDue(150.0f, 0.01f, 1.0f) && !RandomFunkDue(150.0f, 0.02f, 1.0f),
                    "Jede Sekunde geprüft: nur unter etwa 1.05 % fällig");
        {
            // 10 Prüfungen à 1 s sind zusammen gleich wahrscheinlich wie eine à 10 s
            const float perSecond = RandomFunkChance(1.0f);
            float none = 1.0f;
            for (int i = 0; i < 10; ++i)
            {
                none *= 1.0f - perSecond;
            }
            test::Check(c, test::Near(1.0f - none, 0.1f), "10 × 1 s ergibt zusammen 10 %", ToString(1.0f - none));
        }
    }

    void TestRandomLine(test::Counter& c, const std::vector<std::string>& keys)
    {
        // Aus der Übergabe: Höhe 5 ergibt einen FUNK_ZUFALL_OBEN_*-Key, nie den letzten
        bool allHigh = true;
        bool neverLast = true;
        std::set<std::string> seen;
        constexpr int kSamples = 100;
        for (const std::string last : {"FUNK_ZUFALL_OBEN_01", "FUNK_ZUFALL_OBEN_02", ""})
        {
            for (int i = 0; i <= kSamples; ++i)
            {
                const float r = static_cast<float>(i) / static_cast<float>(kSamples);
                const std::string key = RandomLine(5, last, keys, r);
                allHigh = allHigh && StartsWith(key, "FUNK_ZUFALL_OBEN_");
                neverLast = neverLast && key != last;
                seen.insert(key);
            }
        }
        test::Check(c, allHigh && neverLast, "Höhe 5: immer FUNK_ZUFALL_OBEN_*, nie der letzte Satz");
        test::Check(c, seen.size() == 2, "Höhe 5: beide OBEN-Sätze kommen vor", std::to_string(seen.size()));

        // Zusätzlich
        test::Check(c, RandomLine(5, "FUNK_ZUFALL_OBEN_01", keys, 0.0f) == "FUNK_ZUFALL_OBEN_02",
                    "Letzter war OBEN_01: OBEN_02");
        test::Check(c, StartsWith(RandomLine(1, "", keys, 0.3f), "FUNK_ZUFALL_UNTEN_") &&
                           StartsWith(RandomLine(2, "", keys, 0.9f), "FUNK_ZUFALL_UNTEN_"),
                    "Höhe 1 und 2: UNTEN");
        test::Check(c, StartsWith(RandomLine(3, "", keys, 0.5f), "FUNK_ZUFALL_MITTE_"), "Höhe 3: MITTE");
        test::Check(c, StartsWith(RandomLine(4, "", keys, 0.5f), "FUNK_ZUFALL_OBEN_"), "Höhe 4: OBEN");
        test::Check(c, RandomLine(3, "FUNK_ZUFALL_MITTE_01", keys, 0.0f) == "FUNK_ZUFALL_MITTE_02" &&
                           RandomLine(3, "FUNK_ZUFALL_MITTE_01", keys, 0.99f) == "FUNK_ZUFALL_MITTE_03",
                    "MITTE hat 3 Sätze: nach MITTE_01 kommen MITTE_02 oder MITTE_03");
        test::Check(c, RandomLine(1, "", keys, 0.0f) == "FUNK_ZUFALL_UNTEN_01" && RandomLine(1, "", keys, 0.99f) == "FUNK_ZUFALL_UNTEN_02" &&
                           RandomLine(1, "", keys, 1.0f) == "FUNK_ZUFALL_UNTEN_02" && RandomLine(1, "", keys, kNaN) == "FUNK_ZUFALL_UNTEN_01",
                    "Zufall 0 → erster, 0.99 und 1.0 → letzter, NaN → erster");
        test::Check(c, RandomZone(0) == "UNTEN" && RandomZone(3) == "MITTE" && RandomZone(9) == "OBEN", "Zonen, Höhe begrenzt");
        test::Check(c, RandomLine(5, "", {}, 0.5f).empty(), "Keine Keys: leer");
    }
}

int main(int argc, char** argv)
{
    const std::string textsDir = argc > 1 ? argv[1] : kDefaultTextsDir;
    test::Counter counter;

    const std::vector<std::string> keys = test::LoadStringKeys(textsDir);
    test::Check(counter, keys.size() > 40, "Strings_DE.csv gelesen", textsDir + ": " + std::to_string(keys.size()) + " Keys");

    std::cout << "\n== Funk-Regie: Funk-Höhe ==\n";
    TestStage(counter);
    std::cout << "\n== Funk-Regie: Auslöser ==\n";
    TestTriggered(counter, keys);
    std::cout << "\n== Funk-Regie: Lager ==\n";
    TestCamp(counter, keys);
    std::cout << "\n== Funk-Regie: Zufall, wann ==\n";
    TestRandomDue(counter);
    std::cout << "\n== Funk-Regie: Zufall, welcher Satz ==\n";
    TestRandomLine(counter, keys);
    return test::Finish(counter, "RadioDirectorLogic");
}
