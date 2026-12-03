// CsvRowsTest.cpp
// Tests für CsvRows (Aufgabe C). Liest die echten Dateien aus Vorbereitung/Werte/.
// Aufruf: csv_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../CsvRows.h"
#include "../RopeLogic.h"
#include "TestUtil.h"

#include <fstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    constexpr const char* kStaminaFile = "DT_Ausdauer.csv";
    constexpr const char* kWeaponFile = "DT_Waffen.csv";

    // Erwartete Werte aus den Dateien (Stand der Übergabe)
    constexpr std::size_t kStaminaRowCount = 17;   // 17 seit den Korrekturen nach Übergabe 5 (Quergang, Enterhaken)
    constexpr std::size_t kWeaponRowCount = 7;

    // Liest alle Zeilen einer Datei. Leer, wenn die Datei fehlt.
    std::vector<std::string> ReadLines(const std::string& path)
    {
        std::vector<std::string> lines;
        std::ifstream file(path);
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != "\r")
            {
                lines.push_back(line);
            }
        }
        return lines;
    }

    template <typename RowT, typename ParseFn>
    std::vector<RowT> ParseAll(const std::vector<std::string>& lines, ParseFn parse, int& failedRows)
    {
        std::vector<RowT> rows;
        failedRows = 0;
        if (lines.empty())
        {
            return rows;
        }
        const std::vector<std::string> header = SplitCsvLine(lines.front());
        for (std::size_t i = 1; i < lines.size(); ++i)
        {
            if (auto row = parse(header, lines[i]))
            {
                rows.push_back(*row);
            }
            else
            {
                ++failedRows;
                std::cout << "         nicht lesbar: " << lines[i] << "\n";
            }
        }
        return rows;
    }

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

    void TestSplit(test::Counter& c)
    {
        using Fields = std::vector<std::string>;
        test::Check(c, SplitCsvLine("a,b,c") == Fields{"a", "b", "c"}, "Einfache Zeile");
        test::Check(c, SplitCsvLine("a,,c,") == Fields{"a", "", "c", ""}, "Leere Felder bleiben erhalten");
        test::Check(c, SplitCsvLine("a,\"b,c\",d") == Fields{"a", "b,c", "d"}, "Komma in Anführungszeichen");
        test::Check(c, SplitCsvLine("\"sagt \"\"Hallo\"\"\",x") == Fields{"sagt \"Hallo\"", "x"},
                    "Doppeltes Anführungszeichen wird zu einem");
        test::Check(c, SplitCsvLine("a,b\r") == Fields{"a", "b"}, "Windows-Zeilenende \\r wird entfernt");
        test::Check(c, SplitCsvLine("\xEF\xBB\xBFName,Wert") == Fields{"Name", "Wert"}, "UTF-8-BOM wird entfernt");
        test::Check(c, SplitCsvLine("").empty(), "Leere Zeile ergibt keine Felder");
    }

    void TestStaminaFile(test::Counter& c, const std::string& dir)
    {
        const std::vector<std::string> lines = ReadLines(dir + "/" + kStaminaFile);
        test::Check(c, !lines.empty(), std::string(kStaminaFile) + " gefunden", dir);
        if (lines.empty())
        {
            return;
        }

        int failed = 0;
        const auto rows = ParseAll<StaminaRow>(lines, ParseStaminaRow, failed);
        test::Check(c, failed == 0 && rows.size() == kStaminaRowCount, "Alle Zeilen von DT_Ausdauer.csv lesbar",
                    std::to_string(rows.size()) + " gelesen, " + std::to_string(failed) + " fehlerhaft");

        const StaminaRow* cling = FindByName(rows, "Festkrallen");
        test::Check(c, cling && cling->costPerSecond == kClingCostPerSec,
                    "Festkrallen in der CSV = kClingCostPerSec in RopeLogic.h (16.7)",
                    cling ? std::to_string(cling->costPerSecond) : "Zeile fehlt");

        const StaminaRow* jump = FindByName(rows, "Sprung");
        test::Check(c, jump && jump->costPerSecond == 0.0f && jump->costOneTime == 15.0f,
                    "Sprung: 0 pro Sekunde, 15 einmalig");

        const StaminaRow* rest = FindByName(rows, "Erholung_Karabiner");
        test::Check(c, rest && rest->costPerSecond == -5.0f &&
                           rest->action == "Am Karabiner eingehaengt (gesichert am Haken)",
                    "Erholung_Karabiner: -5 pro Sekunde, Text mit Klammern korrekt");

        // Übergabe 4, A8: Tee gibt einmalig 15 Ausdauer zurück (negativ = zurück)
        const StaminaRow* tea = FindByName(rows, "Tee");
        test::Check(c, tea && tea->costPerSecond == 0.0f && tea->costOneTime == -15.0f,
                    "Tee: 0 pro Sekunde, einmalig -15 (gibt 15 Ausdauer zurück)",
                    tea ? std::to_string(tea->costOneTime) : "Zeile fehlt");
    }

    void TestWeaponFile(test::Counter& c, const std::string& dir)
    {
        const std::vector<std::string> lines = ReadLines(dir + "/" + kWeaponFile);
        test::Check(c, !lines.empty(), std::string(kWeaponFile) + " gefunden", dir);
        if (lines.empty())
        {
            return;
        }

        int failed = 0;
        const auto rows = ParseAll<WeaponRow>(lines, ParseWeaponRow, failed);
        test::Check(c, failed == 0 && rows.size() == kWeaponRowCount, "Alle Zeilen von DT_Waffen.csv lesbar",
                    std::to_string(rows.size()) + " gelesen, " + std::to_string(failed) + " fehlerhaft");

        const WeaponRow* revolver = FindByName(rows, "Revolver");
        test::Check(c, revolver && revolver->displayName == "Steinbock 6" && revolver->magazine == 6 &&
                           revolver->reloadOnlyWhenSecured && !revolver->usableOnlyWhenSecured &&
                           revolver->damage == 55.0f,
                    "Revolver: Steinbock 6, 6 Schuss, Nachladen nur gesichert, Schaden 55");

        const WeaponRow* sniper = FindByName(rows, "Scharfschuetzengewehr");
        test::Check(c, sniper && sniper->hands == 2 && sniper->usableOnlyWhenSecured && sniper->range == 400.0f &&
                           sniper->recoil == 1.0f,
                    "Scharfschützengewehr: zweihändig, nur gesichert, 400 m, Rückstoss 1.0");

        const WeaponRow* knife = FindByName(rows, "Messer");
        test::Check(c, knife && knife->inventorySlots == 0 && knife->magazine == 0 && knife->weight == 0.3f,
                    "Messer: kein Inventarplatz, kein Magazin, 0.3 kg");
    }

    void TestRobustness(test::Counter& c)
    {
        const std::vector<std::string> header =
            SplitCsvLine("Name,Aktion,VerbrauchProSekunde,KostenEinmalig,Beschreibung");

        {
            // Andere Spaltenreihenfolge
            const std::vector<std::string> swapped =
                SplitCsvLine("Beschreibung,KostenEinmalig,VerbrauchProSekunde,Aktion,Name");
            const auto row = ParseStaminaRow(swapped, "Text,2.5,-1.5,Etwas tun,Test");
            test::Check(c, row && row->name == "Test" && row->costPerSecond == -1.5f && row->costOneTime == 2.5f,
                        "Andere Spaltenreihenfolge wird über die Namen richtig gelesen");
        }
        {
            const auto row = ParseStaminaRow(header, "Test,\"Aktion, mit Komma\",1.0,0,\"Text, auch mit Komma\"");
            test::Check(c, row && row->action == "Aktion, mit Komma" && row->description == "Text, auch mit Komma",
                        "Komma im Text, wenn in Anführungszeichen");
        }
        {
            const auto row = ParseStaminaRow(header, "Test,Aktion,1.0,0,Text\r");
            test::Check(c, row && row->description == "Text", "Windows-Zeilenende stört nicht");
        }
        test::Check(c, !ParseStaminaRow(header, "Test,Aktion,abc,0,Text"), "Keine Zahl: abgelehnt");
        test::Check(c, !ParseStaminaRow(header, "Test,Aktion,1.0abc,0,Text"), "Zahl mit Rest: abgelehnt");
        test::Check(c, !ParseStaminaRow(header, "Test,Aktion,16,7,0,Text"),
                    "Komma als Dezimaltrenner (zu viele Felder): abgelehnt");
        test::Check(c, !ParseStaminaRow(header, "Test,Aktion,1.0,0"), "Zu wenige Felder: abgelehnt");
        test::Check(c, !ParseStaminaRow(header, ""), "Leere Zeile: abgelehnt");
        {
            const std::vector<std::string> missing = SplitCsvLine("Name,Aktion,VerbrauchProSekunde,Beschreibung");
            test::Check(c, !ParseStaminaRow(missing, "Test,Aktion,1.0,Text"), "Fehlende Spalte: abgelehnt");
        }
        {
            const std::vector<std::string> extra =
                SplitCsvLine("Name,Aktion,VerbrauchProSekunde,KostenEinmalig,Beschreibung,Neu");
            const auto row = ParseStaminaRow(extra, "Test,Aktion,1.0,0,Text,egal");
            test::Check(c, row.has_value(), "Zusätzliche Spalte stört nicht");
        }

        const std::vector<std::string> weaponHeader = SplitCsvLine(
            "Name,Anzeigename,Typ,Haende,Schaden,Magazin,SchussProMinute,Nachladezeit,NachladenNurGesichert,"
            "NurGesichertBenutzbar,Rueckstoss,AusdauerProSchuss,Gewicht,Inventarplaetze,Reichweite,Beschreibung");
        test::Check(c, ParseWeaponRow(weaponHeader, "W,W,T,1,1,1,1,1,TRUE,0,0,0,0,0,0,X").has_value(),
                    "Wahrheitswerte TRUE und 0 werden akzeptiert");
        test::Check(c, !ParseWeaponRow(weaponHeader, "W,W,T,1,1,1,1,1,ja,false,0,0,0,0,0,X"),
                    "Wahrheitswert \"ja\": abgelehnt");
        test::Check(c, !ParseWeaponRow(weaponHeader, "W,W,T,1.5,1,1,1,1,true,false,0,0,0,0,0,X"),
                    "Ganzzahl mit Komma-Anteil (Haende 1.5): abgelehnt");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;

    test::Counter counter;
    std::cout << "== Werte: CSV-Zeile zerlegen ==\n";
    TestSplit(counter);
    std::cout << "\n== Werte: DT_Ausdauer.csv ==\n";
    TestStaminaFile(counter, dir);
    std::cout << "\n== Werte: DT_Waffen.csv ==\n";
    TestWeaponFile(counter, dir);
    std::cout << "\n== Werte: Robustheit ==\n";
    TestRobustness(counter);
    return test::Finish(counter, "CsvRows");
}
