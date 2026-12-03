// WeaponTable.h
// Test-Hilfe: liest DT_Waffen.csv mit ParseWeaponRow, damit die Tests die echten
// Waffenwerte verwenden und keine Zahlen doppelt erfinden.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

#include <fstream>
#include <string>
#include <vector>

namespace test
{
    constexpr const char* kWeaponFile = "DT_Waffen.csv";

    // Alle lesbaren Zeilen aus <dir>/DT_Waffen.csv. Leer, wenn die Datei fehlt.
    // badRows zählt die Zeilen, die ParseWeaponRow ablehnt.
    inline std::vector<WeaponRow> LoadWeapons(const std::string& dir, int& badRows)
    {
        std::vector<WeaponRow> rows;
        badRows = 0;
        std::ifstream file(dir + "/" + kWeaponFile);
        std::string line;
        if (!std::getline(file, line))
        {
            return rows;
        }
        const std::vector<std::string> header = SplitCsvLine(line);
        while (std::getline(file, line))
        {
            if (line.empty() || line == "\r")
            {
                continue;
            }
            if (auto row = ParseWeaponRow(header, line))
            {
                rows.push_back(*row);
            }
            else
            {
                ++badRows;
            }
        }
        return rows;
    }

    // Zeile mit diesem Namen (Spalte "Name"), oder nullptr
    inline const WeaponRow* FindWeapon(const std::vector<WeaponRow>& rows, const std::string& name)
    {
        for (const WeaponRow& row : rows)
        {
            if (row.name == name)
            {
                return &row;
            }
        }
        return nullptr;
    }
}
