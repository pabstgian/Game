// CsvRows.h
// SEILSCHAFT: eine CSV-Zeile aus Vorbereitung/Werte/ in einen Struct wandeln (Aufgabe C, optional).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Gebrauch:
//   const std::vector<std::string> header = SplitCsvLine(ersteZeile);
//   std::optional<StaminaRow> row = ParseStaminaRow(header, zeile);
// Die Spalten werden über ihren Namen aus der ersten Zeile gefunden. Die Reihenfolge
// der Spalten in der Datei ist darum egal, und neue Spalten stören nicht.
//
// In Unreal übernimmt der DataTable-Import diese Arbeit (siehe Vorbereitung/Werte/README.md).
// Die Structs hier haben dieselben Felder und dienen zum Testen ausserhalb der Engine.
#pragma once

#include <optional>
#include <string>
#include <vector>

// ---- Spaltennamen (erste Zeile der CSV-Dateien) -----------------------------

namespace csv_columns
{
    // Beide Dateien
    constexpr const char* kName = "Name";
    constexpr const char* kDescription = "Beschreibung";

    // DT_Ausdauer.csv
    constexpr const char* kAction = "Aktion";
    constexpr const char* kCostPerSecond = "VerbrauchProSekunde";
    constexpr const char* kCostOneTime = "KostenEinmalig";

    // DT_Waffen.csv
    constexpr const char* kDisplayName = "Anzeigename";
    constexpr const char* kType = "Typ";
    constexpr const char* kHands = "Haende";
    constexpr const char* kDamage = "Schaden";
    constexpr const char* kMagazine = "Magazin";
    constexpr const char* kRoundsPerMinute = "SchussProMinute";
    constexpr const char* kReloadTime = "Nachladezeit";
    constexpr const char* kReloadOnlyWhenSecured = "NachladenNurGesichert";
    constexpr const char* kUsableOnlyWhenSecured = "NurGesichertBenutzbar";
    constexpr const char* kRecoil = "Rueckstoss";
    constexpr const char* kStaminaPerShot = "AusdauerProSchuss";
    constexpr const char* kWeight = "Gewicht";
    constexpr const char* kInventorySlots = "Inventarplaetze";
    constexpr const char* kRange = "Reichweite";
}

// ---- Structs ---------------------------------------------------------------

// Eine Zeile aus DT_Ausdauer.csv
struct StaminaRow {
    std::string name;          // Name (Row Name in Unreal), z.B. "Festkrallen"
    std::string action;        // Aktion
    float costPerSecond;       // VerbrauchProSekunde (negativ = Erholung)
    float costOneTime;         // KostenEinmalig
    std::string description;   // Beschreibung
};

// Eine Zeile aus DT_Waffen.csv
struct WeaponRow {
    std::string name;             // Name (Row Name in Unreal), z.B. "Pistole"
    std::string displayName;      // Anzeigename, z.B. "Dohle P17"
    std::string type;             // Typ
    int hands;                    // Haende (2 = nur gesichert oder auf Vorsprung)
    float damage;                 // Schaden
    int magazine;                 // Magazin
    float roundsPerMinute;        // SchussProMinute
    float reloadTime;             // Nachladezeit in Sekunden
    bool reloadOnlyWhenSecured;   // NachladenNurGesichert
    bool usableOnlyWhenSecured;   // NurGesichertBenutzbar
    float recoil;                 // Rueckstoss 0..1
    float staminaPerShot;         // AusdauerProSchuss
    float weight;                 // Gewicht in kg
    int inventorySlots;           // Inventarplaetze
    float range;                  // Reichweite in m
    std::string description;      // Beschreibung
};

// ---- Schnittstelle ---------------------------------------------------------

// Zerlegt eine CSV-Zeile in Felder. Trenner ist das Komma.
// Felder dürfen in Anführungszeichen stehen ("a,b" ist ein Feld, "" darin ist ein Anführungszeichen).
// Ein \r am Zeilenende (Windows) und ein UTF-8-BOM am Zeilenanfang werden entfernt.
std::vector<std::string> SplitCsvLine(const std::string& line);

// Wandelt eine Datenzeile von DT_Ausdauer.csv in einen StaminaRow.
// header = SplitCsvLine(erste Zeile der Datei).
// Leer (std::nullopt), wenn eine Spalte fehlt, die Zahl der Felder nicht zum Header passt
// oder eine Zahl nicht lesbar ist. Zahlen immer mit Punkt (16.7), unabhängig von der Spracheinstellung.
std::optional<StaminaRow> ParseStaminaRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Waffen.csv in einen WeaponRow. Regeln wie bei ParseStaminaRow.
// Wahrheitswerte: true/false (gross oder klein) oder 1/0.
std::optional<WeaponRow> ParseWeaponRow(const std::vector<std::string>& header, const std::string& line);
