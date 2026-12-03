// CraftingLogicTest.cpp
// Tests für CraftingLogic (Übergabe 4, Abschnitt 4, plus einige Randfälle).
// Die Rezepte kommen aus DT_Rezepte.csv.
// Aufruf: crafting_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../CraftingLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/Tables.h"

#include <set>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    // Reihenfolge und Namen aus Übergabe 4, Abschnitt 4
    const std::vector<std::string> kExpectedOrder{"Steinschlagschutz", "Federjacke", "BessereSteigeisen", "Seilschutz",
                                                  "Haken"};

    // Item-Namen aus der Übergabe
    constexpr const char* kFeathers = "Flieger-Federn";
    constexpr const char* kDownJacketItem = "Daunenjacke";
    constexpr const char* kFeatherJacketItem = "Federjacke";
    constexpr const char* kScrap = "Altmetall";
    constexpr const char* kPiton = "Haken";

    std::string Describe(const ItemCounts& inventory)
    {
        std::string out;
        for (const auto& [item, count] : inventory)
        {
            out += item + "=" + std::to_string(count) + " ";
        }
        return out;
    }

    void TestCsv(test::Counter& c, const std::vector<RecipeRow>& recipes)
    {
        std::vector<std::string> names;
        std::set<std::string> unique;
        bool valid = true;
        for (const RecipeRow& r : recipes)
        {
            names.push_back(r.name);
            unique.insert(r.name);
            valid = valid && !r.ingredient1.empty() && r.amount1 > 0 && r.ingredient2.empty() == (r.amount2 == 0) &&
                    r.amount2 >= 0 && r.ingredient1 != r.ingredient2 && !r.result.empty();
        }
        test::Check(c, names == kExpectedOrder, "CSV: genau die 5 Rezepte aus der Übergabe, in dieser Reihenfolge");
        test::Check(c, unique.size() == recipes.size(), "CSV: Namen eindeutig (Row Name in Unreal)");
        test::Check(c, valid,
                    "CSV: Zutat1 immer da, Zutat2 leer genau wenn Menge2 = 0, zwei verschiedene Zutaten, Ergebnis gesetzt");
        test::Check(c, recipes.front().description == "Helm oder Schulterplatte, weniger Schaden durch Steinschlag",
                    "CSV: Beschreibung mit Komma korrekt gelesen", recipes.front().description);

        const std::vector<std::string> header = SplitCsvLine("Name,Zutat1,Menge1,Zutat2,Menge2,Ergebnis,Beschreibung");
        test::Check(c, !ParseRecipeRow(header, "X,Altmetall,2,,,Haken,Text").has_value(),
                    "Parser: leere Menge2 wird abgelehnt (muss 0 sein)");
        test::Check(c, !ParseRecipeRow(header, "X,Altmetall,2,,0,Haken").has_value(),
                    "Parser: fehlende Spalte wird abgelehnt");
    }

    void TestStatus(test::Counter& c, const RecipeRow& jacket, const RecipeRow& piton)
    {
        // Aus der Übergabe-Tabelle
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {{kFeathers, 4}, {kDownJacketItem, 1}}, true);
            test::Check(c, s.canCraft && s.reason.empty(), "4 Federn + 1 Daunenjacke, im Lager: Federjacke canCraft = true",
                        s.reason);
        }
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {{kFeathers, 3}, {kDownJacketItem, 1}}, true);
            const bool details = s.ingredients.size() == 2 && s.ingredients[0].item == kFeathers &&
                                 s.ingredients[0].have == 3 && s.ingredients[0].need == 4 && !s.ingredients[0].enough &&
                                 s.ingredients[1].enough;
            test::Check(c, !s.canCraft && s.reason == "Es fehlen 1 Flieger-Federn" && details,
                        "3 Federn + 1 Daunenjacke, im Lager: false, „Es fehlen 1 Flieger-Federn“, Federn 3 / 4", s.reason);
        }
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {{kFeathers, 4}, {kDownJacketItem, 1}}, false);
            test::Check(c, !s.canCraft && s.reason == "Nur im Lager", "4 Federn + 1 Daunenjacke, nicht im Lager: „Nur im Lager“",
                        s.reason);
        }
        {
            const RecipeStatus s = GetRecipeStatus(piton, {}, true);
            test::Check(c, s.ingredients.size() == 1 && s.ingredients[0].item == kScrap,
                        "Rezept mit einer Zutat: ingredients hat genau 1 Eintrag");
        }

        // Zusätzlich
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {}, true);
            test::Check(c, s.reason == "Es fehlen 4 Flieger-Federn und 1 Daunenjacke",
                        "Leeres Inventar: beide fehlenden Zutaten im Text", s.reason);
        }
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {}, false);
            test::Check(c, s.reason == "Nur im Lager" && !s.ingredients[0].enough,
                        "Nicht im Lager und Zutaten fehlen: „Nur im Lager“, Zutaten trotzdem rot markiert", s.reason);
        }
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {{kFeathers, 6}, {kDownJacketItem, 2}}, true);
            test::Check(c, s.canCraft && s.ingredients[0].have == 6 && FormatIngredient(s.ingredients[0]) == "Flieger-Federn 6/4",
                        "Mehr als genug: canCraft, habe 6 / brauche 4", FormatIngredient(s.ingredients[0]));
        }
        {
            const RecipeStatus s = GetRecipeStatus(jacket, {{kFeathers, 3}, {kDownJacketItem, 1}}, true);
            test::Check(c, FormatIngredient(s.ingredients[0]) == "Flieger-Federn 3/4",
                        "Text für das Menü: „Flieger-Federn 3/4“", FormatIngredient(s.ingredients[0]));
            test::Check(c, s.name == "Federjacke" && s.result == kFeatherJacketItem, "Status enthält Name und Ergebnis");
        }
        test::Check(c, CountOf({{kScrap, -3}}, kScrap) == 0 && CountOf({}, kScrap) == 0,
                    "CountOf: fehlendes Item und negative Anzahl zählen als 0");
    }

    void TestAllStatus(test::Counter& c, const std::vector<RecipeRow>& recipes)
    {
        // Aus der Übergabe-Tabelle
        const std::vector<RecipeStatus> all = AllRecipeStatus(recipes, {{kScrap, 2}}, true);
        std::vector<std::string> names;
        for (const RecipeStatus& s : all)
        {
            names.push_back(s.name);
        }
        test::Check(c, all.size() == 5 && names == kExpectedOrder, "AllRecipeStatus: genau 5 Einträge, Reihenfolge wie in der CSV");

        // Zusätzlich
        int craftable = 0;
        for (const RecipeStatus& s : all)
        {
            craftable += s.canCraft ? 1 : 0;
        }
        test::Check(c, craftable == 1 && all.back().canCraft, "Mit 2 Altmetall im Lager: nur Haken herstellbar");
        const std::vector<RecipeStatus> outside = AllRecipeStatus(recipes, {{kScrap, 2}}, false);
        bool allLocked = outside.size() == 5;
        for (const RecipeStatus& s : outside)
        {
            allLocked = allLocked && !s.canCraft && s.reason == kReasonOnlyInCamp;
        }
        test::Check(c, allLocked, "Ausserhalb des Lagers: alle Zeilen „Nur im Lager“");
    }

    void TestCraft(test::Counter& c, const RecipeRow& jacket, const RecipeRow& piton)
    {
        // Aus der Übergabe-Tabelle
        {
            ItemCounts inv{{kFeathers, 4}, {kDownJacketItem, 1}};
            const bool ok = Craft(jacket, inv, true);
            test::Check(c, ok && CountOf(inv, kFeathers) == 0 && CountOf(inv, kDownJacketItem) == 0 &&
                               CountOf(inv, kFeatherJacketItem) == 1,
                        "Craft Federjacke: danach 0 Federn, 0 Daunenjacken, 1 Federjacke", Describe(inv));
        }
        {
            const ItemCounts before{{kFeathers, 3}, {kDownJacketItem, 1}, {kScrap, 7}};
            ItemCounts inv = before;
            test::Check(c, !Craft(jacket, inv, true) && inv == before, "Craft ohne genug Teile: false, Inventar unverändert",
                        Describe(inv));
        }
        {
            ItemCounts inv{{kScrap, 5}};
            const bool first = Craft(piton, inv, true);
            const bool second = Craft(piton, inv, true);
            test::Check(c, first && second && CountOf(inv, kPiton) == 2 && CountOf(inv, kScrap) == 1,
                        "5 Altmetall, 2-mal Craft Haken: 2 Haken, 1 Altmetall übrig", Describe(inv));
            const ItemCounts before = inv;
            test::Check(c, !Craft(piton, inv, true) && inv == before, "Ein drittes Mal: geht nicht mehr (1 Altmetall)");
        }

        // Zusätzlich
        {
            const ItemCounts before{{kFeathers, 4}, {kDownJacketItem, 1}};
            ItemCounts inv = before;
            test::Check(c, !Craft(jacket, inv, false) && inv == before, "Craft ausserhalb des Lagers: false, unverändert");
        }
        {
            ItemCounts inv{{kFeathers, 5}, {kDownJacketItem, 1}, {kPiton, 3}, {"Seil", 1}};
            Craft(jacket, inv, true);
            test::Check(c, CountOf(inv, kFeathers) == 1 && CountOf(inv, kPiton) == 3 && CountOf(inv, "Seil") == 1 &&
                               inv.count(kDownJacketItem) == 0,
                        "Andere Items bleiben, Rest bleibt, leere Einträge werden entfernt", Describe(inv));
        }
        {
            ItemCounts inv{{kScrap, 2}, {kPiton, 4}};
            Craft(piton, inv, true);
            test::Check(c, CountOf(inv, kPiton) == 5, "Vorhandene Haken: Ergebnis zählt dazu (4 + 1)", Describe(inv));
        }
        {
            RecipeRow twice = piton;
            twice.ingredient2 = kScrap;
            twice.amount2 = 1;
            const ItemCounts before{{kScrap, 2}};
            ItemCounts inv = before;
            test::Check(c, !Craft(twice, inv, true) && inv == before,
                        "Dieselbe Zutat zweimal (2 + 1 Altmetall), nur 2 da: false, nichts abgezogen");
        }
    }
}

