// StringKeys.h
// Test-Hilfe für Übergabe 5: liest alle Keys (erste Spalte "Key") aus Vorbereitung/Texte/Strings_DE.csv,
// in der Reihenfolge der Datei. So schreiben die Tests keine Keys selbst in den Code.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

#include <fstream>
#include <string>
#include <vector>

namespace test
{
    constexpr const char* kStringsFile = "Strings_DE.csv";
    constexpr const char* kKeyColumn = "Key";

    // Alle nicht leeren Keys aus <dir>/Strings_DE.csv. Leer, wenn die Datei fehlt oder die Spalte Key fehlt.
    inline std::vector<std::string> LoadStringKeys(const std::string& dir)
    {
        std::vector<std::string> keys;
        std::ifstream file(dir + "/" + kStringsFile);
        std::string line;
        if (!std::getline(file, line))
        {
            return keys;
        }
        const std::vector<std::string> header = SplitCsvLine(line);
        if (header.empty() || header[0] != kKeyColumn)
        {
            return keys;
        }
        while (std::getline(file, line))
        {
            const std::vector<std::string> fields = SplitCsvLine(line);
            if (!fields.empty() && !fields[0].empty())
            {
                keys.push_back(fields[0]);
            }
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
