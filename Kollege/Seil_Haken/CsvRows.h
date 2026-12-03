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

    // DT_Schwierigkeit.csv (Name wie oben)
    constexpr const char* kStaminaCost = "AusdauerVerbrauch";
    constexpr const char* kStaminaRecovery = "AusdauerErholung";
    constexpr const char* kEnemyHealth = "GegnerLeben";     // auch in DT_Spielerzahl.csv
    constexpr const char* kEnemyDamage = "GegnerSchaden";   // auch in DT_Spielerzahl.csv
    constexpr const char* kCratePitons = "HakenInKiste";
    constexpr const char* kCrateSupplies = "VorraeteInKiste";
    constexpr const char* kColdRate = "Auskuehlen";
    constexpr const char* kStormFrequency = "SturmHaeufigkeit";
    constexpr const char* kStormDuration = "SturmDauer";
    constexpr const char* kBrittleRock = "BruechigerFels";
    constexpr const char* kRadioRange = "FunkReichweite";
    constexpr const char* kNoiseDrillPitonShots = "LaermBohrhakenSchuesse";
    constexpr const char* kNoiseHammerVoice = "LaermHammerStimme";

    // DT_Spielerzahl.csv
    constexpr const char* kPlayers = "Spieler";
    constexpr const char* kEnemyCount = "GegnerAnzahl";

    // DT_Abnutzung.csv (Name wie oben)
    constexpr const char* kWearPerUse = "AbnutzungProGebrauch";
    constexpr const char* kUse = "Gebrauch";
    constexpr const char* kEffectFrom = "WirkungAb";
    constexpr const char* kEffectMax = "WirkungMax";
    constexpr const char* kBrokenFindStart = "KaputterFundStart";

    // DT_Rezepte.csv (Name und Beschreibung wie oben)
    constexpr const char* kIngredient1 = "Zutat1";
    constexpr const char* kAmount1 = "Menge1";
    constexpr const char* kIngredient2 = "Zutat2";
    constexpr const char* kAmount2 = "Menge2";
    constexpr const char* kResult = "Ergebnis";

    // DT_Items.csv
    constexpr const char* kPerSlot = "ProPlatz";
    constexpr const char* kEffect = "Wirkung";
    constexpr const char* kValue = "Wert";

    // DT_Gegner.csv (Name und Schaden wie oben)
    constexpr const char* kHealth = "Leben";
    constexpr const char* kSpeed = "Tempo";
    constexpr const char* kPerception = "Wahrnehmung";
    constexpr const char* kAttackDistance = "Angriffsabstand";
    constexpr const char* kLoot1 = "Beute1";
    constexpr const char* kLootMin1 = "Min1";
    constexpr const char* kLootMax1 = "Max1";
    constexpr const char* kLoot2 = "Beute2";
    constexpr const char* kLootMin2 = "Min2";
    constexpr const char* kLootMax2 = "Max2";

    // DT_Funde.csv (Name wie oben, Menge1 und Menge2 wie bei DT_Rezepte.csv)
    constexpr const char* kLocation = "Ort";
    constexpr const char* kAltitude = "Hoehe";
    constexpr const char* kContent1 = "Inhalt1";
    constexpr const char* kContent2 = "Inhalt2";
    constexpr const char* kContent3 = "Inhalt3";
    constexpr const char* kAmount3 = "Menge3";
    constexpr const char* kBroken = "Kaputt";
    constexpr const char* kTextKey = "TextKey";
    constexpr const char* kRisky = "Riskant";

    // DT_Nester.csv (Name, Ort und Hoehe wie oben)
    constexpr const char* kSpawnEnemy = "Gegner";
    constexpr const char* kMaxActive = "MaxAktiv";
    constexpr const char* kSpawnInterval = "Intervall";
    constexpr const char* kLootFactor = "BeuteFaktor";

    // DT_Lagerkiste.csv: eine Zeile pro Lager, die Spaltennamen sind die Item-Namen aus DT_Items.csv
    constexpr const char* kCamp = "Lager";
    constexpr const char* kPitons = "Haken";
    constexpr const char* kEnergyBars = "Energieriegel";
    constexpr const char* kBandages = "Verband";
    constexpr const char* kChalk = "Kreide";
    constexpr const char* kFixedRopeRolls = "FixseilRolle";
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

