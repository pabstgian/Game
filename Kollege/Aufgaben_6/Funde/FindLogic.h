// FindLogic.h
// SEILSCHAFT: Funde der Expedition und riskante Funde (Schritte 11.7 und 12.4). Rucksäcke, Tagebuchseiten und
// Ausrüstung der verschollenen Expedition liegen immer am selben Ort (Vorbereitung/Werte/DT_Funde.csv). Ein Fund gibt
// seinen Inhalt einmal pro Team, danach ist er leer. In kaputten Funden ist die Ausrüstung abgenutzt und funktioniert
// erst nach der Reparatur im Lager richtig. Riskante Funde liegen abseits der Route und haben bessere Beute.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: welche Funde das Team schon geöffnet hat,
// hält der Aufrufer selbst (openedByTeam, die Namen der Funde) und gibt es jedes Mal mit.
//
// FindRow (eine Zeile aus DT_Funde.csv) und ParseFindRow stehen in Kollege/Seil_Haken/CsvRows.h, WearRow (eine Zeile
// aus DT_Abnutzung.csv) dort ebenfalls. Die Abnutzung kaputter Funde kommt aus BrokenFindWear
// (Kollege/Aufgaben_4/Abnutzung/WearLogic.h). Was mit einer Tagebuchseite (TextKey) passiert, regelt der
// Story-Fortschritt (Kollege/Claude_1), nicht diese Datei: der TextKey wird nur mitgeliefert.
//
// Ablauf im Spiel (ein Spieler öffnet den Fund, der Server entscheidet für das ganze Team; openedByTeam ist die
// eine Liste des Teams auf dem Server, nicht eine pro Spieler):
//   const FindResult result = OpenFind(find, openedByTeam, wearRows, weaponNames);
//   if (MarkFindOpened(openedByTeam, find))   // true nur für die Öffnung, die den Fund neu einträgt
//   {
//       // result.items und result.textKey an das Team verteilen
//   }
//   // false: der Fund war schon offen (oder hat keinen Namen), es wird nichts verteilt
// Die Beute nur verteilen, wenn MarkFindOpened true liefert. Dann bekommt das Team sie genau einmal, auch wenn zwei
// Spieler den Fund gleichzeitig öffnen und beide OpenFind vor dem ersten MarkFindOpened aufrufen (z.B. weil das
// Merken erst am Ende einer Durchsuchen-Animation kommt): beide Ergebnisse sind dann voll, aber nur ein
// MarkFindOpened liefert true.
#pragma once

#include "../../Seil_Haken/CsvRows.h"
#include "../../Aufgaben_4/Abnutzung/WearLogic.h"

#include <set>
#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

constexpr int kMinFoundAmount = 1;                   // kleinere Mengen (0 oder negativ) fallen weg
constexpr float kNormalFoundWear = kNewWear;         // Abnutzung eines normalen (nicht kaputten) Items: neu, 0
constexpr const char* kWeaponWearRowName = "Waffe";  // Zeile in DT_Abnutzung.csv für Waffen ohne eigene Zeile

static_assert(kMinFoundAmount > 0, "Funde: ein Item im Fund muss mindestens 1 Stück haben");

// ---- Aufbau von DT_Funde.csv (fest, nicht einstellbar) ---------------------

// Inhalt-Plätze pro Fund: Inhalt1 bis Inhalt3 in DT_Funde.csv. Nicht einstellbar, fest an die drei Felderpaare
// item1/amount1 bis item3/amount3 von FindRow (CsvRows.h) gebunden. Mehr oder weniger Plätze gehen nur, wenn
// FindRow, ParseFindRow und Contents() in FindLogic.cpp mitgeändert werden.
constexpr int kFindContentSlots = 3;

static_assert(kFindContentSlots == 3, "Funde: FindRow hat genau Inhalt1 bis Inhalt3 (nicht einstellbar)");

// ---- Typen -----------------------------------------------------------------

// Ein Item aus einem Fund
struct FoundItem {
    std::string item;                // Item-Name aus DT_Items.csv oder Waffe aus DT_Waffen.csv (Spalte Name)
    int amount = 0;                  // Stückzahl, immer mindestens kMinFoundAmount
    bool broken = false;             // true: kaputt gefunden, startet mit wear (Reparatur im Lager)
    float wear = kNormalFoundWear;   // Abnutzung 0 (neu) bis 1 (kaputt), wie in WearLogic.h
};

