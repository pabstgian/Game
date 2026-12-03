// InventoryLogicTest.cpp
// Tests für InventoryLogic (Übergabe 2, Abschnitt 5, plus einige Randfälle).
// Ein Teil der Tests nimmt Gewicht und Plätze echter Waffen aus DT_Waffen.csv.
// Aufruf: inventory_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../InventoryLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/WeaponTable.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    // Toleranz aus der Übergabe-Tabelle für StaminaCostMultiplier
    constexpr float kMultiplierTolerance = 0.001f;

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    Item ToItem(const WeaponRow& w) { return Item{w.weight, w.inventorySlots}; }

    void TestMultiplier(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, StaminaCostMultiplier(5.0f) == 1.0f, "StaminaCostMultiplier(5.0) = 1.0",
                    ToString(StaminaCostMultiplier(5.0f)));
        test::Check(c, StaminaCostMultiplier(8.0f) == 1.0f, "StaminaCostMultiplier(8.0) = 1.0",
                    ToString(StaminaCostMultiplier(8.0f)));
        test::Check(c, test::Near(StaminaCostMultiplier(10.0f), 1.08f, kMultiplierTolerance),
                    "StaminaCostMultiplier(10.0) = 1.08", ToString(StaminaCostMultiplier(10.0f)));
        test::Check(c, StaminaCostMultiplier(0.0f) == 1.0f, "StaminaCostMultiplier(0.0) = 1.0",
                    ToString(StaminaCostMultiplier(0.0f)));

        // Zusätzlich
        test::Check(c, test::Near(StaminaCostMultiplier(20.0f), 1.48f, kMultiplierTolerance),
                    "StaminaCostMultiplier(20.0) = 1.48 (linear)", ToString(StaminaCostMultiplier(20.0f)));
        test::Check(c, StaminaCostMultiplier(-3.0f) == 1.0f, "Negatives Gewicht: 1.0");
        test::Check(c, StaminaCostMultiplier(std::numeric_limits<float>::quiet_NaN()) == 1.0f, "NaN: 1.0");
    }

    void TestSlots(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, CanAddItem(3, 4, 1), "CanAddItem(3, 4, 1) = true");
        test::Check(c, !CanAddItem(4, 4, 1), "CanAddItem(4, 4, 1) = false");
        test::Check(c, CanAddItem(3, 5, 2), "CanAddItem(3, 5, 2) = true");
        test::Check(c, !CanAddItem(4, 5, 2), "CanAddItem(4, 5, 2) = false");

        // Zusätzlich
        test::Check(c, CanAddItem(5, 5, 0), "Item ohne Platz (Messer) bei vollem Inventar: true");
        test::Check(c, !CanAddItem(6, 5, 0), "Überfülltes Inventar: auch ein Item ohne Platz passt nicht");
        test::Check(c, !CanAddItem(-1, 5, 1) && !CanAddItem(0, -1, 0) && !CanAddItem(0, 5, -1),
                    "Negative Werte: false");
        test::Check(c, !CanAddItem(1, 5, std::numeric_limits<int>::max()), "Sehr grosses Item: false, kein Überlauf");
        test::Check(c, CanAddItem(0, kMinSlots, kMinSlots) && CanAddItem(0, kMaxSlots, kMaxSlots),
                    "Leeres Inventar: ein Item, das alle Plätze braucht, passt genau");
    }

    void TestTotals(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        const std::vector<Item> three{{1.0f, 1}, {2.5f, 1}, {0.5f, 1}};
        test::Check(c, test::Near(TotalWeight(three), 4.0f), "TotalWeight mit 1.0, 2.5 und 0.5 kg = 4.0",
                    ToString(TotalWeight(three)));
        const std::vector<Item> empty;
        test::Check(c, TotalWeight(empty) == 0.0f && UsedSlots(empty) == 0,
                    "Leeres Inventar: TotalWeight = 0, UsedSlots = 0");

        // Zusätzlich
        test::Check(c, UsedSlots(three) == 3, "UsedSlots mit 3 Items zu je 1 Platz = 3");
        const std::vector<Item> invalid{{-2.0f, -1}, {1.0f, 2}};
        test::Check(c, test::Near(TotalWeight(invalid), 1.0f) && UsedSlots(invalid) == 2,
                    "Negative Gewichte und Plätze zählen als 0");
    }

    void TestWithWeapons(test::Counter& c, const std::vector<WeaponRow>& weapons)
    {
        const WeaponRow* rifle = test::FindWeapon(weapons, "Sturmgewehr");
        const WeaponRow* sniper = test::FindWeapon(weapons, "Scharfschuetzengewehr");
        const WeaponRow* knife = test::FindWeapon(weapons, "Messer");
        test::Check(c, rifle && sniper && knife,
                    "Sturmgewehr, Scharfschützengewehr und Messer in DT_Waffen.csv gefunden");
        if (!(rifle && sniper && knife))
        {
            return;
        }

        // Beide grossen Waffen: zusammen schwerer als 8 kg und so viele Plätze wie ein kleines Inventar
        const std::vector<Item> heavy{ToItem(*rifle), ToItem(*sniper)};
        const float weight = TotalWeight(heavy);
        const float expectedWeight = rifle->weight + sniper->weight;
        const float expectedMultiplier =
            kBaseStaminaCostMultiplier + (expectedWeight - kFreeWeightKg) * kExtraCostPerKg;
        test::Check(c, test::Near(weight, expectedWeight), "Sturmgewehr + Scharfschützengewehr: Gewicht aus der CSV",
                    ToString(weight) + " kg");
        test::Check(c, test::Near(StaminaCostMultiplier(weight), expectedMultiplier, kMultiplierTolerance) &&
                           StaminaCostMultiplier(weight) > kBaseStaminaCostMultiplier,
                    "Sturmgewehr + Scharfschützengewehr: Klettern kostet mehr Ausdauer",
                    "Faktor " + ToString(StaminaCostMultiplier(weight)));

        const int used = UsedSlots(heavy);
        test::Check(c, used == rifle->inventorySlots + sniper->inventorySlots,
                    "Sturmgewehr + Scharfschützengewehr: Plätze aus der CSV", std::to_string(used) + " Plätze");
        test::Check(c, CanAddItem(used, kMinSlots, knife->inventorySlots),
                    "Messer passt immer dazu (braucht keinen Platz)");
        const int freeSlots = kMaxSlots - used;
        test::Check(c, CanAddItem(used, kMaxSlots, freeSlots) && !CanAddItem(used, kMaxSlots, freeSlots + 1),
                    "Mit beiden grossen Waffen: genau die restlichen Plätze sind noch frei",
                    std::to_string(freeSlots) + " von " + std::to_string(kMaxSlots) + " frei");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;

    test::Counter counter;
    std::cout << "== Inventar: Gewicht und Ausdauer ==\n";
    TestMultiplier(counter);
    std::cout << "\n== Inventar: Plätze ==\n";
    TestSlots(counter);
    std::cout << "\n== Inventar: Summen ==\n";
    TestTotals(counter);

    int badRows = 0;
    const std::vector<WeaponRow> weapons = test::LoadWeapons(dir, badRows);
    std::cout << "\n== Inventar: mit echten Waffen aus DT_Waffen.csv ==\n";
    test::Check(counter, !weapons.empty() && badRows == 0, "DT_Waffen.csv gelesen",
                dir + ": " + std::to_string(weapons.size()) + " Waffen, " + std::to_string(badRows) +
                    " fehlerhafte Zeilen");
    TestWithWeapons(counter, weapons);
    return test::Finish(counter, "InventoryLogic");
}
