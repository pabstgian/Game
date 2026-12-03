// Tables.h
// Test-Hilfe für Übergabe 5: liest weitere Werte-Tabellen mit den Parse-Funktionen aus CsvRows.h.
// Baut auf Kollege/Aufgaben_4/Tests/Tables.h auf (LoadItems, LoadWear, LoadRecipes, LoadTable, FindByName).
#pragma once

#include "../../Aufgaben_4/Tests/Tables.h"

#include <string>
#include <vector>

namespace test
{
    constexpr const char* kWeaponFile = "DT_Waffen.csv";
    constexpr const char* kEnemyFile = "DT_Gegner.csv";

    inline std::vector<WeaponRow> LoadWeapons(const std::string& dir, int& badRows)
    {
        return LoadTable<WeaponRow>(dir + "/" + kWeaponFile, ParseWeaponRow, badRows);
    }

    inline std::vector<EnemyRow> LoadEnemies(const std::string& dir, int& badRows)
    {
        return LoadTable<EnemyRow>(dir + "/" + kEnemyFile, ParseEnemyRow, badRows);
    }
}
