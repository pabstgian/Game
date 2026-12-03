// CampLogic.h
// SEILSCHAFT: Biwakschachteln und Lager-Kiste (Schritte 6.3 und 11).
// Biwakschachteln sind alte Blechunterkünfte zwischen den Lagern. Einmal pro Lauf kann das Team in jeder Schachtel
// rasten: das füllt die Ausdauer auf und wärmt, speichert aber nicht (Speichern und Respawn gibt es nur in den Lagern).
// Die Lager-Kiste ist eine gemeinsame, knappe Kiste in jedem Lager, aus der das Team aufteilt. Was ein Spieler
// hineinlegt, bleibt in diesem Lager.
// Reines C++17 ohne Unreal-Abhängigkeit. Ohne Zustand, ausser MarkShelterUsed, TakeFromCrate und PutIntoCrate: sie
// ändern das übergebene Set bzw. Kiste und Inventar (wie Craft in Kollege/Aufgaben_4/Herstellen/CraftingLogic.h).
//
// So hält das Spiel den Zustand (alles in Unreal, z.B. im GameState):
//   - std::set<std::string> der Schachteln, in denen das Team schon gerastet hat. Ein neuer Lauf beginnt mit einem
//     leeren Set, ein Respawn leert es nicht ("einmal pro Lauf").
//   - std::map<int, ItemCounts> mit einer Kiste pro Lager, zu Beginn des Laufs aus InitialCampCrates. Nehmen und
//     Hineinlegen arbeiten immer auf der Kiste des Lagers, in dem der Spieler steht.
//
// Kisten-Inhalt: Vorbereitung/Werte/DT_Lagerkiste.csv (eine Zeile pro Lager, Werte auf Normal), gelesen mit
// ParseCrateRow aus Kollege/Seil_Haken/CsvRows.h. Die Spaltennamen (csv_columns::kPitons usw.) sind die Item-Namen
// aus DT_Items.csv und damit die Schlüssel in ItemCounts. Schwierigkeit mit ScaledCratePitons und
// ScaledCrateSupplies aus Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h. Die Spielerzahl ändert den Inhalt
// (noch) nicht. Inventarplätze und Gewicht prüft Kollege/Aufgaben_2/Inventar/InventoryLogic.h, nicht diese Datei.
// Die Thermoskanne im Lager wieder füllen (3 Portionen) gehört zum GitHub-Auftrag (Kollege/Claude_1), nicht hierher.
#pragma once

#include "../../Aufgaben_3/Kaelte/ColdLogic.h"
#include "../../Aufgaben_4/Herstellen/CraftingLogic.h"
#include "../../Seil_Haken/CsvRows.h"
#include "../../Seil_Haken/PitonLogic.h"

#include <limits>
#include <map>
#include <set>
#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

// Rasten in der Biwakschachtel: einmal pro Schachtel und Team
constexpr float kShelterRestDurationS = 30.0f;   // so lange dauert die Rast in Sekunden (den Timer führt das Spiel)
constexpr float kShelterRestStamina = 100.0f;    // Ausdauer nach der Rast (voll)
constexpr float kShelterRestWarmth = 50.0f;      // Körperwärme nach der Rast: plus so viel, höchstens kMaxWarmth (ColdLogic)

// Schutzgrenzen der Lager-Kiste gegen unsinnige Tabellenwerte (keine Spielwerte, die Tabelle liegt weit darunter).
// Ohne sie könnte das Skalieren in ScaledCratePitons über den int-Bereich laufen (undefiniertes Verhalten).
constexpr int kMaxCrateItemCount = 9999;   // höchstens so viele Stück eines Items pro Zeile in DT_Lagerkiste.csv
constexpr float kMaxCrateFactor = 100.0f;  // höchster Faktor HakenInKiste bzw. VorraeteInKiste (auch für +unendlich)

static_assert(kShelterRestDurationS > 0.0f, "Biwakschachtel: die Rast muss eine Dauer haben");
static_assert(kShelterRestWarmth > 0.0f && kShelterRestWarmth <= kMaxWarmth,
              "Biwakschachtel: die Rast wärmt, aber höchstens bis zur vollen Körperwärme");
static_assert(kMaxPitonsPerPerson > 0, "Lager-Kiste: jeder Spieler muss Haken tragen können");
static_assert(static_cast<double>(kMaxCrateItemCount) * static_cast<double>(kMaxCrateFactor) <
                  static_cast<double>(std::numeric_limits<int>::max()),
              "Lager-Kiste: Schutzgrenzen müssen im int-Bereich bleiben");

// ---- Typen -----------------------------------------------------------------

// Ergebnis einer Rast in der Biwakschachtel
struct RestResult {
    float stamina;   // Ausdauer nach der Rast (immer kShelterRestStamina)
    float warmth;    // Körperwärme nach der Rast, 0..kMaxWarmth
};

// ItemCounts (Item-Name -> Anzahl) ist in Kollege/Aufgaben_4/Herstellen/CraftingLogic.h definiert.
// Eine Lager-Kiste ist ein ItemCounts, ebenso das Inventar eines Spielers.

// ---- Schnittstelle: Biwakschachtel -----------------------------------------

// Darf das Team in dieser Schachtel rasten? true, wenn shelterId nicht leer ist und noch nicht in usedByTeam steht.
// Die Id wird genau verglichen (gross/klein zählt, keine Leerzeichen entfernt). Leere Id: false.
bool CanRestInShelter(const std::string& shelterId, const std::set<std::string>& usedByTeam);

