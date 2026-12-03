// CampLogicTest.cpp
// Tests für CampLogic (Übergabe 6, Teil D, plus Randfälle und ganze Abläufe).
// Prüft gegen die echten Dateien DT_Lagerkiste.csv, DT_Schwierigkeit.csv und DT_Items.csv.
// Aufruf: camp_test [Ordner Werte]   (Standard: ../../Vorbereitung/Werte, relativ zu Kollege/Aufgaben_6)
#include "../CampLogic.h"
#include "../../Tests/Tables.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();
    const int kIntMax = std::numeric_limits<int>::max();

    // Namen kurz, damit die Tests lesbar bleiben (Item-Namen = Spaltennamen in DT_Lagerkiste.csv)
    const std::string kPiton = csv_columns::kPitons;
    const std::string kBar = csv_columns::kEnergyBars;
    const std::string kBandage = csv_columns::kBandages;
    const std::string kChalk = csv_columns::kChalk;
    const std::string kRoll = csv_columns::kFixedRopeRolls;

    // Tabelle der Übergabe (Teil D): Lager, Haken, Energieriegel, Verband, Kreide, FixseilRolle
    constexpr int kCampCount = 5;
    constexpr int kHandoverCrates[kCampCount][6] = {
        {0, 16, 4, 4, 2, 2}, {1, 12, 3, 3, 2, 2}, {2, 12, 3, 3, 1, 2}, {3, 10, 2, 2, 1, 2}, {4, 8, 2, 2, 1, 1},
    };

    CrateRow HandoverRow(int index)
    {
        const int* v = kHandoverCrates[index];
        return CrateRow{v[0], v[1], v[2], v[3], v[4], v[5]};
    }

    ItemCounts Counts(int pitons, int bars, int bandages, int chalk, int rolls)
    {
        ItemCounts counts;
        const std::pair<std::string, int> entries[] = {
            {kPiton, pitons}, {kBar, bars}, {kBandage, bandages}, {kChalk, chalk}, {kRoll, rolls}};
        for (const auto& [item, amount] : entries)
        {
            if (amount > 0)
            {
                counts[item] = amount;
            }
        }
        return counts;
    }

    std::string Describe(const ItemCounts& counts)
    {
        std::ostringstream out;
        for (const auto& [item, amount] : counts)
        {
            out << item << "=" << amount << " ";
        }
        return counts.empty() ? "leer" : out.str();
    }

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    // Schwierigkeit aus der echten Tabelle. Fehlt sie, eine Zeile mit Faktor 0 (dann schlagen die Checks fehl).
    DifficultyRow Difficulty(const std::vector<DifficultyRow>& rows, const std::string& name)
    {
        const DifficultyRow* row = test::FindDifficulty(rows, name);
        return row != nullptr ? *row : DifficultyRow{};
    }

    // Kisten-Zeile aus der echten Tabelle. Fehlt sie, eine leere Zeile (dann schlagen die Checks fehl).
    CrateRow Crate(const std::vector<CrateRow>& rows, int camp)
    {
        const CrateRow* row = CrateRowForCamp(rows, camp);
        return row != nullptr ? *row : CrateRow{camp, 0, 0, 0, 0, 0};
    }

    struct Tables
    {
        std::vector<CrateRow> crates;
        std::vector<std::string> crateHeader;
        std::vector<DifficultyRow> difficulties;
        std::vector<ItemRow> items;
        int badCrates = 0;
        int badDifficulties = 0;
        int badItems = 0;
    };

    Tables LoadAll(const std::string& dir)
    {
        Tables t;
        t.crates = test::LoadCrates(dir, t.badCrates);
        t.difficulties = test::LoadDifficulties(dir, t.badDifficulties);
        t.items = test::LoadItems(dir, t.badItems);
        std::ifstream file(dir + "/" + test::kCrateFile);
        std::string headerLine;
        if (std::getline(file, headerLine))
        {
            t.crateHeader = SplitCsvLine(headerLine);
        }
        return t;
    }

    bool IsItem(const std::vector<ItemRow>& items, const std::string& name)
    {
        return test::FindByName(items, name) != nullptr;
    }

    void TestShelter(test::Counter& c)
    {
        std::set<std::string> used;
        test::Check(c, CanRestInShelter("Schachtel_1", used), "Erste Rast in einer Schachtel: ja (Übergabe)");
        MarkShelterUsed(used, "Schachtel_1");
        test::Check(c, !CanRestInShelter("Schachtel_1", used), "Zweite Rast in derselben Schachtel: nein (Übergabe)");
        test::Check(c, CanRestInShelter("Schachtel_2", used), "Rast in einer anderen Schachtel: ja (Übergabe)");

        std::set<std::string> marks;
        const bool first = MarkShelterUsed(marks, "A");
        const bool second = MarkShelterUsed(marks, "A");
        test::Check(c, first && !second && marks.size() == 1,
                    "MarkShelterUsed: true beim ersten Mal, false beim zweiten, nur ein Eintrag");
        const bool emptyMarked = MarkShelterUsed(marks, "");
        test::Check(c, !CanRestInShelter("", {}) && !emptyMarked && marks.size() == 1,
                    "Leere Id: keine Rast, wird nicht eingetragen");
        test::Check(c, CanRestInShelter("a", marks) && CanRestInShelter("A ", marks) && !CanRestInShelter("A", marks),
                    "Id wird genau verglichen (gross/klein und Leerzeichen zählen)");

        const RestResult r40 = RestInShelter(40.0f);
        test::Check(c, test::Near(r40.warmth, 90.0f), "Rast bei Wärme 40 ergibt 90 (Übergabe)", ToString(r40.warmth));
        const RestResult r70 = RestInShelter(70.0f);
        test::Check(c, test::Near(r70.warmth, 100.0f), "Rast bei Wärme 70 ergibt 100 (Übergabe)", ToString(r70.warmth));

        bool fullStamina = true;
        for (const float warmth : {40.0f, 70.0f, 0.0f, -5.0f, 150.0f, kNaN, kInf, -kInf})
        {
            fullStamina = fullStamina && RestInShelter(warmth).stamina == 100.0f;
        }
        test::Check(c, fullStamina, "Ausdauer nach der Rast immer 100, auch bei NaN und unendlicher Wärme");
        test::Check(c, RestInShelter(50.0f).warmth == 100.0f && test::Near(RestInShelter(49.5f).warmth, 99.5f) &&
                           RestInShelter(50.5f).warmth == 100.0f,
                    "Grenze: 50 -> genau 100, 49.5 -> 99.5, 50.5 -> 100");
        test::Check(c, RestInShelter(0.0f).warmth == 50.0f && RestInShelter(-20.0f).warmth == 50.0f,
                    "Wärme 0 und negativ: 50");
        test::Check(c, RestInShelter(kNaN).warmth == 50.0f && RestInShelter(-kInf).warmth == 50.0f &&
                           RestInShelter(kInf).warmth == 100.0f,
                    "Wärme NaN und -unendlich: 50, +unendlich: 100");
        test::Check(c, RestInShelter(150.0f).warmth == 100.0f && RestInShelter(100.0f).warmth == 100.0f,
                    "Wärme 100 und über 100: bleibt 100");
        test::Check(c, kShelterRestDurationS == 30.0f && kShelterRestStamina == 100.0f && kShelterRestWarmth == 50.0f &&
                           kMaxWarmth == 100.0f,
                    "Startwerte: Rast 30 s, Ausdauer 100, Wärme +50, höchstens 100");
    }

    void TestTables(test::Counter& c, const Tables& t)
    {
        test::Check(c, t.crates.size() == static_cast<std::size_t>(kCampCount) && t.badCrates == 0,
                    "DT_Lagerkiste.csv: 5 lesbare Zeilen, keine fehlerhafte",
                    std::to_string(t.crates.size()) + " Zeilen, " + std::to_string(t.badCrates) + " fehlerhaft");
        const std::vector<std::string> expectedHeader = {csv_columns::kCamp, kPiton, kBar, kBandage, kChalk, kRoll};
        test::Check(c, t.crateHeader == expectedHeader, "DT_Lagerkiste.csv: Spalten Lager,Haken,Energieriegel,Verband,Kreide,FixseilRolle");

        bool allItems = !t.items.empty() && t.badItems == 0 && t.crateHeader.size() == expectedHeader.size();
        std::string missing;
        for (std::size_t i = 1; i < t.crateHeader.size(); ++i)
        {
            if (!IsItem(t.items, t.crateHeader[i]))
            {
                allItems = false;
                missing += t.crateHeader[i] + " ";
            }
        }
        test::Check(c, allItems, "Spaltennamen (ausser Lager) sind Items in DT_Items.csv", missing);

        bool eachOnce = true;
        for (int camp = 0; camp < kCampCount; ++camp)
        {
            int found = 0;
            for (const CrateRow& row : t.crates)
            {
                found += row.camp == camp ? 1 : 0;
            }
            eachOnce = eachOnce && found == 1;
        }
        test::Check(c, eachOnce && CrateRowForCamp(t.crates, kCampCount) == nullptr &&
                           CrateRowForCamp(t.crates, -1) == nullptr && CrateRowForCamp({}, 0) == nullptr,
                    "Lager 0 bis 4 je genau einmal, Lager 5, -1 und leere Liste: nullptr");

        bool sameAsHandover = true;
        std::string differences;
        for (int i = 0; i < kCampCount; ++i)
        {
            const CrateRow expected = HandoverRow(i);
            const CrateRow* row = CrateRowForCamp(t.crates, expected.camp);
            const bool same = row != nullptr && row->pitons == expected.pitons && row->energyBars == expected.energyBars &&
                              row->bandages == expected.bandages && row->chalk == expected.chalk &&
                              row->fixedRopeRolls == expected.fixedRopeRolls;
            if (!same)
            {
                sameAsHandover = false;
                differences += "Lager " + std::to_string(expected.camp) + " ";
            }
        }
        test::Check(c, sameAsHandover, "DT_Lagerkiste.csv hat genau die Werte der Übergabe-Tabelle", differences);

        test::Check(c, t.badDifficulties == 0 && test::FindDifficulty(t.difficulties, "Einsteiger") != nullptr &&
                           test::FindDifficulty(t.difficulties, "Normal") != nullptr &&
                           test::FindDifficulty(t.difficulties, "Expedition") != nullptr,
                    "DT_Schwierigkeit.csv: Einsteiger, Normal und Expedition lesbar");
    }

    void TestParser(test::Counter& c)
    {
        const std::vector<std::string> header = SplitCsvLine("Lager,Haken,Energieriegel,Verband,Kreide,FixseilRolle");
        const std::vector<std::string> reordered = SplitCsvLine("FixseilRolle,Kreide,Verband,Energieriegel,Haken,Lager");
        const std::optional<CrateRow> row = ParseCrateRow(reordered, "1,2,3,4,12,1");
        test::Check(c, row && row->camp == 1 && row->pitons == 12 && row->energyBars == 4 && row->bandages == 3 &&
                           row->chalk == 2 && row->fixedRopeRolls == 1,
                    "ParseCrateRow: andere Spaltenreihenfolge wird über die Namen gelesen");
        const std::vector<std::string> noChalk = SplitCsvLine("Lager,Haken,Energieriegel,Verband,FixseilRolle");
        test::Check(c, !ParseCrateRow(noChalk, "1,12,3,3,2"), "ParseCrateRow: fehlende Spalte Kreide -> abgelehnt");
        test::Check(c, !ParseCrateRow(header, "1,12.5,3,3,2,2") && !ParseCrateRow(header, "1.0,12,3,3,2,2"),
                    "ParseCrateRow: Kommazahl als Ganzzahl -> abgelehnt");
        test::Check(c, !ParseCrateRow(header, "1,12,3,3,2") && !ParseCrateRow(header, "1,12,3,3,2,2,7") &&
                           !ParseCrateRow(header, "1,12,,3,2,2") && !ParseCrateRow(header, "1,zwölf,3,3,2,2"),
                    "ParseCrateRow: zu wenige oder zu viele Felder, leeres Feld, Text -> abgelehnt");
        const std::vector<std::string> extra = SplitCsvLine("Lager,Notiz,Haken,Energieriegel,Verband,Kreide,FixseilRolle");
        const std::optional<CrateRow> withExtra = ParseCrateRow(extra, "4,\"oben, Gipfelgrat\", 8 ,2,2,1,1\r");
        test::Check(c, withExtra && withExtra->camp == 4 && withExtra->pitons == 8 && withExtra->fixedRopeRolls == 1,
                    "ParseCrateRow: zusätzliche Spalte, Leerzeichen und Windows-Zeilenende stören nicht");
    }

    void TestContents(test::Counter& c, const Tables& t)
    {
        const DifficultyRow easy = Difficulty(t.difficulties, "Einsteiger");
        const DifficultyRow normal = Difficulty(t.difficulties, "Normal");
        const DifficultyRow hard = Difficulty(t.difficulties, "Expedition");

        const ItemCounts camp1Hard = CrateContents(Crate(t.crates, 1), hard);
        test::Check(c, CountOf(camp1Hard, kPiton) == 9 && CountOf(camp1Hard, kBar) == 2,
                    "Lager 1 auf Expedition: 9 Haken, 2 Energieriegel (Übergabe)", Describe(camp1Hard));
        const ItemCounts camp1Easy = CrateContents(Crate(t.crates, 1), easy);
        test::Check(c, CountOf(camp1Easy, kPiton) == 15, "Lager 1 auf Einsteiger: 15 Haken (Übergabe)", Describe(camp1Easy));

        bool normalIsTable = true;
        std::string normalDetail;
        for (int i = 0; i < kCampCount; ++i)
        {
            const CrateRow expected = HandoverRow(i);
            const ItemCounts got = CrateContents(Crate(t.crates, expected.camp), normal);
            if (got != Counts(expected.pitons, expected.energyBars, expected.bandages, expected.chalk, expected.fixedRopeRolls))
            {
                normalIsTable = false;
                normalDetail += "Lager " + std::to_string(expected.camp) + ": " + Describe(got) + "; ";
            }
        }
        test::Check(c, normalIsTable, "Normal: Kiste = Tabellenwerte (alle 5 Lager)", normalDetail);
        test::Check(c, camp1Hard == Counts(9, 2, 2, 1, 1),
                    "Lager 1 auf Expedition ganz: 9 Haken, 2 Energieriegel, 2 Verband, 1 Kreide, 1 FixseilRolle (abgerundet)",
                    Describe(camp1Hard));
        bool chalkStays = true;
        for (int camp = 2; camp <= 4; ++camp)
        {
            chalkStays = chalkStays && CountOf(CrateContents(Crate(t.crates, camp), hard), kChalk) == 1;
        }
        test::Check(c, chalkStays, "Kreide 1 bleibt auf Expedition 1 (Lager 2 bis 4, Mindestens-1-Regel)");
        test::Check(c, CrateContents(Crate(t.crates, 0), easy) == Counts(20, 5, 5, 2, 2),
                    "Lager 0 auf Einsteiger: 20 Haken, 5 Energieriegel, 5 Verband, 2 Kreide, 2 FixseilRolle",
                    Describe(CrateContents(Crate(t.crates, 0), easy)));
        test::Check(c, CrateContents(Crate(t.crates, 4), hard) == Counts(6, 1, 1, 1, 1),
                    "Lager 4 auf Expedition: 6 Haken und von allem anderen 1",
                    Describe(CrateContents(Crate(t.crates, 4), hard)));

        bool keysAreItems = !t.items.empty();
        std::string unknown;
        for (const DifficultyRow& d : {easy, normal, hard})
        {
            for (const CrateRow& row : t.crates)
            {
                for (const auto& entry : CrateContents(row, d))
                {
                    if (!IsItem(t.items, entry.first))
                    {
                        keysAreItems = false;
                        unknown += entry.first + " ";
                    }
                }
            }
        }
        test::Check(c, keysAreItems, "Alle Schlüssel aller Kisten sind Item-Namen aus DT_Items.csv", unknown);

        test::Check(c, CrateContents(CrateRow{7, 5, 0, -3, 0, 0}, normal) == ItemCounts{{kPiton, 5}},
                    "Einträge mit 0 und negative Grundzahlen fehlen in der Kiste");
        test::Check(c, CrateContents(CrateRow{7, 0, 0, 0, 0, 0}, hard).empty(), "Zeile mit lauter 0: leere Kiste");

        DifficultyRow broken = normal;
        bool minOne = true;
        for (const float factor : {kNaN, 0.0f, -1.0f, -kInf})
        {
            broken.cratePitons = factor;
            broken.crateSupplies = factor;
            minOne = minOne && CrateContents(Crate(t.crates, 0), broken) == Counts(1, 1, 1, 1, 1);
        }
        test::Check(c, minOne, "Faktor NaN, 0, negativ, -unendlich: 1 pro Item (Mindestens-1-Regel)");
        broken.cratePitons = kInf;
        broken.crateSupplies = 1.0e30f;
        const ItemCounts huge = CrateContents(Crate(t.crates, 0), broken);
        test::Check(c, CountOf(huge, kPiton) == 1600 && CountOf(huge, kBar) == 400,
                    "Faktor +unendlich und 1e30: begrenzt auf 100 (16 Haken -> 1600, 4 Energieriegel -> 400)", Describe(huge));
        const ItemCounts giant = CrateContents(CrateRow{0, kIntMax, kIntMax, 0, 0, 0}, easy);
        test::Check(c, CountOf(giant, kPiton) == 12498 && CountOf(giant, kBar) == 12498,
                    "Grundzahl int-Maximum auf Einsteiger: begrenzt auf 9999 x 1.25 = 12498 (kein Überlauf)",
                    Describe(giant));

        const std::map<int, ItemCounts> crates = InitialCampCrates(t.crates, normal);
        bool allCamps = crates.size() == static_cast<std::size_t>(kCampCount);
        for (int camp = 0; camp < kCampCount; ++camp)
        {
            const auto it = crates.find(camp);
            allCamps = allCamps && it != crates.end() && it->second == CrateContents(Crate(t.crates, camp), normal);
        }
        test::Check(c, allCamps, "InitialCampCrates: 5 Kisten (Lager 0 bis 4), je wie CrateContents");
        const std::map<int, ItemCounts> special =
            InitialCampCrates({CrateRow{2, 3, 0, 0, 0, 0}, CrateRow{2, 9, 9, 9, 9, 9}, CrateRow{5, 0, 0, 0, 0, 0}}, normal);
        test::Check(c, special.size() == 2 && special.at(2) == ItemCounts{{kPiton, 3}} && special.at(5).empty() &&
                           InitialCampCrates({}, normal).empty(),
                    "InitialCampCrates: doppeltes Lager -> erste Zeile, leere Kiste bekommt einen Eintrag, keine Zeilen -> leer");
    }

    void TestTakeAndPut(test::Counter& c)
    {
        const ItemCounts startCrate = Counts(12, 3, 3, 2, 2);
        const ItemCounts startInventory = {{kBar, 1}, {"Steigklemme", 1}};

        ItemCounts crate = startCrate;
        ItemCounts inventory = startInventory;
        test::Check(c, !TakeFromCrate(crate, inventory, kBar, 4) && crate == startCrate && inventory == startInventory,
                    "Mehr nehmen als da ist: false, Kiste und Inventar unverändert (Übergabe)");

        crate = startCrate;
        inventory = startInventory;
        const bool put = PutIntoCrate(crate, inventory, kBar, 1) && PutIntoCrate(crate, inventory, "Steigklemme", 1);
        const bool back = TakeFromCrate(crate, inventory, kBar, 1) && TakeFromCrate(crate, inventory, "Steigklemme", 1);
        test::Check(c, put && back && crate == startCrate && inventory == startInventory,
                    "Hineinlegen und wieder nehmen ergibt denselben Stand von Kiste und Inventar (Übergabe)",
                    "Kiste: " + Describe(crate) + "/ Inventar: " + Describe(inventory));

        crate = startCrate;
        inventory = startInventory;
        test::Check(c, TakeFromCrate(crate, inventory, kBar, 2) && CountOf(crate, kBar) == 1 && CountOf(inventory, kBar) == 3,
                    "Nehmen: Kiste 3 -> 1, Inventar 1 -> 3 Energieriegel");
        test::Check(c, TakeFromCrate(crate, inventory, kBar, 1) && crate.count(kBar) == 0 && CountOf(inventory, kBar) == 4,
                    "Letztes Stück nehmen: der Eintrag verschwindet aus der Kiste (nicht 0)", Describe(crate));
        test::Check(c, PutIntoCrate(crate, inventory, kBar, 4) && inventory.count(kBar) == 0 && CountOf(crate, kBar) == 4,
                    "Alles hineinlegen: der Eintrag verschwindet aus dem Inventar", Describe(inventory));

        crate = startCrate;
        inventory = startInventory;
        const bool zeroOrNegative = TakeFromCrate(crate, inventory, kBar, 0) || TakeFromCrate(crate, inventory, kBar, -2) ||
                                    PutIntoCrate(crate, inventory, kBar, 0) || PutIntoCrate(crate, inventory, kBar, -1);
        test::Check(c, !zeroOrNegative && crate == startCrate && inventory == startInventory,
                    "Menge 0 oder negativ: false beim Nehmen und Hineinlegen, nichts verändert");
        const bool emptyItem = TakeFromCrate(crate, inventory, "", 1) || PutIntoCrate(crate, inventory, "", 1) ||
                               MaxTakeFromCrate(crate, inventory, "") != 0;
        test::Check(c, !emptyItem && crate == startCrate && inventory == startInventory, "Leeres Item: false, nichts verändert");
        test::Check(c, !TakeFromCrate(crate, inventory, "Gleitschirm", 1) && !PutIntoCrate(crate, inventory, kBandage, 1) &&
                           crate == startCrate && inventory == startInventory,
                    "Item nicht in der Kiste bzw. nicht im Inventar: false, nichts verändert");

        // Haken-Grenze: höchstens kMaxPitonsPerPerson (8) pro Person
        crate = startCrate;
        inventory = {{kPiton, 6}};
        test::Check(c, kMaxPitonsPerPerson == 8 && TakeFromCrate(crate, inventory, kPiton, 2) && CountOf(inventory, kPiton) == 8,
                    "Haken: 6 im Inventar + 2 = genau 8 -> erlaubt");
        crate = startCrate;
        inventory = {{kPiton, 6}};
        test::Check(c, !TakeFromCrate(crate, inventory, kPiton, 3) && crate == startCrate && CountOf(inventory, kPiton) == 6,
                    "Haken: 6 + 3 = 9 -> false, nichts verändert");
        inventory = {{kPiton, 8}};
        const ItemCounts tenPitons = {{kPiton, 10}};
        test::Check(c, !TakeFromCrate(crate, inventory, kPiton, 1) && MaxTakeFromCrate(crate, inventory, kPiton) == 0 &&
                           MaxTakeFromCrate(crate, tenPitons, kPiton) == 0,
                    "Haken: schon 8 (oder 10) im Inventar -> kein weiterer");
        inventory = {{kBar, 8}};
        crate = {{kBar, 10}};
        test::Check(c, TakeFromCrate(crate, inventory, kBar, 10) && CountOf(inventory, kBar) == 18,
                    "Die Grenze 8 gilt nur für Haken (18 Energieriegel gehen, Plätze prüft InventoryLogic)");

        crate = startCrate;
        inventory = {{kPiton, 5}};
        const int maxPitons = MaxTakeFromCrate(crate, inventory, kPiton);
        const bool overMax = TakeFromCrate(crate, inventory, kPiton, maxPitons + 1);
        test::Check(c, maxPitons == 3 && MaxTakeFromCrate(crate, inventory, kBar) == 3 &&
                           MaxTakeFromCrate(crate, inventory, "Gleitschirm") == 0 && !overMax &&
                           TakeFromCrate(crate, inventory, kPiton, maxPitons),
                    "MaxTakeFromCrate: Haken 3 (5 getragen), Energieriegel 3 (Kiste), fehlendes Item 0; Max geht, Max + 1 nicht");

        crate = startCrate;
        inventory = {{kPiton, 8}};
        test::Check(c, PutIntoCrate(crate, inventory, kPiton, 8) && CountOf(crate, kPiton) == 20 && inventory.empty(),
                    "Haken hineinlegen: die Kiste hat keine Obergrenze (12 + 8 = 20)");
        crate = startCrate;
        inventory = {{kPiton, 10}};
        const bool putTwo = PutIntoCrate(crate, inventory, kPiton, 2);
        test::Check(c, putTwo && !TakeFromCrate(crate, inventory, kPiton, 2) && CountOf(inventory, kPiton) == 8,
                    "Ausnahme: wer schon 10 Haken trug, legt 2 hinein und bekommt sie nicht zurück (Grenze 8)");
    }

    void TestTakeAndPutEdges(test::Counter& c)
    {
        ItemCounts crate = {{kPiton, -3}, {kBar, 2}};
        ItemCounts inventory = {{kBandage, -2}};
        const ItemCounts crateBefore = crate;
        test::Check(c, !TakeFromCrate(crate, inventory, kPiton, 1) && MaxTakeFromCrate(crate, inventory, kPiton) == 0 &&
                           !PutIntoCrate(crate, inventory, kBandage, 1) && crate == crateBefore,
                    "Negative Anzahlen zählen als 0: nichts zu nehmen bzw. hineinzulegen");
        crate = {{kBandage, 3}};
        test::Check(c, TakeFromCrate(crate, inventory, kBandage, 1) && CountOf(inventory, kBandage) == 1,
                    "Negativer Eintrag im Inventar wird beim Nehmen überschrieben (-2 zählt als 0, danach 1)");

        crate = {{kBar, 2}};
        inventory = {{kBar, kIntMax}};
        test::Check(c, !TakeFromCrate(crate, inventory, kBar, 1) && CountOf(crate, kBar) == 2 &&
                           CountOf(inventory, kBar) == kIntMax && MaxTakeFromCrate(crate, inventory, kBar) == 0,
                    "Überlauf: Inventar schon beim int-Maximum -> false, nichts verändert");
        crate = {{kBar, kIntMax}};
        inventory = {{kBar, 1}};
        test::Check(c, !PutIntoCrate(crate, inventory, kBar, 1) && CountOf(crate, kBar) == kIntMax && CountOf(inventory, kBar) == 1,
                    "Überlauf: Kiste schon beim int-Maximum -> Hineinlegen false, nichts verändert");

        ItemCounts same = {{kBar, 3}};
        test::Check(c, !TakeFromCrate(same, same, kBar, 1) && !PutIntoCrate(same, same, kBar, 1) && CountOf(same, kBar) == 3,
                    "Kiste und Inventar dasselbe Objekt: false, keine Items aus dem Nichts");

        crate = {{kChalk, 2}};
        inventory.clear();
        const bool tookByKey = TakeFromCrate(crate, inventory, crate.begin()->first, crate.begin()->second);
        test::Check(c, tookByKey && crate.empty() && CountOf(inventory, kChalk) == 2,
                    "Item-Name direkt aus der Kiste übergeben (Schlüssel wird beim Entfernen gelöscht): klappt sicher");
    }

    void TestFlows(test::Counter& c, const Tables& t)
    {
        const DifficultyRow easy = Difficulty(t.difficulties, "Einsteiger");
        const DifficultyRow normal = Difficulty(t.difficulties, "Normal");
        const DifficultyRow hard = Difficulty(t.difficulties, "Expedition");

        // Zwei Spieler teilen die Haken im Start-Lager auf (Normal: 16)
        {
            ItemCounts crate = CrateContents(Crate(t.crates, 0), normal);
            ItemCounts anna;
            ItemCounts beat;
            ItemCounts third;
            const bool a = TakeFromCrate(crate, anna, kPiton, MaxTakeFromCrate(crate, anna, kPiton));
            const bool b = TakeFromCrate(crate, beat, kPiton, MaxTakeFromCrate(crate, beat, kPiton));
            test::Check(c, a && b && CountOf(anna, kPiton) == 8 && CountOf(beat, kPiton) == 8 && crate.count(kPiton) == 0 &&
                               MaxTakeFromCrate(crate, third, kPiton) == 0,
                        "Lager 0 Normal, zwei Spieler: je 8 Haken, die Kiste ist leer, ein Dritter bekommt keine");
        }
        // Allein auf Einsteiger: 20 Haken, man darf nur 8 tragen
        {
            ItemCounts crate = CrateContents(Crate(t.crates, 0), easy);
            ItemCounts solo;
            const int max = MaxTakeFromCrate(crate, solo, kPiton);
            test::Check(c, max == 8 && TakeFromCrate(crate, solo, kPiton, max) && CountOf(crate, kPiton) == 12,
                        "Lager 0 Einsteiger allein: nur 8 von 20 Haken mitnehmbar, 12 bleiben in der Kiste",
                        Describe(crate));
        }
        // Was ein Spieler hineinlegt, bleibt in diesem Lager
        {
            std::map<int, ItemCounts> crates = InitialCampCrates(t.crates, normal);
            const ItemCounts camp2Before = crates[2];
            ItemCounts player = {{kBandage, 2}};
            const bool put = PutIntoCrate(crates[1], player, kBandage, 2);
            ItemCounts later;
            const bool tooMany = TakeFromCrate(crates[2], later, kBandage, 5);
            test::Check(c, put && CountOf(crates[1], kBandage) == 5 && crates[2] == camp2Before && !tooMany,
                        "Hineinlegen in Lager 1: dort 3 + 2 = 5 Verband, Lager 2 unverändert (dort keine 5)");
        }
        // Vier Spieler wollen je einen Energieriegel aus Lager 1 auf Expedition (2 da)
        {
            ItemCounts crate = CrateContents(Crate(t.crates, 1), hard);
            int got = 0;
            for (int player = 0; player < 4; ++player)
            {
                ItemCounts inventory;
                got += TakeFromCrate(crate, inventory, kBar, 1) ? 1 : 0;
            }
            test::Check(c, got == 2 && crate.count(kBar) == 0, "Lager 1 Expedition, 4 Spieler: nur 2 bekommen einen Energieriegel");
        }
        // Biwakschachteln auf dem Weg nach oben, Ablauf wie in CampLogic.h empfohlen: beim Start prüfen, erst nach
        // der fertigen Rast eintragen und die Wirkung anwenden (passives Wärmen durch ColdLogic hier weggelassen)
        {
            std::set<std::string> used;
            float warmth = 30.0f;
            const bool firstStart = CanRestInShelter("Schachtel_Rippe", used);
            const bool firstRest = MarkShelterUsed(used, "Schachtel_Rippe");   // nach 30 s ohne Abbruch
            warmth = RestInShelter(warmth).warmth;
            const float afterFirst = warmth;
            const bool again = CanRestInShelter("Schachtel_Rippe", used);
            const bool secondStart = CanRestInShelter("Schachtel_Grat", used);
            const bool secondRest = MarkShelterUsed(used, "Schachtel_Grat");   // nach 30 s ohne Abbruch
            warmth = RestInShelter(warmth).warmth;
            test::Check(c, firstStart && firstRest && test::Near(afterFirst, 80.0f) && !again && secondStart &&
                               secondRest && warmth == 100.0f && used.size() == 2,
                        "Ablauf: Wärme 30 -> Rast -> 80, dieselbe Schachtel nicht mehr, nächste Schachtel -> 100");
        }
    }
}

int main(int argc, char* argv[])
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    const Tables tables = LoadAll(dir);
    test::Counter counter;

    std::cout << "== Biwakschachtel: Rasten ==\n";
    TestShelter(counter);
    std::cout << "\n== Lager-Kiste: echte Tabellen (" << dir << ") ==\n";
    TestTables(counter, tables);
    std::cout << "\n== Lager-Kiste: ParseCrateRow ==\n";
    TestParser(counter);
    std::cout << "\n== Lager-Kiste: Inhalt nach Schwierigkeit ==\n";
    TestContents(counter, tables);
    std::cout << "\n== Lager-Kiste: Nehmen und Hineinlegen ==\n";
    TestTakeAndPut(counter);
    std::cout << "\n== Lager-Kiste: Randfälle ==\n";
    TestTakeAndPutEdges(counter);
    std::cout << "\n== Ganze Abläufe ==\n";
    TestFlows(counter, tables);
    return test::Finish(counter, "CampLogic");
}
