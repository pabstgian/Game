// UnrealStringsTest.cpp
// Tests für UnrealStrings und FormatCsvLine (Übergabe 3, Aufgabe D), dann Vergleich der echten Dateien:
// Strings_DE_Unreal.csv muss gleich viele Zeilen, dieselben Keys (gleiche Reihenfolge) und dieselben
// deutschen Texte wie Strings_DE.csv haben und genau dem entsprechen, was MakeUnrealStrings erzeugt.
// Aufruf: unreal_strings_test [Ordner mit den Text-Dateien]   (Standard: ../../Vorbereitung/Texte)
#include "../UnrealStrings.h"
#include "../../../Seil_Haken/CsvRows.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultTextsDir = "../../Vorbereitung/Texte";
    constexpr const char* kSourceFile = "/Strings_DE.csv";
    constexpr const char* kUnrealFile = "/Strings_DE_Unreal.csv";

    std::string Join(const std::vector<std::string>& lines)
    {
        std::string out;
        for (const std::string& line : lines)
        {
            out += line + "\n";
        }
        return out;
    }

    std::vector<std::string> SplitLines(const std::string& text)
    {
        std::vector<std::string> lines;
        std::istringstream in(text);
        std::string line;
        while (std::getline(in, line))
        {
            if (!line.empty())
            {
                lines.push_back(line);
            }
        }
        return lines;
    }

    bool ReadFile(const std::string& path, std::string& content)
    {
        std::ifstream file(path, std::ios::binary);
        if (!file)
        {
            return false;
        }
        content.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
        return true;
    }

    std::vector<StringEntry> Read(const std::string& csv, std::vector<std::string>& errors)
    {
        std::istringstream in(csv);
        return ReadStringEntries(in, errors);
    }

    // true, wenn genau ein Fehler gemeldet wurde und er den Text enthält
    bool OneErrorWith(const std::vector<std::string>& errors, const std::string& part)
    {
        return errors.size() == 1 && errors.front().find(part) != std::string::npos;
    }

    void TestFormatCsvLine(test::Counter& c)
    {
        test::Check(c, FormatCsvLine({"A_01", "Hallo"}) == "A_01,Hallo", "Einfache Felder ohne Anführungszeichen",
                    FormatCsvLine({"A_01", "Hallo"}));
        test::Check(c, FormatCsvLine({"A_01", "Ich weiss, ihr"}) == "A_01,\"Ich weiss, ihr\"",
                    "Komma im Feld: Feld in Anführungszeichen", FormatCsvLine({"A_01", "Ich weiss, ihr"}));
        test::Check(c, FormatCsvLine({"A_01", "Er sagt \"Los\""}) == "A_01,\"Er sagt \"\"Los\"\"\"",
                    "Anführungszeichen im Feld wird verdoppelt", FormatCsvLine({"A_01", "Er sagt \"Los\""}));
        test::Check(c, FormatCsvLine({"A_01", "zwei\nZeilen"}) == "A_01,\"zwei\nZeilen\"",
                    "Zeilenumbruch im Feld: Feld in Anführungszeichen");
        test::Check(c, FormatCsvLine({"A_01", ""}) == "A_01,", "Leeres Feld am Ende bleibt leer");
        test::Check(c, FormatCsvLine({""}) == "\"\"" && SplitCsvLine(FormatCsvLine({""})).size() == 1,
                    "Ein einzelnes leeres Feld wird zu \"\" (sonst ginge es verloren)");
        test::Check(c, FormatCsvLine({}).empty(), "Keine Felder: leere Zeile");

        const std::vector<std::vector<std::string>> roundTrips{
            {"INTRO_02", "Ich weiss, ihr habt aufgehört zu suchen. Mir ist … so kalt."},
            {"X", "„Ich hätte auch aufgehört.“", "über Funk; kurzes, müdes Lachen"},
            {"Q", "\"", "\"\"", ",", "\",\""},
            {"", "", ""},
            {" Leerzeichen ", "  "},
        };
        bool allSame = true;
        for (const std::vector<std::string>& fields : roundTrips)
        {
            allSame = allSame && SplitCsvLine(FormatCsvLine(fields)) == fields;
        }
        test::Check(c, allSame, "SplitCsvLine(FormatCsvLine(Felder)) ergibt wieder dieselben Felder");
    }

    void TestReadStringEntries(test::Counter& c)
    {
        {
            // Andere Spalten-Reihenfolge, Zusatzspalte, BOM, Windows-Zeilenende, Leerzeile, Komma im Text
            const std::string csv = std::string(kUtf8ByteOrderMark) +
                                    "Regie,Deutsch,Key\r\n"
                                    "\"leise, müde\",\"Ich weiss, ihr habt aufgehört.\",INTRO_02\r\n"
                                    "\r\n"
                                    ",Wo bist du?,INTRO_03\r\n";
            std::vector<std::string> errors;
            const std::vector<StringEntry> entries = Read(csv, errors);
            test::Check(c, errors.empty() && entries.size() == 2, "Beispiel mit BOM, CRLF, Leerzeile: 2 Einträge, kein Fehler",
                        std::to_string(entries.size()) + " Einträge, " + std::to_string(errors.size()) + " Fehler");
            test::Check(c, entries.size() == 2 && entries[0].key == "INTRO_02" &&
                               entries[0].text == "Ich weiss, ihr habt aufgehört." && entries[1].key == "INTRO_03" &&
                               entries[1].text == "Wo bist du?",
                        "Key und Deutsch werden per Spaltenname gefunden, Reihenfolge bleibt");
        }
        {
            std::vector<std::string> errors;
            const std::vector<StringEntry> entries =
                Read(Join({"Key,Deutsch", "A_01,Eins", "A_02,Zwei", "A_01,Nochmal eins"}), errors);
            test::Check(c, OneErrorWith(errors, "Zeile 4") && OneErrorWith(errors, "doppelt") && entries.size() == 2,
                        "Doppelter Key: Fehler mit Zeilennummer, die anderen Zeilen bleiben",
                        errors.empty() ? "" : errors.front());
        }
        {
            std::vector<std::string> errors;
            Read(Join({"Key,Deutsch,Englisch", "A_01,,Hello"}), errors);
            test::Check(c, OneErrorWith(errors, "leer bei A_01"), "Deutsch leer: Fehler",
                        errors.empty() ? "" : errors.front());
        }
        {
            std::vector<std::string> errors;
            Read(Join({"Key,Deutsch", ",Text ohne Key"}), errors);
            test::Check(c, OneErrorWith(errors, "Key ist leer"), "Key leer: Fehler", errors.empty() ? "" : errors.front());
        }
        {
            std::vector<std::string> errors;
            Read(Join({"Key,Deutsch,Regie", "A_01,Text ohne Regie-Spalte"}), errors);
            test::Check(c, OneErrorWith(errors, "2 Felder statt 3"), "Falsche Anzahl Felder: Fehler",
                        errors.empty() ? "" : errors.front());
        }
        {
            std::vector<std::string> errors;
            Read(Join({"Key,Deutsch", "A_01,\"zwei", "Zeilen\""}), errors);
            test::Check(c, errors.size() == 2, "Zeilenumbruch in einer Zelle wird als Fehler erkannt",
                        std::to_string(errors.size()) + " Fehler");
        }
        {
            std::vector<std::string> errors;
            Read(Join({"Key,Deutsch", "A_01,links\\nrechts"}), errors);
            test::Check(c, OneErrorWith(errors, "Backslash"), "Backslash im Text: Fehler",
                        errors.empty() ? "" : errors.front());
        }
        {
            std::vector<std::string> errors;
            const std::vector<StringEntry> entries = Read(Join({"Key,Text", "A_01,Eins"}), errors);
            test::Check(c, OneErrorWith(errors, "Kopfzeile") && entries.empty(), "Spalte Deutsch fehlt: Fehler, keine Einträge",
                        errors.empty() ? "" : errors.front());
        }
        {
            std::vector<std::string> errors;
            const std::vector<StringEntry> entries = Read("", errors);
            test::Check(c, errors.size() == 1 && entries.empty(), "Leere Datei: Fehler");
        }
    }

    void TestMakeUnrealCsv(test::Counter& c)
    {
        const std::vector<StringEntry> entries{{"INTRO_01", "Basis … hier Seilschaft eins."},
                                               {"INTRO_02", "Ich weiss, ihr habt \"aufgehört\"."}};
        const std::string csv = MakeUnrealCsv(entries);
        const std::string bom = kWriteUtf8Bom ? kUtf8ByteOrderMark : "";
        const std::string expected = bom +
                                     "Key,SourceString\n"
                                     "INTRO_01,Basis … hier Seilschaft eins.\n"
                                     "INTRO_02,\"Ich weiss, ihr habt \"\"aufgehört\"\".\"\n";
        test::Check(c, csv == expected, "Ergebnis: Kopfzeile Key,SourceString, dann je Eintrag eine Zeile", csv);
        test::Check(c, csv.find('\r') == std::string::npos, "Nur \\n als Zeilenende");
        test::Check(c, MakeUnrealCsv({}) == bom + "Key,SourceString\n", "Ohne Einträge: nur die Kopfzeile");
    }

    void TestRealFiles(test::Counter& c, const std::string& dir)
    {
        std::string sourceText;
        std::string unrealText;
        const bool sourceOk = ReadFile(dir + kSourceFile, sourceText);
        const bool unrealOk = ReadFile(dir + kUnrealFile, unrealText);
        test::Check(c, sourceOk, "Strings_DE.csv gefunden", dir + kSourceFile);
        test::Check(c, unrealOk, "Strings_DE_Unreal.csv gefunden", dir + kUnrealFile);
        if (!sourceOk || !unrealOk)
        {
            return;
        }

        std::vector<std::string> errors;
        const std::vector<StringEntry> entries = Read(sourceText, errors);
        test::Check(c, errors.empty(), "Strings_DE.csv lässt sich ohne Fehler umwandeln",
                    errors.empty() ? "" : errors.front());

        const std::vector<std::string> sourceLines = SplitLines(sourceText);
        const std::vector<std::string> unrealLines = SplitLines(unrealText);
        test::Check(c, sourceLines.size() == unrealLines.size(), "Beide Dateien haben gleich viele Zeilen",
                    std::to_string(sourceLines.size()) + " / " + std::to_string(unrealLines.size()));
        if (unrealLines.empty())
        {
            return;
        }

        test::Check(c, SplitCsvLine(unrealLines.front()) == std::vector<std::string>{"Key", "SourceString"},
                    "Kopfzeile genau Key,SourceString", unrealLines.front());

        std::string wrongColumns;
        std::string wrongKeys;
        std::string wrongTexts;
        for (std::size_t i = 1; i < unrealLines.size(); ++i)
        {
            const std::vector<std::string> fields = SplitCsvLine(unrealLines[i]);
            const std::string where = "Zeile " + std::to_string(i + 1) + " ";
            if (fields.size() != 2)
            {
                wrongColumns += where;
                continue;
            }
            const std::size_t entry = i - 1;
            if (entry >= entries.size() || fields[0] != entries[entry].key)
            {
                // Nur die erste Abweichung melden, danach ist meist alles verschoben
                if (wrongKeys.empty())
                {
                    const std::string expected = entry < entries.size() ? entries[entry].key : "(keiner)";
                    wrongKeys = "erste Abweichung in " + where + "mit " + fields[0] + " statt " + expected;
                }
            }
            else if (fields[1] != entries[entry].text)
            {
                wrongTexts += where;
            }
        }
        test::Check(c, wrongColumns.empty(), "Jede Zeile hat genau 2 Spalten", wrongColumns);
        test::Check(c, wrongKeys.empty() && unrealLines.size() == entries.size() + 1,
                    "Dieselben Keys in derselben Reihenfolge", wrongKeys);
        test::Check(c, wrongTexts.empty(), "SourceString ist genau der Text aus Deutsch", wrongTexts);
        test::Check(c, unrealText == MakeUnrealCsv(entries),
                    "Strings_DE_Unreal.csv ist aktuell (sonst make_unreal_strings neu laufen lassen)");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultTextsDir;
    test::Counter counter;

    std::cout << "== Textliste: FormatCsvLine ==\n";
    TestFormatCsvLine(counter);
    std::cout << "\n== Textliste: Strings_DE.csv lesen ==\n";
    TestReadStringEntries(counter);
    std::cout << "\n== Textliste: Strings_DE_Unreal.csv bauen ==\n";
    TestMakeUnrealCsv(counter);
    std::cout << "\n== Textliste: echte Dateien ==\n";
    TestRealFiles(counter, dir);
    return test::Finish(counter, "UnrealStrings");
}
