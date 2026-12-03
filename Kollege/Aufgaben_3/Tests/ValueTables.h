// ValueTables.h
// Test-Hilfe: liest eine Werte-Tabelle (CSV) mit einer der Parse-Funktionen aus CsvRows.h,
// damit die Tests die echten Werte verwenden und keine Zahlen doppelt erfinden.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

#include <fstream>
#include <string>
#include <vector>

namespace test
{
    constexpr const char* kDifficultyFile = "DT_Schwierigkeit.csv";
    constexpr const char* kPlayerCountFile = "DT_Spielerzahl.csv";
    constexpr const char* kStaminaFile = "DT_Ausdauer.csv";

    // Alle lesbaren Zeilen der Datei. Leer, wenn die Datei fehlt.
    // badRows zählt die Zeilen, die parse ablehnt.
    template <typename RowT, typename ParseFn>
    std::vector<RowT> LoadTable(const std::string& path, ParseFn parse, int& badRows)
    {
        std::vector<RowT> rows;
        badRows = 0;
        std::ifstream file(path);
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
            if (auto row = parse(header, line))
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

    inline std::vector<DifficultyRow> LoadDifficulties(const std::string& dir, int& badRows)
    {
        return LoadTable<DifficultyRow>(dir + "/" + kDifficultyFile, ParseDifficultyRow, badRows);
    }

    inline std::vector<PlayerCountRow> LoadPlayerCounts(const std::string& dir, int& badRows)
    {
        return LoadTable<PlayerCountRow>(dir + "/" + kPlayerCountFile, ParsePlayerCountRow, badRows);
    }

    // Schwierigkeit mit diesem Namen (Spalte "Name"), oder nullptr
    inline std::vector<StaminaRow> LoadStamina(const std::string& dir, int& badRows)
    {
        return LoadTable<StaminaRow>(dir + "/" + kStaminaFile, ParseStaminaRow, badRows);
    }

    // Zeile mit diesem Namen (Spalte Name), oder nullptr
    template <typename RowT>
    const RowT* FindByName(const std::vector<RowT>& rows, const std::string& name)
    {
        for (const RowT& row : rows)
        {
            if (row.name == name)
            {
                return &row;
            }
        }
        return nullptr;
    }

    inline const DifficultyRow* FindDifficulty(const std::vector<DifficultyRow>& rows, const std::string& name)
    {
        return FindByName(rows, name);
    }
}
