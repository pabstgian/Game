// UnrealStrings.h
// SEILSCHAFT: macht aus Vorbereitung/Texte/Strings_DE.csv die Datei Strings_DE_Unreal.csv
// für den String-Table-Import von Unreal (Spalten Key,SourceString). Übergabe 3, Aufgabe D.
// Reines C++17 ohne Unreal-Abhängigkeit. Die Funktionen haben keinen Zustand und arbeiten auf Streams
// bzw. Text, damit sie ohne Dateien testbar sind. Das Programm dazu: MakeUnrealStrings.cpp.
#pragma once

#include <iosfwd>
#include <string>
#include <vector>

// ---- Einstellungen ---------------------------------------------------------

// Spalten in Strings_DE.csv (werden per Name gesucht, die Reihenfolge ist egal)
constexpr const char* kSourceKeyColumn = "Key";
constexpr const char* kSourceTextColumn = "Deutsch";

// Spalten, die der String-Table-Import von Unreal erwartet
constexpr const char* kUnrealKeyColumn = "Key";
constexpr const char* kUnrealTextColumn = "SourceString";

// UTF-8-BOM an den Dateianfang: damit Unreal und Excel die Umlaute sicher als UTF-8 lesen.
// Zeilenende ist immer \n (LF), wie in Strings_DE.csv.
constexpr bool kWriteUtf8Bom = true;
constexpr const char* kUtf8ByteOrderMark = "\xEF\xBB\xBF";
constexpr char kLineEnd = '\n';

// ---- Typen -----------------------------------------------------------------

struct StringEntry {
    std::string key;
    std::string text;   // Spalte Deutsch, unverändert
};

// ---- Schnittstelle ---------------------------------------------------------

// Liest den Inhalt von Strings_DE.csv (Kopfzeile + Datenzeilen) und liefert Key und Deutsch pro Zeile,
// in der Reihenfolge der Datei. Leere Zeilen werden übersprungen.
// Jeder Fehler kommt als eigener Text nach errors ("Zeile 7: ..."), die Zeile wird dann weggelassen:
//  - Spalte Key oder Deutsch fehlt in der Kopfzeile (dann keine Einträge)
//  - Anführungszeichen nicht geschlossen (so zeigt sich ein Zeilenumbruch in einer Zelle)
//  - falsche Anzahl Felder
//  - Key leer oder doppelt
//  - Deutsch leer
//  - Backslash in Key oder Deutsch (Unreal könnte \n usw. beim Import als Steuerzeichen lesen)
std::vector<StringEntry> ReadStringEntries(std::istream& source, std::vector<std::string>& errors);

// Baut den kompletten Inhalt von Strings_DE_Unreal.csv: (BOM) "Key,SourceString", dann eine Zeile
// pro Eintrag. Felder mit Komma oder Anführungszeichen kommen in Anführungszeichen (FormatCsvLine).
std::string MakeUnrealCsv(const std::vector<StringEntry>& entries);