// Eine Zeile aus DT_Schwierigkeit.csv. Alle Zahlen sind Faktoren (1.0 = wie Normal).
struct DifficultyRow {
    std::string name;            // Name: Einsteiger, Normal, Expedition
    float staminaCost;           // AusdauerVerbrauch
    float staminaRecovery;       // AusdauerErholung
    float enemyHealth;           // GegnerLeben
    float enemyDamage;           // GegnerSchaden
    float cratePitons;           // HakenInKiste
    float crateSupplies;         // VorraeteInKiste
    float coldRate;              // Auskuehlen
    float stormFrequency;        // SturmHaeufigkeit
    float stormDuration;         // SturmDauer
    float brittleRock;           // BruechigerFels
    float radioRange;            // FunkReichweite
    bool noiseDrillPitonShots;   // LaermBohrhakenSchuesse: Bohrhaken und Schüsse locken Gegner an
    bool noiseHammerVoice;       // LaermHammerStimme: Hammerschläge und Voice-Chat locken Gegner an
};

// Eine Zeile aus DT_Spielerzahl.csv. Die Zahlen sind Faktoren (1.0 = wie 2 Spieler).
struct PlayerCountRow {
    int players;                 // Spieler (1 bis 4)
    float enemyHealth;           // GegnerLeben
    float enemyDamage;           // GegnerSchaden
    float enemyCount;            // GegnerAnzahl
};

// Eine Zeile aus DT_Abnutzung.csv. Abnutzung geht von 0 (neu) bis 1 (kaputt).
struct WearRow {
    std::string name;            // Name: Steigeisen, Messer, Seil, Waffe
    float wearPerUse;            // AbnutzungProGebrauch
    std::string use;             // Gebrauch, z.B. "pro Tritt auf Eis" (nur zum Lesen)
    float effectFrom;            // WirkungAb: ab dieser Abnutzung wirkt sie sich aus
    float effectMax;             // WirkungMax: Wirkung bei Abnutzung 1.0 (Bedeutung je Gegenstand)
    float brokenFindStart;       // KaputterFundStart: Abnutzung eines kaputten Funds
};

// Eine Zeile aus DT_Rezepte.csv. Höchstens zwei Zutaten, Ergebnis immer 1 Stück.
struct RecipeRow {
    std::string name;            // Name (Row Name in Unreal)
    std::string ingredient1;     // Zutat1
    int amount1;                 // Menge1
    std::string ingredient2;     // Zutat2, leer wenn keine
    int amount2;                 // Menge2, 0 wenn keine
    std::string result;          // Ergebnis (Item-Name)
    std::string description;     // Beschreibung
};

// Eine Zeile aus DT_Items.csv: Gewicht und Inventarplätze pro Item (Waffen stehen in DT_Waffen.csv).
struct ItemRow {
    std::string name;            // Name (Row Name in Unreal, ohne Leerzeichen)
    std::string displayName;     // Anzeigename
    float weight;                // Gewicht in kg pro Stück
    int inventorySlots;          // Inventarplaetze pro Stapel (0 = am Körper oder Gurt getragen)
    int perSlot;                 // ProPlatz: so viele Stück passen in einen Stapel
    std::string effect;          // Wirkung, leer wenn keine
    float value;                 // Wert der Wirkung (Bedeutung je Wirkung, siehe Werte/README.md)
    std::string description;     // Beschreibung
};

// Eine Zeile aus DT_Gegner.csv
struct EnemyRow {
    std::string name;            // Name (Row Name in Unreal), z.B. "Sturzflieger"
    float health;                // Leben (vor der Skalierung mit Schwierigkeit und Spielerzahl)
    float damage;                // Schaden pro Angriff; Seilnager: Seil-Schaden pro Sekunde Nagen
    float speed;                 // Tempo in m/s (Sturzflieger: Sturzflug)
    float perception;            // Wahrnehmung in m
    float attackDistance;        // Angriffsabstand in m
    std::string loot1;           // Beute1 (Item-Name aus DT_Items.csv), leer wenn keine
    int lootMin1;                // Min1
    int lootMax1;                // Max1
    std::string loot2;           // Beute2, leer wenn keine
    int lootMin2;                // Min2
    int lootMax2;                // Max2
};

// Eine Zeile aus DT_Funde.csv (Funde der Expedition, immer am selben Ort)
struct FindRow {
    std::string name;            // Name (Row Name in Unreal), z.B. "F01_Gisler"
    std::string location;        // Ort (nur zum Lesen), z.B. "Leiche Gisler, untere Wand"
    float altitude;              // Hoehe in m
    std::string item1;           // Inhalt1 (Item aus DT_Items.csv oder Waffe aus DT_Waffen.csv)
    int amount1;                 // Menge1
    std::string item2;           // Inhalt2, leer wenn keiner
    int amount2;                 // Menge2
    std::string item3;           // Inhalt3, leer wenn keiner
    int amount3;                 // Menge3
    bool broken;                 // Kaputt: Ausrüstung mit Abnutzung startet mit KaputterFundStart
    std::string textKey;         // TextKey (Tagebuchseite oder Notiz aus Strings_DE.csv), leer wenn keiner
    bool risky;                  // Riskant: abseits der Route, bessere Beute
};

