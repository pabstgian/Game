// FindLogicTest.cpp
// Tests für FindLogic (Übergabe 6, Teil C, plus Randfälle).
// Die Funde kommen aus DT_Funde.csv, die Abnutzung aus DT_Abnutzung.csv, die bekannten Items aus DT_Items.csv und
// DT_Waffen.csv (Spalte Name), die TextKeys aus Strings_DE.csv. Fehlt eine Datei, schlägt ein Check fehl.
// Aufruf: find_test [Ordner Werte] [Ordner Texte]
//         (Standard: ../../Vorbereitung/Werte ../../Vorbereitung/Texte, relativ zu Kollege/Aufgaben_6)
#include "../FindLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/Tables.h"

#include <cmath>
#include <cstddef>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    constexpr const char* kDefaultTextsDir = "../../Vorbereitung/Texte";
    constexpr std::size_t kFindRowCount = 10;
    constexpr float kMinFindAltitudeM = 1600.0f;   // Beginn der unteren Wand (Berg_Plan.md)
    constexpr float kMaxFindAltitudeM = 4350.0f;   // Gipfel (Berg_Plan.md)
    constexpr float kBrokenStartInCsv = 0.9f;      // KaputterFundStart von Steigeisen, Messer und Waffe (Übergabe)
    const float kNaN = std::numeric_limits<float>::quiet_NaN();

    const std::string kHeaderLine = "Name,Ort,Hoehe,Inhalt1,Menge1,Inhalt2,Menge2,Inhalt3,Menge3,Kaputt,TextKey,Riskant";
    const std::string kF01Line =
        "F01_Gisler,\"Leiche Gisler, untere Wand\",1750,Haken,2,Altmetall,1,Verband,1,false,TAGEBUCH_01,false";

    // Alle Tabellen, die der Test braucht
    struct Tables
    {
        std::vector<FindRow> finds;
        std::vector<WearRow> wear;
        std::vector<std::string> knownItems;    // Spalte Name aus DT_Items.csv und DT_Waffen.csv
        std::vector<std::string> weaponNames;   // Spalte Name aus DT_Waffen.csv
        std::vector<std::string> stringKeys;    // Keys aus Strings_DE.csv
        std::vector<std::string> stringErrors;  // Lesefehler aus Strings_DE.csv
    };

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    std::string Join(const std::vector<std::string>& names)
    {
        std::string out;
        for (const std::string& name : names)
        {
            out += (out.empty() ? "" : ", ") + name;
        }
        return out;
    }

    std::string Describe(const FindResult& result)
    {
        std::string out = result.firstTime ? "erstes Mal:" : "schon offen:";
        for (const FoundItem& found : result.items)
        {
            out += " " + found.item + " " + std::to_string(found.amount);
            out += found.broken ? " (kaputt " + ToString(found.wear) + ")" : " (wear " + ToString(found.wear) + ")";
        }
        return out + " / TextKey '" + result.textKey + "'";
    }

    // Item mit dieser Menge, normal (nicht kaputt, Abnutzung 0)
    bool IsNormal(const FoundItem& found, const std::string& item, int amount)
    {
        return found.item == item && found.amount == amount && !found.broken && found.wear == kNormalFoundWear;
    }

    // Item mit dieser Menge, kaputt mit dieser Abnutzung
    bool IsBroken(const FoundItem& found, const std::string& item, int amount, float wear)
    {
        return found.item == item && found.amount == amount && found.broken && test::Near(found.wear, wear);
    }

    // Genau ein Item, kaputt mit dieser Abnutzung
    bool OnlyBroken(const FindResult& result, const std::string& item, int amount, float wear)
    {
        return result.items.size() == 1 && IsBroken(result.items[0], item, amount, wear);
    }

    bool IsEmpty(const FindResult& result)
    {
        return !result.firstTime && result.items.empty() && result.textKey.empty();
    }

    FindRow MakeFind(const std::string& name, const std::string& item1, int amount1, const std::string& item2 = "",
                     int amount2 = 0, const std::string& item3 = "", int amount3 = 0, bool broken = false,
                     const std::string& textKey = "")
    {
        FindRow row{};
        row.name = name;
        row.location = "Testort";
        row.altitude = kMinFindAltitudeM;
        row.item1 = item1;
        row.amount1 = amount1;
        row.item2 = item2;
        row.amount2 = amount2;
        row.item3 = item3;
        row.amount3 = amount3;
        row.broken = broken;
        row.textKey = textKey;
        return row;
    }

    // Abnutzungszeile, bei der nur der Startwert kaputter Funde zählt
    WearRow MakeWear(const std::string& name, float brokenFindStart)
    {
        return WearRow{name, 0.01f, "Test", 0.5f, 1.0f, brokenFindStart};
    }

    std::vector<std::string> ParsedNames(const std::vector<FindRow>& finds, bool (*pick)(const FindRow&))
    {
        std::vector<std::string> names;
        for (const FindRow& row : finds)
        {
            if (pick(row))
            {
                names.push_back(row.name);
            }
        }
        return names;
    }

    bool IsBrokenFind(const FindRow& row)
    {
        return row.broken;
    }

    // ---- Tabelle DT_Funde.csv --------------------------------------------------

    void TestTable(test::Counter& c, const Tables& t)
    {
        std::set<std::string> names;
        bool ascending = true;
        bool inRange = true;
        bool emptyMatchesZero = true;
        bool everyFindHasItems = true;
        for (std::size_t i = 0; i < t.finds.size(); ++i)
        {
            const FindRow& row = t.finds[i];
            names.insert(row.name);
            ascending = ascending && (i == 0 || row.altitude > t.finds[i - 1].altitude);
            inRange = inRange && std::isfinite(row.altitude) && row.altitude >= kMinFindAltitudeM &&
                      row.altitude <= kMaxFindAltitudeM;
            emptyMatchesZero = emptyMatchesZero && row.item1.empty() == (row.amount1 == 0) &&
                               row.item2.empty() == (row.amount2 == 0) && row.item3.empty() == (row.amount3 == 0) &&
                               row.amount1 >= 0 && row.amount2 >= 0 && row.amount3 >= 0;
            everyFindHasItems = everyFindHasItems && !FindItemNames(row).empty();
        }
        test::Check(c, names.size() == t.finds.size() && names.count("") == 0, "Namen eindeutig und nicht leer");
        test::Check(c, ascending, "Höhen aufsteigend (F01 unten bis F10 oben)");
        test::Check(c, inRange, "Höhen zwischen 1600 und 4350 m (untere Wand bis Gipfel, Berg_Plan.md)");
        test::Check(c, emptyMatchesZero, "Inhalt leer genau dann, wenn Menge 0 (keine negativen Mengen)");
        test::Check(c, everyFindHasItems, "Jeder Fund enthält mindestens ein Item");

        std::vector<std::string> unknown;
        for (const FindRow& row : t.finds)
        {
            for (const std::string& item : FindItemNames(row))
            {
                if (!test::Contains(t.knownItems, item))
                {
                    unknown.push_back(row.name + ": " + item);
                }
            }
        }
        test::Check(c, !t.knownItems.empty() && unknown.empty(),
                    "Alle Inhalte stehen in DT_Items.csv oder DT_Waffen.csv (Übergabe)",
                    t.knownItems.empty() ? "keine Item-Namen gelesen" : "unbekannt: " + Join(unknown));

        std::vector<std::string> missingKeys;
        std::set<std::string> usedKeys;
        std::size_t keyCount = 0;
        for (const FindRow& row : t.finds)
        {
            if (row.textKey.empty())
            {
                continue;
            }
            ++keyCount;
            usedKeys.insert(row.textKey);
            if (!test::Contains(t.stringKeys, row.textKey))
            {
                missingKeys.push_back(row.name + ": " + row.textKey);
            }
        }
        test::Check(c, !t.stringKeys.empty() && t.stringErrors.empty() && missingKeys.empty(),
                    "Alle nicht leeren TextKeys stehen in Strings_DE.csv, ohne Lesefehler (Übergabe)",
                    "fehlt: " + Join(missingKeys) + " / Fehler: " + Join(t.stringErrors));
        test::Check(c, usedKeys.size() == keyCount, "Jede Tagebuchseite oder Notiz liegt nur in einem Fund");

        const std::vector<std::string> risky = ParsedNames(t.finds, IsRiskyFind);
        test::Check(c, risky == std::vector<std::string>{"F03_Ueberhang", "F04_Hoehle", "F07_Spalte", "F10_Grat"},
                    "Riskant sind genau F03, F04, F07, F10 (Übergabe)", Join(risky));
        const std::vector<std::string> broken = ParsedNames(t.finds, IsBrokenFind);
        test::Check(c, broken == std::vector<std::string>{"F04_Hoehle", "F06_Zelt"}, "Kaputt sind genau F04 und F06",
                    Join(broken));

        const FindRow* f01 = test::FindByName(t.finds, "F01_Gisler");
        test::Check(c, f01 && f01->location == "Leiche Gisler, untere Wand" && f01->altitude == 1750.0f &&
                           !f01->broken && !f01->risky,
                    "F01 aus der Datei: Ort mit Komma ganz gelesen, 1750 m, nicht kaputt, nicht riskant",
                    f01 ? f01->location + ", " + ToString(f01->altitude) : "F01 fehlt");
    }

    // ---- Öffnen ----------------------------------------------------------------

    void TestOpen(test::Counter& c, const Tables& t, const FindRow& f01, const FindRow& f02, const FindRow& f03,
                  const FindRow& f07)
    {
        std::set<std::string> opened;
        const FindResult first = OpenFind(f01, opened, t.wear, t.weaponNames);
        test::Check(c, first.firstTime && first.items.size() == 3 && IsNormal(first.items[0], "Haken", 2) &&
                           IsNormal(first.items[1], "Altmetall", 1) && IsNormal(first.items[2], "Verband", 1) &&
                           first.textKey == "TAGEBUCH_01",
                    "F01 zum ersten Mal: 3 Items (Haken 2, Altmetall 1, Verband 1) und TAGEBUCH_01 (Übergabe)",
                    Describe(first));

        const bool openedBefore = IsFindOpened(opened, f01);
        const bool markedNew = MarkFindOpened(opened, f01);
        const bool markedAgain = MarkFindOpened(opened, f01);
        test::Check(c, !openedBefore && markedNew && !markedAgain && opened.size() == 1 && IsFindOpened(opened, f01),
                    "MarkFindOpened: beim ersten Mal true, beim zweiten false; IsFindOpened vorher false, danach true");

        const FindResult second = OpenFind(f01, opened, t.wear, t.weaponNames);
        test::Check(c, IsEmpty(second), "F01 zum zweiten Mal: leer, firstTime false, kein TextKey (Übergabe)",
                    Describe(second));

        const FindResult other = OpenFind(f02, opened, t.wear, t.weaponNames);
        test::Check(c, other.firstTime && other.items.size() == 2 && IsNormal(other.items[0], "Kreide", 1) &&
                           IsNormal(other.items[1], "Energieriegel", 2) && other.textKey == "TAGEBUCH_02",
                    "F02 nach F01: noch voll (Kreide 1, Energieriegel 2, TAGEBUCH_02)", Describe(other));

        const std::set<std::string> otherTeam;
        test::Check(c, OpenFind(f01, otherTeam, t.wear, t.weaponNames).items.size() == 3,
                    "Anderes Team mit eigener Liste: F01 wieder voll (einmal pro Team)");

        const FindResult noText = OpenFind(f03, opened, t.wear, t.weaponNames);
        test::Check(c, noText.firstTime && noText.textKey.empty() && noText.items.size() == 2 &&
                           IsNormal(noText.items[0], "FixseilRolle", 1) && IsNormal(noText.items[1], "Haken", 3),
                    "F03 ohne TextKey: FixseilRolle 1, Haken 3, TextKey leer", Describe(noText));

        const FindResult glider = OpenFind(f07, opened, t.wear, t.weaponNames);
        test::Check(c, glider.firstTime && glider.items.size() == 1 && IsNormal(glider.items[0], "Gleitschirm", 1),
                    "F07: nur Gleitschirm 1 (leere Plätze fallen weg)", Describe(glider));
    }

    // ---- Kaputte Funde mit DT_Abnutzung.csv ------------------------------------

    void TestBroken(test::Counter& c, const Tables& t, const FindRow& f04, const FindRow& f06)
    {
        const WearRow* crampon = test::FindByName(t.wear, "Steigeisen");
        const WearRow* weapon = test::FindByName(t.wear, kWeaponWearRowName);
        const std::set<std::string> none;

        const FindResult tent = OpenFind(f06, none, t.wear, t.weaponNames);
        const bool tentShape = tent.firstTime && tent.items.size() == 3 && tent.textKey == "TAGEBUCH_10";
        test::Check(c, tentShape && IsBroken(tent.items[1], "Steigeisen", 1, kBrokenStartInCsv) &&
                           tent.items[1].wear == BrokenFindWear(*crampon),
                    "F06 (kaputt): Steigeisen mit Abnutzung 0.9 aus DT_Abnutzung.csv (Übergabe)", Describe(tent));
        test::Check(c, tentShape && IsNormal(tent.items[0], "Daunenjacke", 1) &&
                           IsNormal(tent.items[2], "Thermoskanne", 1),
                    "F06 (kaputt): Daunenjacke und Thermoskanne normal (Übergabe)", Describe(tent));

        const FindResult cave = OpenFind(f04, none, t.wear, t.weaponNames);
        test::Check(c, cave.firstTime && cave.items.size() == 2 && IsNormal(cave.items[0], "Altmetall", 3) &&
                           IsNormal(cave.items[1], "Funkgeraet", 1) && cave.textKey == "TAGEBUCH_03" &&
                           test::FindByName(t.wear, "Funkgeraet") == nullptr,
                    "F04 (kaputt): Altmetall 3 und Funkgeraet 1 normal, Funkgerät hat keine Abnutzungszeile",
                    Describe(cave));

        FindRow intact = f06;
        intact.broken = false;
        const FindResult intactTent = OpenFind(intact, none, t.wear, t.weaponNames);
        test::Check(c, intactTent.items.size() == 3 && IsNormal(intactTent.items[1], "Steigeisen", 1),
                    "Steigeisen in einem nicht kaputten Fund: normal, Abnutzung 0", Describe(intactTent));

        const FindRow pistolFind = MakeFind("Test_Pistole", "Pistole", 1, "", 0, "", 0, true);
        const FindResult withoutNames = OpenFind(pistolFind, none, t.wear);
        test::Check(c, withoutNames.items.size() == 1 && IsNormal(withoutNames.items[0], "Pistole", 1),
                    "Pistole im kaputten Fund ohne weaponNames: normal (keine eigene Zeile)", Describe(withoutNames));
        const FindResult withNames = OpenFind(pistolFind, none, t.wear, t.weaponNames);
        test::Check(c, weapon && withNames.items.size() == 1 &&
                           IsBroken(withNames.items[0], "Pistole", 1, kBrokenStartInCsv) &&
                           withNames.items[0].wear == BrokenFindWear(*weapon),
                    "Pistole im kaputten Fund mit weaponNames aus DT_Waffen.csv: Zeile Waffe, Abnutzung 0.9",
                    Describe(withNames));

        const FindRow knifeFind = MakeFind("Test_Messer", "Messer", 1, "Haken", 2, "", 0, true);
        const FindResult knife = OpenFind(knifeFind, none, t.wear, t.weaponNames);
        test::Check(c, knife.items.size() == 2 && IsBroken(knife.items[0], "Messer", 1, kBrokenStartInCsv) &&
                           IsNormal(knife.items[1], "Haken", 2),
                    "Messer (DT_Waffen.csv) im kaputten Fund mit den echten Zeilen: 0.9, Haken bleibt normal",
                    Describe(knife));
    }

    // ---- Ganzer Aufstieg -------------------------------------------------------

    void TestWholeClimb(test::Counter& c, const Tables& t)
    {
        std::set<std::string> opened;
        std::map<std::string, int> total;
        std::vector<std::string> brokenItems;
        int textKeys = 0;
        bool allFull = true;
        bool allMarked = true;
        for (const FindRow& row : t.finds)
        {
            const FindResult result = OpenFind(row, opened, t.wear, t.weaponNames);
            allFull = allFull && result.firstTime && !result.items.empty();
            for (const FoundItem& found : result.items)
            {
                total[found.item] += found.amount;
                if (found.broken)
                {
                    brokenItems.push_back(row.name + ": " + found.item);
                }
            }
            textKeys += result.textKey.empty() ? 0 : 1;
            allMarked = MarkFindOpened(opened, row) && allMarked;
        }
        test::Check(c, allFull && allMarked && opened.size() == kFindRowCount,
                    "Alle 10 Funde der Reihe nach: jeder gibt beim ersten Mal etwas und wird gemerkt");
        test::Check(c, total["Haken"] == 9 && total["Altmetall"] == 6 && total["Energieriegel"] == 5 &&
                           total["Funkgeraet"] == 2 && total["Gleitschirm"] == 1 && textKeys == 7,
                    "Zusammen 9 Haken, 6 Altmetall, 5 Energieriegel, 2 Funkgeraete, 1 Gleitschirm, 7 Texte",
                    "Haken " + std::to_string(total["Haken"]) + ", Altmetall " + std::to_string(total["Altmetall"]) +
                        ", Texte " + std::to_string(textKeys));
        test::Check(c, brokenItems == std::vector<std::string>{"F06_Zelt: Steigeisen"},
                    "Im ganzen Aufstieg ist nur das Steigeisen aus F06 kaputt", Join(brokenItems));

        bool allEmpty = true;
        for (const FindRow& row : t.finds)
        {
            allEmpty = allEmpty && IsEmpty(OpenFind(row, opened, t.wear, t.weaponNames));
        }
        test::Check(c, allEmpty, "Zweiter Durchgang: alle 10 Funde leer (auch kein zweites kaputtes Steigeisen aus F06)");
    }

    // ---- Ablauf im Koop (Beispiel aus FindLogic.h) -----------------------------

    // Was das Team insgesamt bekommen hat
    struct HandedOut
    {
        std::vector<FoundItem> items;
        std::vector<std::string> textKeys;
    };

    // Zweiter Teil des Ablaufs aus FindLogic.h: eintragen und nur bei true verteilen. Gibt MarkFindOpened zurück.
    bool MarkAndHandOut(const FindResult& result, std::set<std::string>& opened, const FindRow& find, HandedOut& team)
    {
        if (!MarkFindOpened(opened, find))
        {
            return false;
        }
        team.items.insert(team.items.end(), result.items.begin(), result.items.end());
        if (!result.textKey.empty())
        {
            team.textKeys.push_back(result.textKey);
        }
        return true;
    }

    void TestCoopFlow(test::Counter& c, const Tables& t, const FindRow& f06)
    {
        std::set<std::string> opened;
        HandedOut team;
        const FindResult playerA = OpenFind(f06, opened, t.wear, t.weaponNames);
        const FindResult playerB = OpenFind(f06, opened, t.wear, t.weaponNames);
        const bool markedA = MarkAndHandOut(playerA, opened, f06, team);
        const bool markedB = MarkAndHandOut(playerB, opened, f06, team);
        const FindResult playerC = OpenFind(f06, opened, t.wear, t.weaponNames);
        const bool markedC = MarkAndHandOut(playerC, opened, f06, team);

        std::size_t crampons = 0;
        for (const FoundItem& found : team.items)
        {
            if (found.item == "Steigeisen")
            {
                ++crampons;
            }
        }
        test::Check(c, playerA.firstTime && playerB.firstTime && markedA && !markedB && IsEmpty(playerC) && !markedC,
                    "Zwei Spieler öffnen F06 gleichzeitig (beide OpenFind vor dem Merken): beide Ergebnisse voll, "
                    "MarkFindOpened nur beim ersten true; ein dritter danach: leer, false",
                    "A " + Describe(playerA) + " | B " + Describe(playerB) + " | C " + Describe(playerC));
        test::Check(c, team.items.size() == 3 && crampons == 1 &&
                           IsBroken(team.items[1], "Steigeisen", 1, kBrokenStartInCsv) &&
                           team.textKeys == std::vector<std::string>{"TAGEBUCH_10"},
                    "Ablauf aus FindLogic.h (nur bei true verteilen): das Team bekommt F06 genau einmal "
                    "(3 Items, 1 kaputtes Steigeisen, TAGEBUCH_10 einmal)",
                    std::to_string(team.items.size()) + " Items, " + std::to_string(crampons) + " Steigeisen, " +
                        std::to_string(team.textKeys.size()) + " Texte");
    }

    // ---- Kaputte Funde mit eigenen Abnutzungszeilen ----------------------------

    void TestSyntheticWear(test::Counter& c)
    {
        const std::set<std::string> none;
        const std::vector<std::string> weapons{"Pistole", "Messer"};
        const std::vector<WearRow> rows{MakeWear("Steigeisen", 0.9f), MakeWear("Messer", 0.6f),
                                        MakeWear("Waffe", 0.7f)};

        const FindResult knife = OpenFind(MakeFind("T_Messer", "Messer", 1, "Pistole", 1, "", 0, true), none, rows,
                                          weapons);
        test::Check(c, knife.items.size() == 2 && IsBroken(knife.items[0], "Messer", 1, 0.6f) &&
                           IsBroken(knife.items[1], "Pistole", 1, 0.7f),
                    "Messer bekommt seine eigene Zeile (0.6), Pistole die Zeile Waffe (0.7)", Describe(knife));

        const std::vector<WearRow> noWeaponRow{MakeWear("Steigeisen", 0.9f)};
        const FindResult noWeapon = OpenFind(MakeFind("T_Pistole", "Pistole", 1, "", 0, "", 0, true), none,
                                             noWeaponRow, weapons);
        test::Check(c, noWeapon.items.size() == 1 && IsNormal(noWeapon.items[0], "Pistole", 1),
                    "Zeile Waffe fehlt: Pistole im kaputten Fund bleibt normal", Describe(noWeapon));

        const FindRow cramponFind = MakeFind("T_Steigeisen", "Steigeisen", 1, "", 0, "", 0, true);
        const FindResult noRows = OpenFind(cramponFind, none, {}, weapons);
        test::Check(c, noRows.firstTime && noRows.items.size() == 1 && IsNormal(noRows.items[0], "Steigeisen", 1),
                    "Ohne Abnutzungszeilen (leere Liste): kaputter Fund gibt normale Items", Describe(noRows));

        const FindResult tooHigh = OpenFind(cramponFind, none, {MakeWear("Steigeisen", 1.5f)});
        const FindResult notANumber = OpenFind(cramponFind, none, {MakeWear("Steigeisen", kNaN)});
        const FindResult negative = OpenFind(cramponFind, none, {MakeWear("Steigeisen", -0.5f)});
        test::Check(c, OnlyBroken(tooHigh, "Steigeisen", 1, kBrokenWear) &&
                           OnlyBroken(notANumber, "Steigeisen", 1, kNewWear) &&
                           OnlyBroken(negative, "Steigeisen", 1, kNewWear),
                    "KaputterFundStart 1.5 wird 1.0, NaN und -0.5 werden 0 (BrokenFindWear), kaputt bleibt true",
                    Describe(tooHigh) + " | " + Describe(notANumber) + " | " + Describe(negative));

        const FindResult twice =
            OpenFind(cramponFind, none, {MakeWear("Steigeisen", 0.4f), MakeWear("Steigeisen", 0.8f)});
        test::Check(c, OnlyBroken(twice, "Steigeisen", 1, 0.4f),
                    "Zwei Zeilen Steigeisen: die erste gilt (0.4)", Describe(twice));

        const FindResult lower =
            OpenFind(MakeFind("T_klein", "steigeisen", 1, "", 0, "", 0, true), none, rows, weapons);
        test::Check(c, lower.items.size() == 1 && IsNormal(lower.items[0], "steigeisen", 1),
                    "Item-Namen genau verglichen: 'steigeisen' (klein) hat keine Zeile, bleibt normal", Describe(lower));
    }

    // ---- Randfälle mit eigenen Zeilen ------------------------------------------

    void TestEdgeCases(test::Counter& c)
    {
        const std::vector<WearRow> noWear;
        std::set<std::string> opened;

        const FindRow junk = MakeFind("T_Leer", "", 2, "Haken", 0, "Kreide", -1, false, "TAGEBUCH_05");
        const FindResult junkResult = OpenFind(junk, opened, noWear);
        test::Check(c, junkResult.firstTime && junkResult.items.empty() && junkResult.textKey == "TAGEBUCH_05" &&
                           FindItemNames(junk).empty(),
                    "Leerer Name (Menge 2), Menge 0 und Menge -1 fallen weg, firstTime true, TextKey kommt mit",
                    Describe(junkResult));

        const FindRow gap = MakeFind("T_Luecke", "Verband", 1, "", 0, "Haken", 5);
        const FindResult gapResult = OpenFind(gap, opened, noWear);
        test::Check(c, gapResult.items.size() == 2 && IsNormal(gapResult.items[0], "Verband", 1) &&
                           IsNormal(gapResult.items[1], "Haken", 5),
                    "Reihenfolge wie in der CSV: Inhalt1 Verband, Inhalt3 Haken (Inhalt2 leer)", Describe(gapResult));

        const FindRow same = MakeFind("T_Doppelt", "Haken", 1, "Haken", 2);
        const FindResult sameResult = OpenFind(same, opened, noWear);
        test::Check(c, sameResult.items.size() == 2 && IsNormal(sameResult.items[0], "Haken", 1) &&
                           IsNormal(sameResult.items[1], "Haken", 2) &&
                           FindItemNames(same) == std::vector<std::string>{"Haken", "Haken"},
                    "Gleiches Item in zwei Spalten: zwei Einträge, nicht zusammengezählt", Describe(sameResult));

        const FindRow unnamed = MakeFind("", "Haken", 3, "", 0, "", 0, false, "TAGEBUCH_01");
        const std::set<std::string> withEmpty{""};
        const bool markedUnnamed = MarkFindOpened(opened, unnamed);
        test::Check(c, IsEmpty(OpenFind(unnamed, opened, noWear)) && IsEmpty(OpenFind(unnamed, withEmpty, noWear)) &&
                           IsEmpty(OpenFind(FindRow{}, opened, noWear)) && !markedUnnamed && opened.empty() &&
                           !IsFindOpened(withEmpty, unnamed),
                    "Leerer Fundname (auch FindRow{}): liefert nie etwas, MarkFindOpened false, Liste unverändert");

        const FindRow named = MakeFind("F01_Gisler", "Haken", 2);
        const std::set<std::string> otherCase{"f01_gisler", "F01_Gisler "};
        test::Check(c, OpenFind(named, otherCase, noWear).firstTime && !IsFindOpened(otherCase, named),
                    "Fundnamen genau verglichen: 'f01_gisler' und 'F01_Gisler ' öffnen F01 nicht");

        const FindRow tent = MakeFind("T_Zelt", "Daunenjacke", 1, "Steigeisen", 1, "Thermoskanne", 1, true);
        test::Check(c, FindItemNames(tent) == std::vector<std::string>{"Daunenjacke", "Steigeisen", "Thermoskanne"} &&
                           FindItemNames(FindRow{}).empty(),
                    "FindItemNames: Daunenjacke, Steigeisen, Thermoskanne in CSV-Reihenfolge; leerer Fund: leer",
                    Join(FindItemNames(tent)));
    }

    // ---- Parser ParseFindRow ---------------------------------------------------

    void TestParser(test::Counter& c)
    {
        const std::vector<std::string> header = SplitCsvLine(kHeaderLine);
        const auto f01 = ParseFindRow(header, kF01Line);
        test::Check(c, f01 && f01->name == "F01_Gisler" && f01->location == "Leiche Gisler, untere Wand" &&
                           f01->altitude == 1750.0f && f01->item1 == "Haken" && f01->amount1 == 2 &&
                           f01->item2 == "Altmetall" && f01->amount2 == 1 && f01->item3 == "Verband" &&
                           f01->amount3 == 1 && !f01->broken && f01->textKey == "TAGEBUCH_01" && !f01->risky,
                    "F01-Zeile: Ort mit Komma in Anführungszeichen ist ein Feld, alle Werte richtig");

        const std::vector<std::string> noRisky =
            SplitCsvLine("Name,Ort,Hoehe,Inhalt1,Menge1,Inhalt2,Menge2,Inhalt3,Menge3,Kaputt,TextKey");
        test::Check(c, !ParseFindRow(noRisky, "F10_Grat,Wechte,4250,Haken,4,,0,,0,false,"),
                    "Spalte Riskant fehlt: abgelehnt");

        test::Check(c, !ParseFindRow(header, "F10_Grat,Wechte,4250,Haken,4,,0,,0,false,") &&
                           !ParseFindRow(header, "F10_Grat,Wechte,4250,Haken,4,,0,,0,false,,true,x") &&
                           !ParseFindRow(header, "F01_Gisler,Leiche Gisler, untere Wand,1750,Haken,2,Altmetall,1,"
                                                 "Verband,1,false,TAGEBUCH_01,false"),
                    "Falsche Feldzahl (ein Feld zu wenig, eines zu viel, Komma im Ort ohne Anführungszeichen): "
                    "abgelehnt");

        const auto upper = ParseFindRow(header, "F04_Hoehle,Hoehle,2400,Altmetall,3,,0,,0,TRUE,,1");
        test::Check(c, !ParseFindRow(header, "F04_Hoehle,Hoehle,2400,Altmetall,3,,0,,0,ja,,true") &&
                           !ParseFindRow(header, "F04_Hoehle,Hoehle,2400,Altmetall,3,,0,,0,true,,nein") && upper &&
                           upper->broken && upper->risky,
                    "Wahrheitswert 'ja' oder 'nein': abgelehnt; TRUE und 1 gehen");

        test::Check(c, !ParseFindRow(header, "F01_Gisler,Ort,1750,Haken,zwei,,0,,0,false,,false") &&
                           !ParseFindRow(header, "F01_Gisler,Ort,1750,Haken,1.5,,0,,0,false,,false") &&
                           !ParseFindRow(header, "F01_Gisler,Ort,hoch,Haken,2,,0,,0,false,,false") &&
                           !ParseFindRow(header, "F01_Gisler,Ort,1750,Haken,2,,,,0,false,,false"),
                    "Menge 'zwei', '1.5' oder leer und Höhe 'hoch': abgelehnt");

        const std::vector<std::string> reordered =
            SplitCsvLine("Riskant,TextKey,Kaputt,Menge3,Inhalt3,Menge2,Inhalt2,Menge1,Inhalt1,Hoehe,Ort,Name");
        const auto f10 = ParseFindRow(reordered, "true,,false,0,,0,,4,Haken,4250,Wechte am Gipfelgrat,F10_Grat");
        test::Check(c, f10 && f10->name == "F10_Grat" && f10->location == "Wechte am Gipfelgrat" &&
                           f10->altitude == 4250.0f && f10->item1 == "Haken" && f10->amount1 == 4 &&
                           f10->item2.empty() && f10->amount2 == 0 && f10->item3.empty() && f10->amount3 == 0 &&
                           !f10->broken && f10->textKey.empty() && f10->risky,
                    "Andere Spaltenreihenfolge: gleiche Werte (F10 riskant, Haken 4)");

        const auto windows = ParseFindRow(header, "F07_Spalte,Gletscherspalte,3050,Gleitschirm,1,,0,,0,false,,true\r");
        test::Check(c, windows && windows->risky && windows->item1 == "Gleitschirm",
                    "Windows-Zeilenende (\\r): letzte Spalte Riskant trotzdem gelesen");
    }

    // ---- Tabellen lesen --------------------------------------------------------

    Tables LoadTables(test::Counter& c, const std::string& valuesDir, const std::string& textsDir)
    {
        Tables t;
        int badFinds = 0;
        int badWear = 0;
        int badItems = 0;
        int badWeapons = 0;
        t.finds = test::LoadFinds(valuesDir, badFinds);
        t.wear = test::LoadWear(valuesDir, badWear);
        const std::vector<ItemRow> items = test::LoadItems(valuesDir, badItems);
        const std::vector<WeaponRow> weapons = test::LoadWeapons(valuesDir, badWeapons);
        t.stringKeys = test::LoadStringKeys(textsDir, t.stringErrors);
        for (const ItemRow& item : items)
        {
            t.knownItems.push_back(item.name);
        }
        for (const WeaponRow& weapon : weapons)
        {
            t.knownItems.push_back(weapon.name);
            t.weaponNames.push_back(weapon.name);
        }

        test::Check(c, t.finds.size() == kFindRowCount && badFinds == 0, "DT_Funde.csv gelesen: 10 Zeilen, 0 fehlerhaft",
                    valuesDir + ": " + std::to_string(t.finds.size()) + " Zeilen, " + std::to_string(badFinds) +
                        " fehlerhaft");
        test::Check(c, badWear == 0 && test::FindByName(t.wear, "Steigeisen") && test::FindByName(t.wear, "Messer") &&
                           test::FindByName(t.wear, kWeaponWearRowName),
                    "DT_Abnutzung.csv gelesen: Steigeisen, Messer und Waffe vorhanden, 0 fehlerhaft",
                    std::to_string(t.wear.size()) + " Zeilen, " + std::to_string(badWear) + " fehlerhaft");
        test::Check(c, !items.empty() && badItems == 0 && test::Contains(t.weaponNames, "Pistole") &&
                           test::Contains(t.weaponNames, "Messer") && badWeapons == 0,
                    "DT_Items.csv und DT_Waffen.csv gelesen (Pistole und Messer sind Waffen), 0 fehlerhaft",
                    std::to_string(items.size()) + " Items, " + std::to_string(weapons.size()) + " Waffen");
        return t;
    }
}

