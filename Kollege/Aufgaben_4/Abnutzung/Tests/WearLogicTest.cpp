// WearLogicTest.cpp
// Tests für WearLogic (Übergabe 4, Abschnitt 3, plus einige Randfälle).
// Die Werte kommen aus DT_Abnutzung.csv. Für Waffen wird IsJammed aus WeaponLogic (Übergabe 2) verwendet.
// Aufruf: wear_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../WearLogic.h"
#include "../../../Aufgaben_2/Waffen/WeaponLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/Tables.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    constexpr std::size_t kWearRowCount = 5;

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    struct Rows
    {
        const WearRow* crampon = nullptr;
        const WearRow* knife = nullptr;
        const WearRow* rope = nullptr;
        const WearRow* weapon = nullptr;
    };

    void TestCsv(test::Counter& c, const std::vector<WearRow>& all, const Rows& r)
    {
        bool sane = true;
        for (const WearRow& row : all)
        {
            sane = sane && row.wearPerUse > 0.0f && row.wearPerUse < 1.0f && row.effectFrom >= 0.0f &&
                   row.effectFrom < 1.0f && row.effectMax > 0.0f && row.brokenFindStart > 0.0f &&
                   row.brokenFindStart <= 1.0f && !row.use.empty();
        }
        test::Check(c, sane, "CSV: alle Werte im sinnvollen Bereich (Abnutzung 0..1, WirkungAb unter 1)");
        test::Check(c, r.weapon->effectFrom == kJamThreshold,
                    "CSV: WirkungAb der Waffe = kJamThreshold in WeaponLogic.h (0.8), keine zweite Schwelle",
                    ToString(r.weapon->effectFrom));
        test::Check(c, r.crampon->use == "pro Tritt auf Eis" && r.rope->use == "pro harter Sturz",
                    "CSV: Spalte Gebrauch wird als Text gelesen");
    }

    void TestWear(test::Counter& c, const Rows& r)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(WearAfterUse(0.0f, *r.crampon, 100), 0.2f), "Steigeisen 0.0, 100 Tritte: 0.2",
                    ToString(WearAfterUse(0.0f, *r.crampon, 100)));
        test::Check(c, WearAfterUse(0.99f, *r.crampon, 10) == 1.0f, "Steigeisen 0.99, 10 Tritte: 1.0 (nie mehr)",
                    ToString(WearAfterUse(0.99f, *r.crampon, 10)));

        // Zusätzlich
        test::Check(c, test::Near(WearAfterUse(0.0f, *r.knife), 0.01f), "Ohne Anzahl: ein Gebrauch (Messer +0.01)");
        test::Check(c, test::Near(WearAfterUse(0.5f, *r.rope, 2), 0.6f), "Seil 0.5, 2 harte Stürze: 0.6");
        test::Check(c, WearAfterUse(0.3f, *r.crampon, 0) == 0.3f && WearAfterUse(0.3f, *r.crampon, -5) == 0.3f,
                    "0 oder negative Anzahl: unverändert");
        test::Check(c, WearAfterUse(-0.5f, *r.crampon, 0) == 0.0f && WearAfterUse(1.5f, *r.crampon, 0) == 1.0f,
                    "Ungültige Abnutzung wird auf 0..1 begrenzt");
        test::Check(c, test::Near(WearAfterUse(std::numeric_limits<float>::quiet_NaN(), *r.knife), 0.01f),
                    "Abnutzung NaN zählt als 0");
    }

    void TestEffects(test::Counter& c, const Rows& r)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, CramponSlipChance(0.5f, *r.crampon) == 0.0f, "Rutsch-Chance bei 0.5: 0",
                    ToString(CramponSlipChance(0.5f, *r.crampon)));
        test::Check(c, test::Near(CramponSlipChance(0.75f, *r.crampon), 0.075f), "Rutsch-Chance bei 0.75: 0.075",
                    ToString(CramponSlipChance(0.75f, *r.crampon)));
        test::Check(c, test::Near(CramponSlipChance(1.0f, *r.crampon), 0.15f), "Rutsch-Chance bei 1.0: 0.15",
                    ToString(CramponSlipChance(1.0f, *r.crampon)));
        test::Check(c, test::Near(KnifeCutTimeFactor(0.0f, *r.knife), 1.0f) && test::Near(KnifeCutTimeFactor(0.5f, *r.knife), 2.0f) &&
                           test::Near(KnifeCutTimeFactor(1.0f, *r.knife), 3.0f),
                    "Messer-Faktor bei 0 / 0.5 / 1.0: 1.0 / 2.0 / 3.0",
                    ToString(KnifeCutTimeFactor(0.0f, *r.knife)) + " / " + ToString(KnifeCutTimeFactor(0.5f, *r.knife)) +
                        " / " + ToString(KnifeCutTimeFactor(1.0f, *r.knife)));
        test::Check(c, RopeBreakChance(0.6f, *r.rope) == 0.0f && test::Near(RopeBreakChance(0.8f, *r.rope), 0.25f) &&
                           test::Near(RopeBreakChance(1.0f, *r.rope), 0.5f),
                    "Seil-Reiss-Chance bei 0.6 / 0.8 / 1.0: 0 / 0.25 / 0.5",
                    ToString(RopeBreakChance(0.6f, *r.rope)) + " / " + ToString(RopeBreakChance(0.8f, *r.rope)) + " / " +
                        ToString(RopeBreakChance(1.0f, *r.rope)));

        // Zusätzlich
        test::Check(c, CramponSlipChance(0.2f, *r.crampon) == 0.0f && RopeBreakChance(0.3f, *r.rope) == 0.0f,
                    "Unter WirkungAb: keine Wirkung");
        test::Check(c, test::Near(CramponSlipChance(2.0f, *r.crampon), 0.15f) && test::Near(KnifeCutTimeFactor(5.0f, *r.knife), 3.0f),
                    "Über 1.0: wie bei 1.0 (begrenzt)");
        test::Check(c, test::Near(KnifeCutTimeFactor(0.1f, *r.knife), 1.2f), "Messer wirkt ab 0 (WirkungAb 0): 0.1 gibt 1.2");
        WearRow never = *r.crampon;
        never.effectFrom = 1.0f;
        test::Check(c, CramponSlipChance(1.0f, never) == 0.0f, "WirkungAb 1.0: wirkt nie (keine Division durch 0)");
        test::Check(c, test::Near(WearEffectShare(0.75f, *r.crampon), 0.5f), "WearEffectShare: Steigeisen 0.75 ist halb");
    }

    void TestRepair(test::Counter& c, const Rows& r)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, Repair(0.9f, true) == 0.0f, "Repair(0.9, true): 0");
        test::Check(c, Repair(0.9f, false) == 0.9f, "Repair(0.9, false): 0.9");
        {
            const float broken = BrokenFindWear(*r.weapon);
            const float threshold = r.weapon->effectFrom;
            test::Check(c, test::Near(broken, 0.9f) && IsJammed(broken, threshold) && !IsJammed(Repair(broken, true), threshold),
                        "Kaputte Waffe (0.9): IsJammed true, nach Reparatur im Lager false", ToString(broken));
            test::Check(c, IsJammed(Repair(broken, false), threshold), "Kaputte Waffe ausserhalb des Lagers: klemmt weiter");
        }

        // Zusätzlich
        test::Check(c, test::Near(BrokenFindWear(*r.crampon), 0.9f) && test::Near(BrokenFindWear(*r.knife), 0.9f) &&
                           test::Near(BrokenFindWear(*r.rope), 0.8f),
                    "Kaputte Funde: Steigeisen 0.9, Messer 0.9, Seil 0.8 (aus der CSV)");
        {
            // Prompt 8.12, „Fertig wenn“: ein stumpfes Steigeisen rutscht, nach dem Schleifen im Lager greift es wieder
            const float blunt = BrokenFindWear(*r.crampon);
            test::Check(c, CramponSlipChance(blunt, *r.crampon) > 0.0f &&
                               CramponSlipChance(Repair(blunt, true), *r.crampon) == 0.0f,
                        "Stumpfes Steigeisen rutscht, nach dem Schleifen im Lager nicht mehr",
                        ToString(CramponSlipChance(blunt, *r.crampon)));
        }
        {
            const float worn = WearAfterUse(0.0f, *r.weapon, 399);
            const float jammed = WearAfterUse(0.0f, *r.weapon, 401);
            test::Check(c, !IsJammed(worn, r.weapon->effectFrom) && IsJammed(jammed, r.weapon->effectFrom),
                        "Neue Waffe: nach 399 Schuss klemmt sie noch nicht, nach 401 schon (0.002 pro Schuss)");
        }
        test::Check(c, Repair(-1.0f, false) == 0.0f && Repair(3.0f, false) == 1.0f, "Ausserhalb des Lagers: auf 0..1 begrenzt");
    }

    void TestRoll(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, Roll(0.15f, 0.10f), "Roll(0.15, 0.10): true");
        test::Check(c, !Roll(0.15f, 0.20f), "Roll(0.15, 0.20): false");

        // Zusätzlich
        test::Check(c, !Roll(0.0f, 0.0f), "Chance 0: trifft nie, auch nicht bei Zufall 0");
        test::Check(c, Roll(1.0f, 0.9999f), "Chance 1: trifft immer (Zufall unter 1)");
        test::Check(c, !Roll(0.15f, 0.15f), "Genau auf der Grenze: false (Zufall muss kleiner sein)");
        test::Check(c, !Roll(0.5f, std::numeric_limits<float>::quiet_NaN()) && !Roll(std::numeric_limits<float>::quiet_NaN(), 0.1f),
                    "NaN: false");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    int bad = 0;
    const std::vector<WearRow> rows = test::LoadWear(dir, bad);
    Rows r;
    r.crampon = test::FindByName(rows, "Steigeisen");
    r.knife = test::FindByName(rows, "Messer");
    r.rope = test::FindByName(rows, "Seil");
    r.weapon = test::FindByName(rows, "Waffe");
    const bool complete = r.crampon && r.knife && r.rope && r.weapon;

    std::cout << "== Abnutzung: DT_Abnutzung.csv ==\n";
    test::Check(counter, rows.size() == kWearRowCount && bad == 0 && complete,
                "DT_Abnutzung.csv gelesen: Steigeisen, BessereSteigeisen, Messer, Seil, Waffe",
                dir + ": " + std::to_string(rows.size()) + " Zeilen, " + std::to_string(bad) + " fehlerhaft");
    if (!complete)
    {
        return test::Finish(counter, "WearLogic");
    }
    TestCsv(counter, rows, r);

    std::cout << "\n== Abnutzung: Gebrauch ==\n";
    TestWear(counter, r);
    std::cout << "\n== Abnutzung: Wirkung ==\n";
    TestEffects(counter, r);
    std::cout << "\n== Abnutzung: Reparatur und kaputte Funde ==\n";
    TestRepair(counter, r);
    std::cout << "\n== Abnutzung: Zufall ==\n";
    TestRoll(counter);

    std::cout << "\n== Abnutzung: Ladehemmung als Chance ==\n";
    test::Check(counter, WeaponJamChance(0.8f, *r.weapon) == 0.0f, "Waffe bei 0.8: Chance 0");
    test::Check(counter, test::Near(WeaponJamChance(0.9f, *r.weapon), 0.5f), "Waffe bei 0.9: Chance 50 %");
    test::Check(counter, test::Near(WeaponJamChance(1.0f, *r.weapon), 1.0f), "Waffe bei 1.0: Chance 100 %");

    std::cout << "\n== Abnutzung: Bessere Steigeisen ==\n";
    const WearRow* better = test::FindByName(rows, "BessereSteigeisen");
    test::Check(counter, better != nullptr, "Zeile BessereSteigeisen vorhanden");
    if (better)
    {
        test::Check(counter, test::Near(WearAfterUse(0.0f, *better, 100), 0.1f),
                    "100 Tritte: 0.1 (halb so schnell wie normale Steigeisen)");
        test::Check(counter, test::Near(CramponSlipChance(0.75f, *better), 0.5f * CramponSlipChance(0.75f, *r.crampon)),
                    "Rutsch-Chance halb so gross wie bei normalen Steigeisen");
    }
    return test::Finish(counter, "WearLogic");
}
