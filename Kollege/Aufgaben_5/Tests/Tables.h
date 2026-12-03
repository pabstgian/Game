// Tables.h
// Test-Hilfe für Übergabe 5: liest weitere Werte-Tabellen mit den Parse-Funktionen aus CsvRows.h.
// Baut auf Kollege/Aufgaben_4/Tests/Tables.h auf (LoadItems, LoadWear, LoadRecipes, LoadTable, FindByName)
// und nutzt LoadWeapons aus Kollege/Aufgaben_2/Tests/WeaponTable.h.
#pragma once

#include "../../Aufgaben_2/Tests/WeaponTable.h"
#include "../../Aufgaben_4/Tests/Tables.h"

#include <string>
#include <vector>

namespace test
{
    constexpr const char* kEnemyFile = "DT_Gegner.csv";
    constexpr const char* kNestFile = "DT_Nester.csv";

    inline std::vector<EnemyRow> LoadEnemies(const std::string& dir, int& badRows)
    {
        return LoadTable<EnemyRow>(dir + "/" + kEnemyFile, ParseEnemyRow, badRows);
    }

    inline std::vector<NestRow> LoadNests(const std::string& dir, int& badRows)
    {
        return LoadTable<NestRow>(dir + "/" + kNestFile, ParseNestRow, badRows);
    }
}
