// UnrealStrings.cpp
// Umsetzung: Strings_DE.csv in Strings_DE_Unreal.csv wandeln. Beschreibung siehe UnrealStrings.h.
#include "UnrealStrings.h"

#include "../../Seil_Haken/CsvRows.h"

#include <algorithm>
#include <istream>
#include <iterator>
#include <set>

namespace
{
    constexpr char kBackslash = '\\';
    constexpr char kQuote = '"';

    // Position einer Spalte in der Kopfzeile, oder header.size(), wenn sie fehlt
    std::size_t ColumnIndex(const std::vector<std::string>& header, const std::string& name)
    {
        return static_cast<std::size_t>(std::distance(header.begin(), std::find(header.begin(), header.end(), name)));
    }

    bool HasBackslash(const std::string& text)
    {
        return text.find(kBackslash) != std::string::npos;
    }

    bool IsBlank(const std::string& line)
    {
        return line.empty() || line == "\r";
    }
}

std::vector<StringEntry> ReadStringEntries(std::istream& source, std::vector<std::string>& errors)
{
    std::vector<StringEntry> entries;

    std::string line;
    if (!std::getline(source, line))
    {
        errors.push_back("Datei ist leer (keine Kopfzeile)");
        return entries;
    }
    const std::vector<std::string> header = SplitCsvLine(line);
    const std::size_t keyIndex = ColumnIndex(header, kSourceKeyColumn);
    const std::size_t textIndex = ColumnIndex(header, kSourceTextColumn);
    if (keyIndex == header.size() || textIndex == header.size())
    {
        errors.push_back(std::string("Kopfzeile: Spalte ") + kSourceKeyColumn + " oder " + kSourceTextColumn +
                         " fehlt");
        return entries;
    }

    std::set<std::string> seenKeys;
    int lineNumber = 1;
    while (std::getline(source, line))
    {
        ++lineNumber;
        if (IsBlank(line))
        {
            continue;
        }
        const std::string where = "Zeile " + std::to_string(lineNumber) + ": ";
        // Ungerade Zahl von " heisst: ein Feld ist nicht geschlossen, meist wegen eines Umbruchs in der Zelle
        if (std::count(line.begin(), line.end(), kQuote) % 2 != 0)
        {
            errors.push_back(where + "Anführungszeichen nicht geschlossen (Zeilenumbruch in einer Zelle?)");
            continue;
        }
        const std::vector<std::string> fields = SplitCsvLine(line);
        if (fields.size() != header.size())
        {
            errors.push_back(where + std::to_string(fields.size()) + " Felder statt " + std::to_string(header.size()));
            continue;
        }

        const StringEntry entry{fields[keyIndex], fields[textIndex]};
        std::string problem;
        if (entry.key.empty())
        {
            problem = "Key ist leer";
        }
        else if (!seenKeys.insert(entry.key).second)
        {
            problem = "Key " + entry.key + " kommt doppelt vor";
        }
        else if (entry.text.empty())
        {
            problem = std::string(kSourceTextColumn) + " ist leer bei " + entry.key;
        }
        else if (HasBackslash(entry.key) || HasBackslash(entry.text))
        {
            problem = "Backslash bei " + entry.key;
        }

        if (!problem.empty())
        {
            errors.push_back(where + problem);
            continue;
        }
        entries.push_back(entry);
    }
    return entries;
}

std::string MakeUnrealCsv(const std::vector<StringEntry>& entries)
{
    std::string out = kWriteUtf8Bom ? kUtf8ByteOrderMark : "";
    out += FormatCsvLine({kUnrealKeyColumn, kUnrealTextColumn});
    out += kLineEnd;
    for (const StringEntry& entry : entries)
    {
        out += FormatCsvLine({entry.key, entry.text});
        out += kLineEnd;
    }
    return out;
}