int main(int argc, char** argv)
{
    const std::string valuesDir = argc > 1 ? argv[1] : kDefaultValuesDir;
    const std::string textsDir = argc > 2 ? argv[2] : kDefaultTextsDir;
    test::Counter counter;

    std::cout << "== Funde: Tabellen lesen ==\n";
    const Tables t = LoadTables(counter, valuesDir, textsDir);
    const FindRow* f01 = test::FindByName(t.finds, "F01_Gisler");
    const FindRow* f02 = test::FindByName(t.finds, "F02_Band");
    const FindRow* f03 = test::FindByName(t.finds, "F03_Ueberhang");
    const FindRow* f04 = test::FindByName(t.finds, "F04_Hoehle");
    const FindRow* f06 = test::FindByName(t.finds, "F06_Zelt");
    const FindRow* f07 = test::FindByName(t.finds, "F07_Spalte");
    const bool findsComplete = f01 && f02 && f03 && f04 && f06 && f07;
    const bool wearComplete = test::FindByName(t.wear, "Steigeisen") && test::FindByName(t.wear, kWeaponWearRowName);
    test::Check(counter, findsComplete, "DT_Funde.csv: F01, F02, F03, F04, F06 und F07 vorhanden");

    if (findsComplete && wearComplete)
    {
        std::cout << "\n== Funde: DT_Funde.csv ==\n";
        TestTable(counter, t);
        std::cout << "\n== Funde: Öffnen ==\n";
        TestOpen(counter, t, *f01, *f02, *f03, *f07);
        std::cout << "\n== Funde: Kaputte Funde (DT_Abnutzung.csv, DT_Waffen.csv) ==\n";
        TestBroken(counter, t, *f04, *f06);
        std::cout << "\n== Funde: Ganzer Aufstieg ==\n";
        TestWholeClimb(counter, t);
        std::cout << "\n== Funde: Ablauf im Koop (Beispiel aus FindLogic.h) ==\n";
        TestCoopFlow(counter, t, *f06);
    }

    std::cout << "\n== Funde: Kaputte Funde mit eigenen Abnutzungszeilen ==\n";
    TestSyntheticWear(counter);
    std::cout << "\n== Funde: Randfälle ==\n";
    TestEdgeCases(counter);
    std::cout << "\n== Funde: Parser ParseFindRow ==\n";
    TestParser(counter);

    return test::Finish(counter, "FindLogic");
}
