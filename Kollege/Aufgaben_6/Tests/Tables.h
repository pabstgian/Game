// Tables.h
// Test-Hilfe für Übergabe 6: liest DT_Funde.csv, DT_Lagerkiste.csv und die Keys aus Strings_DE.csv mit den vorhandenen
// Funktionen (ParseFindRow und ParseCrateRow aus CsvRows.h, ReadStringEntries aus Aufgaben_3/Texte/UnrealStrings.h).
// Baut auf Kollege/Aufgaben_4/Tests/Tables.h auf (LoadItems, LoadWear, LoadTable, FindByName) und nutzt
// LoadWeapons aus Kollege/Aufgaben_2/Tests/WeaponTable.h. Wer LoadStringKeys braucht, baut
// ../Aufgaben_3/Texte/UnrealStrings.cpp mit.
#pragma once

#include "../../Aufgaben_2/Tests/WeaponTable.h"
#include "../../Aufgaben_3/Texte/UnrealStrings.h"
#include "../../Aufgaben_4/Tests/Tables.h"

#include <fstream>
#include <string>
#include <vector>

namespace test
{
    constexpr const char* kFindFile = "DT_Funde.csv";
    constexpr const char* kCrateFile = "DT_Lagerkiste.csv";
    constexpr const char* kStringsFile = "Strings_DE.csv";

    inline std::vector<FindRow> LoadFinds(const std::string& dir, int& badRows)
    {
        return LoadTable<FindRow>(dir + "/" + kFindFile, ParseFindRow, badRows);
    }

    inline std::vector<CrateRow> LoadCrates(const std::string& dir, int& badRows)
    {
        return LoadTable<CrateRow>(dir + "/" + kCrateFile, ParseCrateRow, badRows);
    }

    // Alle Keys aus <dir>/Strings_DE.csv, in der Reihenfolge der Datei. Leer, wenn die Datei fehlt.
    // errors bekommt die Fehler von ReadStringEntries (z.B. doppelter Key), Zeilen mit Fehlern fehlen dann.
    inline std::vector<std::string> LoadStringKeys(const std::string& dir, std::vector<std::string>& errors)
    {
        std::vector<std::string> keys;
        errors.clear();
        std::ifstream file(dir + "/" + kStringsFile);
        if (!file)
        {
            errors.push_back(std::string("Datei fehlt: ") + kStringsFile);
            return keys;
        }
        for (const StringEntry& entry : ReadStringEntries(file, errors))
        {
            keys.push_back(entry.key);
        }
        return keys;
    }

    inline bool Contains(const std::vector<std::string>& keys, const std::string& key)
    {
        for (const std::string& k : keys)
        {
            if (k == key)
            {
                return true;
            }
        }
        return false;
    }
}
