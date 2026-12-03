// FixedRopeLogicTest.cpp
// Tests für FixedRopeLogic (Übergabe 5, Teil C, plus Randfälle).
// Aufruf: fixed_rope_test <Ordner mit den CSV-Dateien>
#include "../FixedRopeLogic.h"
#include "../../../Aufgaben_4/Tests/Tables.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    void TestAnchor(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, !CanAnchorFixedRope(true, 0), "Verankern ohne Haken: geht nicht");

        // Zusätzlich
        test::Check(c, CanAnchorFixedRope(true, 1), "Gesichert mit 1 Haken: geht");
        test::Check(c, !CanAnchorFixedRope(false, 8), "Nicht gesichert, nicht auf Vorsprung: geht nicht");
        test::Check(c, !CanAnchorFixedRope(true, -1), "Negativer Vorrat: geht nicht");
    }

    void TestAscender(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, test::Near(AscenderTime(60.0f), 24.0f) && BackWithinAMinute(60.0f),
                    "60 m mit Steigklemme: 24 s, unter 1 Minute", ToString(AscenderTime(60.0f)));
        test::Check(c, test::Near(AscenderTime(120.0f), 48.0f) && BackWithinAMinute(120.0f),
                    "120 m mit Steigklemme: 48 s, unter 1 Minute", ToString(AscenderTime(120.0f)));

        // Zusätzlich
        test::Check(c, test::Near(AscenderSpeed(), 2.5f), "Steigklemme: 2.5 m/s (5 × 0.5)", ToString(AscenderSpeed()));
        test::Check(c, test::Near(AscenderSpeed(), 5.0f * kClimbSpeedMps), "Steigklemme ist fünfmal so schnell wie Klettern");
        test::Check(c, !BackWithinAMinute(150.0f) && BackWithinAMinute(149.9f), "Grenze: 150 m = 60 s ist nicht mehr unter 1 Minute");
        test::Check(c, AscenderTime(0.0f) == 0.0f && AscenderTime(-5.0f) == 0.0f && AscenderTime(kNaN) == 0.0f,
                    "0 m, negativ und NaN: 0 s");
        test::Check(c, BackWithinAMinute(0.0f), "Schon beim Team: true");
    }

    void TestLength(test::Counter& c)
    {
        // Aus der Übergabe: aneinandergehängt ist die Länge die Summe
        test::Check(c, test::Near(FixedRopeLength(1), 50.0f), "1 Rolle: 50 m");
        test::Check(c, test::Near(FixedRopeLength(3), 150.0f), "3 Rollen: 150 m", ToString(FixedRopeLength(3)));
        test::Check(c, FixedRopeLength(0) == 0.0f && FixedRopeLength(-2) == 0.0f, "0 und negative Rollen: 0 m");

        test::Check(c, FixedRopeRollsNeeded(120.0f) == 3, "120 m brauchen 3 Rollen");
        test::Check(c, FixedRopeRollsNeeded(100.0f) == 2 && FixedRopeRollsNeeded(100.00001f) == 2,
                    "100 m (auch mit Rundungsfehler): 2 Rollen");
        test::Check(c, FixedRopeRollsNeeded(100.5f) == 3, "100.5 m: 3 Rollen");
        test::Check(c, FixedRopeRollsNeeded(1.0f) == 1, "1 m: 1 Rolle");
        test::Check(c, FixedRopeRollsNeeded(0.0f) == 0 && FixedRopeRollsNeeded(-3.0f) == 0 && FixedRopeRollsNeeded(kNaN) == 0,
                    "0 m, negativ, NaN: 0 Rollen");
        test::Check(c, FixedRopeRollsNeeded(kInf) > 0, "Unendlich: kein Absturz, viele Rollen");
    }

    void TestTables(test::Counter& c, const std::vector<ItemRow>& items, const std::vector<StaminaRow>& stamina)
    {
        const ItemRow* roll = test::FindByName(items, "FixseilRolle");
        test::Check(c, roll != nullptr, "DT_Items.csv: Item FixseilRolle vorhanden");
        test::Check(c, roll && roll->effect == "FixseilLaenge" && test::Near(roll->value, kFixedRopeRollLengthM),
                    "FixseilRolle: Wirkung FixseilLaenge, Wert = kFixedRopeRollLengthM (50)");
        test::Check(c, test::FindByName(items, "Steigklemme") != nullptr, "DT_Items.csv: Item Steigklemme vorhanden");
        test::Check(c, test::FindByName(items, "Haken") != nullptr, "DT_Items.csv: Item Haken vorhanden");

        const StaminaRow* ascender = test::FindByName(stamina, "Steigklemme");
        test::Check(c, ascender != nullptr, "DT_Ausdauer.csv: Zeile Steigklemme vorhanden");
        if (!ascender)
        {
            return;
        }
        test::Check(c, test::Near(ascender->costPerSecond, 1.0f), "Steigklemme kostet 1 Ausdauer pro Sekunde",
                    ToString(ascender->costPerSecond));
        test::Check(c, test::Near(AscenderStaminaCost(60.0f, *ascender), 24.0f), "60 m mit Steigklemme: 24 Ausdauer",
                    ToString(AscenderStaminaCost(60.0f, *ascender)));
        StaminaRow negative = *ascender;
        negative.costPerSecond = -5.0f;
        test::Check(c, AscenderStaminaCost(60.0f, negative) == 0.0f, "Negativer Verbrauch zählt als 0");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    std::cout << "== Fixseil: Verankern (6.4) ==\n";
    TestAnchor(counter);
    std::cout << "\n== Fixseil: Steigklemme (6.4) ==\n";
    TestAscender(counter);
    std::cout << "\n== Fixseil: Länge und Rollen ==\n";
    TestLength(counter);

    std::cout << "\n== Fixseil: DT_Items.csv und DT_Ausdauer.csv ==\n";
    int badItems = 0;
    int badStamina = 0;
    const std::vector<ItemRow> items = test::LoadItems(dir, badItems);
    const std::vector<StaminaRow> stamina = test::LoadStamina(dir, badStamina);
    test::Check(counter, !items.empty() && badItems == 0 && !stamina.empty() && badStamina == 0,
                "DT_Items.csv und DT_Ausdauer.csv gelesen",
                dir + ": " + std::to_string(items.size()) + " / " + std::to_string(stamina.size()) + " Zeilen");
    TestTables(counter, items, stamina);
    return test::Finish(counter, "FixedRopeLogic");
}
