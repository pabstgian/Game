// LineLogicTest.cpp
// Tests für LineLogic (Übergabe 5, Teil D, plus Randfälle).
// Aufruf: line_test <Ordner mit den CSV-Dateien>
#include "../LineLogic.h"
#include "../../Tests/Tables.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    const float kNaN = std::numeric_limits<float>::quiet_NaN();

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    const char* Name(LineUse use)
    {
        switch (use)
        {
        case LineUse::Zipline:
            return "Rutsche";
        case LineUse::Traverse:
            return "Quergang";
        case LineUse::Unusable:
            return "nicht nutzbar";
        }
        return "?";
    }

    void TestSpan(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, CanSpanLine(30.0f, true, true), "30 m in Fels: ja");
        test::Check(c, !CanSpanLine(31.0f, true, true), "31 m: nein");
        test::Check(c, !CanSpanLine(20.0f, true, false) && !CanSpanLine(20.0f, false, true), "Eis an einem Ende: nein");
        test::Check(c, !LineHolds(3), "3 Spieler: reisst");

        // Zusätzlich
        test::Check(c, LineHolds(2) && LineHolds(1) && LineHolds(0), "0 bis 2 Spieler: hält");
        test::Check(c, LineHolds(-1), "Negativer Wert zählt als 0: hält");
        test::Check(c, !CanSpanLine(20.0f, false, false), "Eis an beiden Enden: nein");
        test::Check(c, !CanSpanLine(0.0f, true, true) && !CanSpanLine(-5.0f, true, true) && !CanSpanLine(kNaN, true, true),
                    "0 m, negativ und NaN: nein");
        test::Check(c, HasBoltsForLine(2) && !HasBoltsForLine(1), "Leine braucht 2 Bolzen");
        test::Check(c, HasBoltsForLine(1, true) && !HasBoltsForLine(0, true), "Mit eigenem Haken als Anker: 1 Bolzen");
    }

    void TestUse(test::Counter& c)
    {
        // Aus der Übergabe
        {
            const LineUse use = ClassifyLine(20.0f);
            const float t = LineTravelTime(30.0f, use);
            test::Check(c, use == LineUse::Zipline && test::Near(t, 5.0f), "20° abwärts: Rutsche, 30 m in 5 s",
                        std::string(Name(use)) + ", " + ToString(t) + " s");
        }
        {
            const LineUse use = ClassifyLine(0.0f);
            const float t = LineTravelTime(30.0f, use);
            test::Check(c, use == LineUse::Traverse && test::Near(t, 30.0f), "0°: Quergang, 30 m in 30 s",
                        std::string(Name(use)) + ", " + ToString(t) + " s");
        }
        test::Check(c, ClassifyLine(-20.0f) == LineUse::Unusable, "20° aufwärts: nicht nutzbar", Name(ClassifyLine(-20.0f)));

        // Zusätzlich: Grenzen
        test::Check(c, ClassifyLine(10.0f) == LineUse::Traverse && ClassifyLine(10.01f) == LineUse::Zipline,
                    "Grenze abwärts: 10° Quergang, 10.01° Rutsche");
        test::Check(c, ClassifyLine(-10.0f) == LineUse::Traverse && ClassifyLine(-10.01f) == LineUse::Unusable,
                    "Grenze aufwärts: −10° Quergang, −10.01° nicht nutzbar");
        test::Check(c, ClassifyLine(kNaN) == LineUse::Unusable, "NaN: nicht nutzbar");
        test::Check(c, LineTravelTime(30.0f, LineUse::Unusable) == kLineNotUsable, "Nicht nutzbar: Dauer −1");
        test::Check(c, LineTravelTime(-5.0f, LineUse::Zipline) == 0.0f && LineTravelTime(kNaN, LineUse::Traverse) == 0.0f,
                    "Negative Länge und NaN: 0 s");

        // Ausdauer und Schiessen
        test::Check(c, LineStaminaCost(30.0f, LineUse::Zipline) == 0.0f, "Rutsche: keine Ausdauer");
        test::Check(c, test::Near(LineStaminaCost(30.0f, LineUse::Traverse), 60.0f), "Quergang 30 m: 60 Ausdauer (2 pro s)",
                    ToString(LineStaminaCost(30.0f, LineUse::Traverse)));
        test::Check(c, test::Near(LineStaminaPerSecond(LineUse::Traverse), 2.0f), "Quergang: 2 Ausdauer pro Sekunde");
        test::Check(c, LineStaminaCost(30.0f, LineUse::Unusable) == 0.0f, "Nicht nutzbar: keine Ausdauer");
        test::Check(c, !CanShootOnLine(LineUse::Zipline), "Auf der Rutsche kann man nicht schiessen");
        test::Check(c, CanShootOnLine(LineUse::Traverse) == kCanShootOnTraverse, "Quergang: nach kCanShootOnTraverse");
    }

    void TestBolts(test::Counter& c)
    {
        test::Check(c, CanRetrieveBolt(2.0f, 5), "Bolzen in 2 m, 5 im Vorrat: zurückholen");
        test::Check(c, !CanRetrieveBolt(2.1f, 0), "Bolzen in 2.1 m: zu weit");
        test::Check(c, !CanRetrieveBolt(1.0f, 6), "6 im Vorrat: voll");
        test::Check(c, CanRetrieveBolt(0.0f, 0), "Direkt daneben, leerer Vorrat: ja");
        test::Check(c, !CanRetrieveBolt(1.0f, -1) && !CanRetrieveBolt(kNaN, 0) && !CanRetrieveBolt(-1.0f, 0),
                    "Negativer Vorrat, NaN, negative Distanz: nein");
    }

    void TestGrapple(test::Counter& c)
    {
        test::Check(c, CanGrapple(15.0f, true), "Enterhaken 15 m zu Vorsprung: ja");
        test::Check(c, !CanGrapple(15.1f, true), "15.1 m: zu weit");
        test::Check(c, !CanGrapple(10.0f, false), "Kein Vorsprung: nein");
        test::Check(c, !CanGrapple(0.0f, true) && !CanGrapple(kNaN, true), "0 m und NaN: nein");
        test::Check(c, test::Near(GrappleTime(15.0f), 3.75f), "15 m Zug: 3.75 s (4 m/s)", ToString(GrappleTime(15.0f)));
        test::Check(c, test::Near(GrappleTime(8.0f), 2.0f), "8 m Zug: 2 s");
        test::Check(c, GrappleTime(-3.0f) == 0.0f && GrappleTime(kNaN) == 0.0f, "Negativ und NaN: 0 s");
        test::Check(c, test::Near(GrappleStaminaCost(), 5.0f), "Enterhaken kostet einmalig 5 Ausdauer");
    }

    void TestTables(test::Counter& c, const std::vector<WeaponRow>& weapons, const std::vector<ItemRow>& items)
    {
        const WeaponRow* harpoon = test::FindByName(weapons, "Harpune");
        test::Check(c, harpoon != nullptr, "DT_Waffen.csv: Zeile Harpune vorhanden");
        if (harpoon)
        {
            test::Check(c, test::Near(harpoon->range, kMaxLineLengthM), "Reichweite der Harpune = kMaxLineLengthM (30 m)",
                        ToString(harpoon->range));
        }
        test::Check(c, test::FindByName(items, "EnterhakenWerfer") != nullptr, "DT_Items.csv: Item EnterhakenWerfer vorhanden");
    }

    void TestStaminaTable(test::Counter& c, const std::vector<StaminaRow>& stamina)
    {
        const StaminaRow* traverse = test::FindByName(stamina, "Quergang");
        test::Check(c, traverse && test::Near(traverse->costPerSecond, kTraverseStaminaPerSec) && traverse->costOneTime == 0.0f,
                    "DT_Ausdauer.csv: Quergang = kTraverseStaminaPerSec (2 pro s)");
        const StaminaRow* grapple = test::FindByName(stamina, "Enterhaken");
        test::Check(c, grapple && test::Near(grapple->costOneTime, kGrappleStaminaCost) && grapple->costPerSecond == 0.0f,
                    "DT_Ausdauer.csv: Enterhaken = kGrappleStaminaCost (einmalig 5)");
        test::Check(c, !CanShootOnLine(LineUse::Traverse) && !CanShootOnLine(LineUse::Zipline),
                    "Auf der Leine kein Schiessen (Rutsche und Quergang)");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    std::cout << "== Leine: spannen und halten (8.6) ==\n";
    TestSpan(counter);
    std::cout << "\n== Leine: Rutsche und Quergang (8.6) ==\n";
    TestUse(counter);
    std::cout << "\n== Leine: Bolzen ==\n";
    TestBolts(counter);
    std::cout << "\n== Enterhaken (8.7) ==\n";
    TestGrapple(counter);

    std::cout << "\n== Leine: DT_Waffen.csv und DT_Items.csv ==\n";
    int badWeapons = 0;
    int badItems = 0;
    const std::vector<WeaponRow> weapons = test::LoadWeapons(dir, badWeapons);
    const std::vector<ItemRow> items = test::LoadItems(dir, badItems);
    test::Check(counter, !weapons.empty() && badWeapons == 0 && !items.empty() && badItems == 0,
                "DT_Waffen.csv und DT_Items.csv gelesen",
                dir + ": " + std::to_string(weapons.size()) + " / " + std::to_string(items.size()) + " Zeilen");
    TestTables(counter, weapons, items);
    int badStamina = 0;
    const std::vector<StaminaRow> stamina = test::LoadStamina(dir, badStamina);
    test::Check(counter, !stamina.empty() && badStamina == 0, "DT_Ausdauer.csv gelesen");
    TestStaminaTable(counter, stamina);
    return test::Finish(counter, "LineLogic");
}