// Ergebnis beim Öffnen eines Funds
struct FindResult {
    bool firstTime = false;          // true: das Team öffnet den Fund zum ersten Mal und bekommt den Inhalt
    std::vector<FoundItem> items;    // Inhalt in CSV-Reihenfolge (Inhalt1, 2, 3), leer wenn schon geöffnet
    std::string textKey;             // Tagebuchseite oder Notiz (Key in Strings_DE.csv), leer wenn keine
};

// ---- Schnittstelle ---------------------------------------------------------

// Öffnet einen Fund für das Team.
//  - Steht find.name schon in openedByTeam: firstTime false, keine Items, textKey leer (der Fund ist leer).
//  - Sonst: firstTime true, textKey = find.textKey (auch wenn leer), Items in CSV-Reihenfolge (Inhalt1, 2, 3).
//    Inhalte mit leerem Namen oder einer Menge unter kMinFoundAmount (0, negativ) fallen weg. Gleiche Items in zwei
//    Spalten bleiben zwei Einträge (nichts wird zusammengezählt).
//  - Kaputt (find.broken): jedes Item sucht seine Zeile in wearRows, zuerst mit genau gleichem Namen (Steigeisen,
//    Messer, Seil), sonst die Zeile kWeaponWearRowName ("Waffe"), wenn das Item in weaponNames steht (Namen aus
//    DT_Waffen.csv). Mit Zeile: broken true, wear = BrokenFindWear(Zeile) (auf 0..1 begrenzt, NaN zählt als 0).
//    Ohne Zeile (Daunenjacke, Funkgeraet, Altmetall, oder Waffe ohne weaponNames bzw. ohne Zeile "Waffe"): normal.
//    Bei mehreren Zeilen mit gleichem Namen gilt die erste.
//  - Nicht kaputter Fund: alle Items normal (broken false, wear kNormalFoundWear = 0).
//  - Leerer find.name: der Fund gilt als ungültig, liefert nie etwas (firstTime false, keine Items, textKey leer),
//    damit ein Fund ohne Namen nicht beliebig oft geplündert werden kann (MarkFindOpened kann ihn nicht merken).
// Alle Namen werden genau verglichen (Gross-/Kleinschreibung und Leerzeichen zählen). openedByTeam bleibt
// unverändert: danach MarkFindOpened aufrufen und die Items nur verteilen, wenn es true liefert (siehe Ablauf oben).
FindResult OpenFind(const FindRow& find, const std::set<std::string>& openedByTeam,
                    const std::vector<WearRow>& wearRows, const std::vector<std::string>& weaponNames = {});

// Merkt sich, dass das Team den Fund geöffnet hat (trägt find.name in openedByTeam ein).
// Liefert true, wenn der Fund neu eingetragen wurde, false, wenn er schon drin war oder find.name leer ist
// (dann bleibt openedByTeam unverändert). So kann der Server zwei gleichzeitige Öffnungen auseinanderhalten: nur die
// Öffnung, für die MarkFindOpened true liefert, verteilt die Beute aus OpenFind (siehe Ablauf oben).
bool MarkFindOpened(std::set<std::string>& openedByTeam, const FindRow& find);

// Hat das Team den Fund schon geöffnet (find.name steht in openedByTeam)? Leerer find.name: false
// (ein Fund ohne Namen lässt sich aber auch nicht öffnen, siehe OpenFind).
bool IsFindOpened(const std::set<std::string>& openedByTeam, const FindRow& find);

// Riskanter Fund (Spalte Riskant): abseits der Route, bessere Beute. Gibt find.risky zurück.
bool IsRiskyFind(const FindRow& find);

// Namen der Inhalte eines Funds in CSV-Reihenfolge (Inhalt1, 2, 3), mit denselben Regeln wie OpenFind beim ersten
// Mal: leere Namen und Mengen unter kMinFoundAmount fallen weg, gleiche Namen bleiben doppelt. Für Prüfungen der
// Tabelle (z.B. jedes Item steht in DT_Items.csv oder DT_Waffen.csv). Leerer Fund: leere Liste.
std::vector<std::string> FindItemNames(const FindRow& find);