// Merkt sich, dass das Team in dieser Schachtel gerastet hat. true, wenn die Id neu eingetragen wurde.
// false und nichts verändert bei leerer Id oder wenn die Schachtel schon benutzt ist.
// Damit geht Prüfen und Eintragen in einem Schritt: if (MarkShelterUsed(used, id)) { Rast starten }.
bool MarkShelterUsed(std::set<std::string>& usedByTeam, const std::string& shelterId);

// Wirkung einer Rast (nach kShelterRestDurationS Sekunden): Ausdauer kShelterRestStamina (100), Körperwärme
// warmth + kShelterRestWarmth (50), höchstens kMaxWarmth (100). Beispiele: 40 -> 90, 70 -> 100.
// Negative Wärme, NaN und -unendlich zählen als 0 (-> 50). Über 100 und +unendlich ergeben 100.
// Speichert nicht (das Spiel speichert nur in den Lagern).
RestResult RestInShelter(float warmth);

// ---- Schnittstelle: Lager-Kiste --------------------------------------------

// Zeile für ein Lager (Spalte Lager, nicht die Position in der Liste). nullptr, wenn es keine gibt oder rows leer ist.
// Gibt es ein Lager mehrmals, zählt die erste Zeile. Der Zeiger zeigt in rows und gilt, solange rows unverändert lebt.
const CrateRow* CrateRowForCamp(const std::vector<CrateRow>& rows, int camp);

// Inhalt einer Kiste zu Beginn des Laufs: Haken mit ScaledCratePitons, Energieriegel, Verband, Kreide und
// FixseilRolle mit ScaledCrateSupplies (abgerundet, ab Grundzahl 1 mindestens 1). Schlüssel = Item-Namen aus
// DT_Items.csv (csv_columns::kPitons usw.). Einträge mit 0 fehlen (auch negative Grundzahlen ergeben 0).
// Beispiele: Lager 1 auf Expedition 9 Haken und 2 Energieriegel, auf Einsteiger 15 Haken.
// Schutz: Grundzahlen über kMaxCrateItemCount zählen als kMaxCrateItemCount, Faktoren über kMaxCrateFactor
// (auch +unendlich) als kMaxCrateFactor. Faktor NaN, 0 oder negativ: wie in ScaledCratePitons zählt er als 0, dann
// greift die Mindestens-1-Regel (1 Stück pro Item mit Grundzahl >= 1).
// Spielerzahl: keine Anpassung (noch nicht entschieden).
ItemCounts CrateContents(const CrateRow& row, const DifficultyRow& d);

// Alle Kisten zu Beginn des Laufs auf einmal: Lager-Nummer -> CrateContents. Jede Lager-Nummer aus rows bekommt
// einen Eintrag, auch wenn die Kiste leer startet (dann kann man trotzdem etwas hineinlegen). Doppelte Lager-Nummer:
// die erste Zeile zählt (wie CrateRowForCamp). rows leer: leere Map.
std::map<int, ItemCounts> InitialCampCrates(const std::vector<CrateRow>& rows, const DifficultyRow& d);

// So viele Stück von item darf ein Spieler jetzt höchstens aus der Kiste nehmen (für "Alle nehmen" und das Menü):
// so viele, wie in der Kiste sind, bei "Haken" (csv_columns::kPitons) aber höchstens bis kMaxPitonsPerPerson (8)
// im Inventar. 0 bei leerem item, wenn die Kiste keines hat oder der Spieler schon 8 oder mehr Haken trägt.
// Negative Anzahlen in Kiste oder Inventar zählen als 0 (wie CountOf). Nie mehr, als ins Inventar passt, ohne den
// int-Bereich zu verlassen.
int MaxTakeFromCrate(const ItemCounts& crate, const ItemCounts& inventory, const std::string& item);

// Nimmt amount Stück von item aus der Kiste ins Inventar. true, wenn es geklappt hat.
// false und nichts verändert, wenn amount <= 0, item leer, zu wenig in der Kiste, bei "Haken" danach mehr als
// kMaxPitonsPerPerson (8) im Inventar wären, oder crate und inventory dasselbe Objekt sind.
// Sonst (crate und inventory verschieden) genau dann true, wenn 1 <= amount <= MaxTakeFromCrate(...).
// Einträge, die auf 0 fallen, werden aus der Kiste entfernt (wie Craft). Ein negativer Eintrag im Inventar zählt
// als 0 und wird überschrieben.
bool TakeFromCrate(ItemCounts& crate, ItemCounts& inventory, const std::string& item, int amount);

// Legt amount Stück von item aus dem Inventar in die Kiste. true, wenn es geklappt hat.
// false und nichts verändert, wenn amount <= 0, item leer, zu wenig im Inventar, die Anzahl in der Kiste über den
// int-Bereich steigen würde, oder crate und inventory dasselbe Objekt sind. Die Kiste hat keine Obergrenze (auch
// nicht für Haken). Einträge, die auf 0 fallen, werden aus dem Inventar entfernt.
// Hineinlegen und wieder nehmen ergibt denselben Stand von Kiste und Inventar (ausser bei Haken, wenn der Spieler
// vorher schon mehr als kMaxPitonsPerPerson trug: dann scheitert das Zurücknehmen an der Haken-Grenze).
bool PutIntoCrate(ItemCounts& crate, ItemCounts& inventory, const std::string& item, int amount);
