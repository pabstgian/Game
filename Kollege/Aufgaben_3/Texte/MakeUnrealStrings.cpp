// MakeUnrealStrings.cpp
// Programm: erzeugt Vorbereitung/Texte/Strings_DE_Unreal.csv aus Strings_DE.csv.
// Nach jeder Änderung an Strings_DE.csv neu laufen lassen (siehe README.md, oder make_unreal_strings.sh).
// Aufruf: make_unreal_strings [Strings_DE.csv] [Strings_DE_Unreal.csv]
//   Standard: ../../Vorbereitung/Texte/Strings_DE.csv und ../../Vorbereitung/Texte/Strings_DE_Unreal.csv
// Bei einem Fehler in Strings_DE.csv wird nichts geschrieben.
#include "UnrealStrings.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultSource = "../../Vorbereitung/Texte/Strings_DE.csv";
    constexpr const char* kDefaultTarget = "../../Vorbereitung/Texte/Strings_DE_Unreal.csv";
}

int main(int argc, char** argv)
{
    const std::string sourcePath = argc > 1 ? argv[1] : kDefaultSource;
    const std::string targetPath = argc > 2 ? argv[2] : kDefaultTarget;

    std::ifstream source(sourcePath, std::ios::binary);
    if (!source)
    {
        std::cerr << "Kann " << sourcePath << " nicht öffnen.\n";
        return 1;
    }

    std::vector<std::string> errors;
    const std::vector<StringEntry> entries = ReadStringEntries(source, errors);
    if (!errors.empty())
    {
        std::cerr << "Fehler in " << sourcePath << ", nichts geschrieben:\n";
        for (const std::string& error : errors)
        {
            std::cerr << "  " << error << "\n";
        }
        return 1;
    }

    // binary: auch unter Windows nur \n als Zeilenende
    std::ofstream target(targetPath, std::ios::binary | std::ios::trunc);
    target << MakeUnrealCsv(entries);
    if (!target)
    {
        std::cerr << "Kann " << targetPath << " nicht schreiben.\n";
        return 1;
    }
    std::cout << entries.size() << " Texte nach " << targetPath << " geschrieben.\n";
    return 0;
}