// Eine Zeile aus DT_Lagerkiste.csv: Inhalt der Lager-Kiste auf Normal (vor der Schwierigkeit)
// Eine Zeile aus DT_Nester.csv
struct NestRow {
    std::string name;            // Name (Row Name in Unreal), z.B. "N02_Hoehle_Gross"
    std::string location;        // Ort (nur zum Lesen)
    float altitude;              // Hoehe in m
    std::string enemy;           // Gegner, den das Nest spawnt (Name aus DT_Gegner.csv)
    int maxActive;               // MaxAktiv: höchstens so viele gleichzeitig aktiv
    float intervalS;             // Intervall: Sekunden zwischen zwei Spawns
    int lootFactor;              // BeuteFaktor: Beute des Nests (Zeile Nest in DT_Gegner.csv) mal diesen Faktor
};

struct CrateRow {
    int camp;                    // Lager: 0 = Start, 1 bis 4 (Row Name in Unreal)
    int pitons;                  // Haken
    int energyBars;              // Energieriegel
    int bandages;                // Verband
    int chalk;                   // Kreide
    int fixedRopeRolls;          // FixseilRolle
};

// ---- Schnittstelle ---------------------------------------------------------

// Zerlegt eine CSV-Zeile in Felder. Trenner ist das Komma.
// Felder dürfen in Anführungszeichen stehen ("a,b" ist ein Feld, "" darin ist ein Anführungszeichen).
// Ein \r am Zeilenende (Windows) und ein UTF-8-BOM am Zeilenanfang werden entfernt.
std::vector<std::string> SplitCsvLine(const std::string& line);

// Gegenstück zu SplitCsvLine: setzt Felder mit Komma zu einer Zeile zusammen (ohne Zeilenende).
// Ein Feld mit Komma, Anführungszeichen oder Zeilenumbruch kommt in Anführungszeichen, " darin wird zu "".
// SplitCsvLine(FormatCsvLine(f)) == f für alle Felder ohne Zeilenumbruch.
std::string FormatCsvLine(const std::vector<std::string>& fields);

// Wandelt eine Datenzeile von DT_Ausdauer.csv in einen StaminaRow.
// header = SplitCsvLine(erste Zeile der Datei).
// Leer (std::nullopt), wenn eine Spalte fehlt, die Zahl der Felder nicht zum Header passt
// oder eine Zahl nicht lesbar ist. Zahlen immer mit Punkt (16.7), unabhängig von der Spracheinstellung.
std::optional<StaminaRow> ParseStaminaRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Waffen.csv in einen WeaponRow. Regeln wie bei ParseStaminaRow.
// Wahrheitswerte: true/false (gross oder klein) oder 1/0.
std::optional<WeaponRow> ParseWeaponRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Schwierigkeit.csv in einen DifficultyRow. Regeln wie bei ParseStaminaRow.
std::optional<DifficultyRow> ParseDifficultyRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Spielerzahl.csv in einen PlayerCountRow. Regeln wie bei ParseStaminaRow.
std::optional<PlayerCountRow> ParsePlayerCountRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Abnutzung.csv in einen WearRow. Regeln wie bei ParseStaminaRow.
std::optional<WearRow> ParseWearRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Rezepte.csv in einen RecipeRow. Regeln wie bei ParseStaminaRow.
// Zutat2 darf leer sein, Menge2 muss trotzdem eine Zahl sein (0).
std::optional<RecipeRow> ParseRecipeRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Items.csv in einen ItemRow. Regeln wie bei ParseStaminaRow.
// Wirkung darf leer sein, Wert muss trotzdem eine Zahl sein (0).
std::optional<ItemRow> ParseItemRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Gegner.csv in einen EnemyRow. Regeln wie bei ParseStaminaRow.
// Beute1 und Beute2 dürfen leer sein, Min und Max müssen trotzdem Zahlen sein (0).
std::optional<EnemyRow> ParseEnemyRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Funde.csv in einen FindRow. Regeln wie bei ParseStaminaRow.
// Inhalt2, Inhalt3 und TextKey dürfen leer sein, die Mengen müssen trotzdem Zahlen sein (0).
// Kaputt und Riskant: true/false (gross oder klein) oder 1/0.
std::optional<FindRow> ParseFindRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Nester.csv in einen NestRow. Regeln wie bei ParseStaminaRow.
std::optional<NestRow> ParseNestRow(const std::vector<std::string>& header, const std::string& line);

// Wandelt eine Datenzeile von DT_Lagerkiste.csv in einen CrateRow. Regeln wie bei ParseStaminaRow.
// Alle Felder sind Ganzzahlen.
std::optional<CrateRow> ParseCrateRow(const std::vector<std::string>& header, const std::string& line);
