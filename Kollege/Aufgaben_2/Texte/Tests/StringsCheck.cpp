// StringsCheck.cpp
// Prüft Vorbereitung/Texte/Strings_DE.csv (Übergabe 2, Aufgabe C, „Prüfungen“).
// Nach jedem Nachtrag neuer Sätze wieder laufen lassen.
// Aufruf: strings_check [Pfad zur CSV]   (Standard: ../../Vorbereitung/Texte/Strings_DE.csv)
#include "../../../Seil_Haken/CsvRows.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cctype>
#include <fstream>
#include <set>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultPath = "../../Vorbereitung/Texte/Strings_DE.csv";

    // Spalten genau in dieser Reihenfolge (Übergabe 2, Abschnitt 6)
    const std::vector<std::string> kExpectedHeader{"Key",   "Deutsch", "Englisch", "Sprecher",
                                                   "Stimmung", "Hoehe", "Regie",    "Quelle"};
    enum Column { kKey, kGerman, kEnglish };

    // Zeichen, die nur in Regieanweisungen vorkommen und darum nicht in "Deutsch" gehören
    constexpr const char* kDirectionMarks = "[]*()";

    bool ValidKey(const std::string& key)
    {
        if (key.empty())
        {
            return false;
        }
        for (unsigned char ch : key)
        {
            if (!(std::isupper(ch) || std::isdigit(ch) || ch == '_'))
            {
                return false;
            }
        }
        return true;
    }
}

int main(int argc, char** argv)
{
    const std::string path = argc > 1 ? argv[1] : kDefaultPath;
    test::Counter c;

    std::ifstream file(path);
    std::string line;
    const bool opened = static_cast<bool>(std::getline(file, line));
    test::Check(c, opened, "Strings_DE.csv gefunden", path);
    if (!opened)
    {
        return test::Finish(c, "Strings_DE");
    }
    test::Check(c, SplitCsvLine(line) == kExpectedHeader,
                "Kopfzeile: Key,Deutsch,Englisch,Sprecher,Stimmung,Hoehe,Regie,Quelle", line);

    std::set<std::string> keys;
    std::string wrongColumns, badKeys, duplicates, emptyGerman, filledEnglish, marksInGerman;
    int rowCount = 0;
    int lineNumber = 1;
    while (std::getline(file, line))
    {
        ++lineNumber;
        if (line.empty() || line == "\r")
        {
            continue;
        }
        ++rowCount;
        const std::vector<std::string> fields = SplitCsvLine(line);
        const std::string where = "Zeile " + std::to_string(lineNumber) + " ";
        if (fields.size() != kExpectedHeader.size())
        {
            // Auch ein Umbruch in einer Zelle landet hier, weil die Zeile dann zerfällt
            wrongColumns += where;
            continue;
        }
        const std::string& key = fields[kKey];
        if (!ValidKey(key))
        {
            badKeys += where + "(" + key + ") ";
        }
        if (!keys.insert(key).second)
        {
            duplicates += key + " ";
        }
        if (fields[kGerman].find_first_not_of(" \t") == std::string::npos)
        {
            emptyGerman += key + " ";
        }
        if (!fields[kEnglish].empty())
        {
            filledEnglish += key + " ";
        }
        if (fields[kGerman].find_first_of(kDirectionMarks) != std::string::npos)
        {
            marksInGerman += key + " ";
        }
    }

    test::Check(c, rowCount > 0, "Zeilen ohne Kopfzeile: " + std::to_string(rowCount));
    test::Check(c, wrongColumns.empty(), "Jede Zeile hat 8 Spalten (kein Umbruch in Zellen)", wrongColumns);
    test::Check(c, badKeys.empty(), "Keys nur aus A-Z, 0-9 und _", badKeys);
    test::Check(c, duplicates.empty(), "Jeder Key kommt nur einmal vor", duplicates);
    test::Check(c, emptyGerman.empty(), "Deutsch ist nie leer", emptyGerman);
    test::Check(c, filledEnglish.empty(), "Englisch ist überall leer", filledEnglish);
    test::Check(c, marksInGerman.empty(), "Keine Regie-Zeichen [ ] * ( ) in Deutsch", marksInGerman);
    return test::Finish(c, "Strings_DE");
}
