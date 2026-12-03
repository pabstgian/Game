// Tables.h
// Test-Hilfe für Übergabe 4: liest die Werte-Tabellen mit den Parse-Funktionen aus CsvRows.h.
// Nutzt LoadTable und FindByName aus Kollege/Aufgaben_3/Tests/ValueTables.h.
#pragma once

#include "../../Aufgaben_3/Tests/ValueTables.h"

#include <string>
#include <vector>

namespace test
{
    constexpr const char* kWearFile = "DT_Abnutzung.csv";
    constexpr const char* kRecipeFile = "DT_Rezepte.csv";
    constexpr const char* kItemFile = "DT_Items.csv";

    inline std::vector<WearRow> LoadWear(const std::string& dir, int& badRows)
    {
        return LoadTable<WearRow>(dir + "/" + kWearFile, ParseWearRow, badRows);
    }

    inline std::vector<RecipeRow> LoadRecipes(const std::string& dir, int& badRows)
    {
        return LoadTable<RecipeRow>(dir + "/" + kRecipeFile, ParseRecipeRow, badRows);
    }

    inline std::vector<ItemRow> LoadItems(const std::string& dir, int& badRows)
    {
        return LoadTable<ItemRow>(dir + "/" + kItemFile, ParseItemRow, badRows);
    }
}
