// WeaponLogicTest.cpp
// Tests für WeaponLogic (Übergabe 2, Abschnitt 4, plus einige Randfälle).
// Die Waffen kommen aus DT_Waffen.csv.
// Aufruf: weapon_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../WeaponLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/WeaponTable.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    // Testwerte (keine Spielwerte)
    constexpr float kFullStamina = 100.0f;
    constexpr float kJustBelow = 0.5f; // so viel weniger Ausdauer als ein Schuss kostet

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    void TestBreathHold(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(BreathHoldCost(1.0f), 8.0f), "BreathHoldCost(1.0) = 8.0",
                    ToString(BreathHoldCost(1.0f)));
        test::Check(c, test::Near(BreathHoldCost(4.0f), 32.0f), "BreathHoldCost(4.0) = 32.0",
                    ToString(BreathHoldCost(4.0f)));
        test::Check(c, test::Near(BreathHoldCost(10.0f), 32.0f), "BreathHoldCost(10.0) = 32.0 (max. 4 Sekunden)",
                    ToString(BreathHoldCost(10.0f)));
        test::Check(c, BreathHoldCost(-1.0f) == 0.0f, "BreathHoldCost(-1.0) = 0.0",
                    ToString(BreathHoldCost(-1.0f)));

        // Zusätzlich
        test::Check(c, test::Near(BreathHoldCost(2.5f), 20.0f), "BreathHoldCost(2.5) = 20.0",
                    ToString(BreathHoldCost(2.5f)));
        test::Check(c, BreathHoldCost(0.0f) == 0.0f, "BreathHoldCost(0.0) = 0.0");
        test::Check(c, BreathHoldCost(std::numeric_limits<float>::quiet_NaN()) == 0.0f, "BreathHoldCost(NaN) = 0.0");
    }

    void TestFireAndReload(test::Counter& c, const std::vector<WeaponRow>& weapons)
    {
        const WeaponRow* pistol = test::FindWeapon(weapons, "Pistole");
        const WeaponRow* revolver = test::FindWeapon(weapons, "Revolver");
        const WeaponRow* sniper = test::FindWeapon(weapons, "Scharfschuetzengewehr");
        const WeaponRow* rifle = test::FindWeapon(weapons, "Sturmgewehr");
        const WeaponRow* knife = test::FindWeapon(weapons, "Messer");

        test::Check(c, pistol && revolver && sniper && rifle && knife,
                    "Pistole, Revolver, Scharfschützengewehr, Sturmgewehr und Messer in DT_Waffen.csv gefunden");
        if (!(pistol && revolver && sniper && rifle && knife))
        {
            return;
        }

        // Aus der Übergabe-Tabelle (Magazin jeweils voll, Grösse aus der CSV)
        test::Check(c, !CanFire(*sniper, kFullStamina, false, sniper->magazine),
                    "Scharfschützengewehr, Ausdauer 100, ungesichert: CanFire = false (zweihändig)");
        test::Check(c, CanFire(*sniper, kFullStamina, true, sniper->magazine),
                    "Scharfschützengewehr, Ausdauer 100, gesichert: CanFire = true");
        test::Check(c, CanFire(*pistol, kFullStamina, false, pistol->magazine),
                    "Pistole, Ausdauer 100, ungesichert: CanFire = true (einhändig)");
        test::Check(c, !CanFire(*pistol, kFullStamina, false, 0), "Pistole, Magazin 0: CanFire = false");
        test::Check(c, !CanFire(*pistol, pistol->staminaPerShot - kJustBelow, false, pistol->magazine),
                    "Pistole, Ausdauer unter Schusskosten: CanFire = false",
                    "Schusskosten laut CSV " + ToString(pistol->staminaPerShot));
        test::Check(c, !CanReload(*revolver, false), "Revolver, ungesichert: CanReload = false");
        test::Check(c, CanReload(*revolver, true), "Revolver, gesichert: CanReload = true");
        test::Check(c, CanReload(*pistol, false), "Pistole, ungesichert: CanReload = true");

        // Zweihändige Waffen laden nur gesichert nach (Entscheidung von Gian)
        test::Check(c, !CanReload(*rifle, false), "Sturmgewehr, ungesichert: CanReload = false");
        test::Check(c, CanReload(*rifle, true), "Sturmgewehr, gesichert: CanReload = true");
        test::Check(c, !CanReload(*sniper, false), "Scharfschützengewehr, ungesichert: CanReload = false");
        test::Check(c, CanReload(*sniper, true), "Scharfschützengewehr, gesichert: CanReload = true");

        // Jede Waffe ausser dem Messer belegt genau einen Inventarplatz (Entscheidung von Gian)
        bool allOneSlot = true;
        for (const WeaponRow& weapon : weapons)
        {
            if (weapon.name != "Messer" && weapon.inventorySlots != 1)
            {
                allOneSlot = false;
            }
        }
        test::Check(c, allOneSlot, "Jede Waffe ausser dem Messer belegt genau 1 Inventarplatz");

        // Nachladen an der Wand dauert 1.5-mal so lang (Entscheidung von Gian)
        test::Check(c, test::Near(ReloadTime(*pistol, true), pistol->reloadTime),
                    "Pistole, gesichert: Nachladezeit wie in der CSV", ToString(ReloadTime(*pistol, true)));
        test::Check(c, test::Near(ReloadTime(*pistol, false), pistol->reloadTime * 1.5f),
                    "Pistole, ungesichert: 1.5-mal so lang", ToString(ReloadTime(*pistol, false)));
        test::Check(c, ReloadTime(*pistol, false) > ReloadTime(*pistol, true),
                    "Pistole: hängend nachladen dauert länger als gesichert");

        // Zusätzlich
        test::Check(c, CanFire(*pistol, pistol->staminaPerShot, false, pistol->magazine),
                    "Pistole, Ausdauer genau gleich Schusskosten: CanFire = true");
        test::Check(c, !CanFire(*pistol, kFullStamina, true, -1), "Negatives Magazin: CanFire = false");
        test::Check(c, !CanFire(*rifle, kFullStamina, false, rifle->magazine),
                    "Sturmgewehr ungesichert: CanFire = false (zweihändig)");
        test::Check(c, CanFire(*revolver, kFullStamina, false, revolver->magazine),
                    "Revolver ungesichert mit voller Ausdauer: CanFire = true (einhändig)");
        test::Check(c, !CanFire(*revolver, revolver->staminaPerShot - kJustBelow, true, revolver->magazine),
                    "Revolver mit weniger Ausdauer als ein Schuss kostet: CanFire = false",
                    "Schusskosten laut CSV " + ToString(revolver->staminaPerShot));
        test::Check(c, !CanFire(*knife, kFullStamina, true, knife->magazine),
                    "Messer (Magazin 0): CanFire = false, Nahkampf ist nicht Teil dieser Logik");

        // Regel über NurGesichertBenutzbar, unabhängig von der Zahl der Hände
        WeaponRow oneHandedButSecuredOnly = *pistol;
        oneHandedButSecuredOnly.usableOnlyWhenSecured = true;
        test::Check(c, !CanFire(oneHandedButSecuredOnly, kFullStamina, false, pistol->magazine) &&
                           CanFire(oneHandedButSecuredOnly, kFullStamina, true, pistol->magazine),
                    "Einhändig, aber NurGesichertBenutzbar = true: nur gesichert");
        WeaponRow twoHandedWithoutFlag = *sniper;
        twoHandedWithoutFlag.usableOnlyWhenSecured = false;
        test::Check(c, !CanFire(twoHandedWithoutFlag, kFullStamina, false, sniper->magazine),
                    "Zweihändig, auch wenn NurGesichertBenutzbar = false: nur gesichert");

        // Prüft die Werte selbst: passen die CSV-Spalten zu den Regeln aus dem Prompt?
        bool handsMatchFlag = true;
        std::string mismatches;
        for (const WeaponRow& w : weapons)
        {
            if ((w.hands >= kTwoHanded) != w.usableOnlyWhenSecured)
            {
                handsMatchFlag = false;
                mismatches += w.name + " ";
            }
        }
        test::Check(c, handsMatchFlag, "CSV: zweihändig genau dann, wenn NurGesichertBenutzbar = true", mismatches);
        test::Check(c, revolver->reloadOnlyWhenSecured && !pistol->reloadOnlyWhenSecured,
                    "CSV: Revolver lädt nur gesichert nach, Pistole auch hängend (Prompt 5.2, 8.2)");
    }

    void TestJam(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, !IsJammed(0.79f), "IsJammed(0.79) = false");
        test::Check(c, IsJammed(0.8f), "IsJammed(0.8) = true");

        // Zusätzlich
        test::Check(c, !IsJammed(0.0f) && IsJammed(1.0f), "IsJammed(0.0) = false, IsJammed(1.0) = true");
        test::Check(c, IsJammed(0.5f, 0.5f) && !IsJammed(0.49f, 0.5f), "Eigene Schwelle 0.5 wird verwendet");
        test::Check(c, !IsJammed(std::numeric_limits<float>::quiet_NaN()), "IsJammed(NaN) = false");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;

    test::Counter counter;
    int badRows = 0;
    const std::vector<WeaponRow> weapons = test::LoadWeapons(dir, badRows);

    std::cout << "== Waffen: DT_Waffen.csv ==\n";
    test::Check(counter, !weapons.empty() && badRows == 0, "DT_Waffen.csv gelesen",
                dir + ": " + std::to_string(weapons.size()) + " Waffen, " + std::to_string(badRows) +
                    " fehlerhafte Zeilen");
    std::cout << "\n== Waffen: Atem anhalten ==\n";
    TestBreathHold(counter);
    std::cout << "\n== Waffen: Schiessen und Nachladen ==\n";
    TestFireAndReload(counter, weapons);
    std::cout << "\n== Waffen: Ladehemmung ==\n";
    TestJam(counter);
    return test::Finish(counter, "WeaponLogic");
}