namespace
{
    void TestItems(test::Counter& c, const std::string& dir, const std::vector<RecipeRow>& recipes)
    {
        int bad = 0;
        const std::vector<ItemRow> items = test::LoadItems(dir, bad);
        test::Check(c, !items.empty() && bad == 0, "DT_Items.csv gelesen", std::to_string(items.size()) + " Items");

        bool allKnown = true;
        std::string missing;
        for (const RecipeRow& r : recipes)
        {
            for (const std::string& name : {r.ingredient1, r.ingredient2, r.result})
            {
                if (!name.empty() && !test::FindByName(items, name))
                {
                    allKnown = false;
                    missing += name + " ";
                }
            }
        }
        test::Check(c, allKnown, "Jede Zutat und jedes Ergebnis der Rezepte steht in DT_Items.csv", missing);

        bool noSpaces = true;
        for (const ItemRow& item : items)
        {
            noSpaces = noSpaces && item.name.find(' ') == std::string::npos;
        }
        for (const RecipeRow& r : recipes)
        {
            noSpaces = noSpaces && r.name.find(' ') == std::string::npos;
        }
        test::Check(c, noSpaces, "Keine Leerzeichen in Row Names (Items und Rezepte)");

        const ItemRow* better = test::FindByName(items, "BessereSteigeisen");
        test::Check(c, better && better->displayName == "Bessere Steigeisen", "BessereSteigeisen: Anzeigename mit Leerzeichen");

        const ItemRow* feathers = test::FindByName(items, "Flieger-Federn");
        const ItemRow* jacket = test::FindByName(items, "Federjacke");
        if (feathers && jacket)
        {
            test::Check(c, SlotsForStack(*feathers, 8) == 1 && SlotsForStack(*feathers, 9) == 2,
                        "Flieger-Federn: 8 Stück 1 Platz, 9 Stück 2 Plätze");
            test::Check(c, SlotsForStack(*jacket, 1) == 0, "Federjacke wird getragen: 0 Plätze");
            test::Check(c, SlotsForStack(*feathers, 0) == 0, "0 Stück: 0 Plätze");
        }
        test::Check(c, ChooseCraftTarget(3, 4, 1) == CraftTarget::Backpack, "Rucksack 3/4, Ergebnis 1 Platz: Rucksack");
        test::Check(c, ChooseCraftTarget(4, 4, 1) == CraftTarget::CampCrate, "Rucksack voll: Lager-Kiste");
        test::Check(c, ChooseCraftTarget(4, 4, 0) == CraftTarget::Backpack, "Getragenes Ergebnis (0 Plätze): immer Rucksack");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    int bad = 0;
    const std::vector<RecipeRow> recipes = test::LoadRecipes(dir, bad);
    const RecipeRow* jacket = test::FindByName(recipes, "Federjacke");
    const RecipeRow* piton = test::FindByName(recipes, "Haken");

    std::cout << "== Herstellen: DT_Rezepte.csv ==\n";
    test::Check(counter, !recipes.empty() && bad == 0 && jacket && piton, "DT_Rezepte.csv gelesen",
                dir + ": " + std::to_string(recipes.size()) + " Zeilen, " + std::to_string(bad) + " fehlerhaft");
    if (!jacket || !piton)
    {
        return test::Finish(counter, "CraftingLogic");
    }
    TestCsv(counter, recipes);

    std::cout << "\n== Herstellen: Status ==\n";
    TestStatus(counter, *jacket, *piton);
    std::cout << "\n== Herstellen: Menü-Liste ==\n";
    TestAllStatus(counter, recipes);
    std::cout << "\n== Herstellen: Craft ==\n";
    TestCraft(counter, *jacket, *piton);
    std::cout << "\n== Herstellen: Items, Plätze und Ziel ==\n";
    TestItems(counter, dir, recipes);
    return test::Finish(counter, "CraftingLogic");
}
