// RadioDirectorLogic.h
// SEILSCHAFT: Funk-Regie (Schritt 12.2): wann Elias funkt. An bestimmten Stellen (Auslöser in Unreal), beim Erreichen
// eines Lagers und manchmal zufällig. Seine Stimme kippt, je höher man ist (Funk-Höhe 1 bis 5).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: welche Sätze schon gespielt sind, merkt
// sich das Spiel (played) und gibt es mit.
//
// Die Keys stehen in Vorbereitung/Texte/Strings_DE.csv. Der Code kennt nur ihr Muster (FUNK_H2_01, FUNK_LAGER_03,
// FUNK_ZUFALL_OBEN_02), die Liste der Keys (allKeys) kommt aus der CSV bzw. der String Table in Unreal.
// Varianten und Drohungen (FUNK_H4_03_VARIANTE, FUNK_H4_03_DROHUNG_01) passen nicht ins Muster FUNK_H{n}_{Nummer}:
// Sie kommen nur, wenn Gian sie ausdrücklich mit ihrem Key auslöst.
#pragma once

#include <set>
#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 5, Höhen aus Berg_Plan.md) -----

constexpr int kFunkFirstStage = 1;
constexpr int kFunkLastStage = 5;

// Funk-Höhe 2 ab 2300 m (Höhle, Wolkendecke), 3 ab 2800 m, 4 ab 3400 m, 5 ab 4100 m, darunter 1
constexpr float kFunkStageFromM[kFunkLastStage - 1] = {2300.0f, 2800.0f, 3400.0f, 4100.0f};

// Lager 1 bis 4 haben je einen Satz
constexpr int kFunkFirstCamp = 1;
constexpr int kFunkLastCamp = 4;

// Zufallsfunk: frühestens 120 s nach dem letzten Funk, dann mit 10 % pro 10 s
constexpr float kRandomFunkMinPauseS = 120.0f;
constexpr float kRandomFunkChance = 0.10f;
constexpr float kRandomFunkIntervalS = 10.0f;

// Muster der Keys
constexpr const char* kTriggeredKeyPrefix = "FUNK_H";      // + Höhe + "_" + Nummer
constexpr const char* kCampKeyPrefix = "FUNK_LAGER_";      // + zweistellige Nummer des Lagers
constexpr const char* kRandomKeyPrefix = "FUNK_ZUFALL_";   // + Zone + "_" + Nummer
constexpr const char* kZoneLow = "UNTEN";                  // Funk-Höhe 1 bis 2
constexpr const char* kZoneMiddle = "MITTE";               // Funk-Höhe 3
constexpr const char* kZoneHigh = "OBEN";                  // Funk-Höhe 4 bis 5

// ---- Schnittstelle ---------------------------------------------------------

// Funk-Höhe 1 bis 5 nach Meereshöhe: unter 2300 → 1, bis unter 2800 → 2, bis unter 3400 → 3, bis unter 4100 → 4,
// ab 4100 → 5. NaN: 1.
int FunkStage(float altitudeM);

// Satz für einen Auslöser: der nächste noch nicht gespielte FUNK_H{stage}_{Nummer}, nach Nummer sortiert.
// Leer, wenn alle gespielt sind. Stufen ausserhalb 1..5 werden begrenzt.
std::string NextTriggeredLine(int stage, const std::set<std::string>& played, const std::vector<std::string>& allKeys);

// Satz beim Erreichen von Lager 1 bis 4: FUNK_LAGER_01 bis _04, jedes nur einmal (sonst leer).
// Lager ausserhalb 1..4: leer. Ist allKeys nicht leer, muss der Key darin stehen (sonst leer).
std::string CampLine(int camp, const std::set<std::string>& played, const std::vector<std::string>& allKeys = {});

// Ist ein Zufallsfunk fällig? Frühestens 120 s nach dem letzten Funk (egal welcher Art), dann mit 10 % pro 10 s:
// true, wenn random01 < Chance. Die Chance passt sich dem Abstand der Aufrufe an (checkIntervalS):
// 1 − 0.9^(checkIntervalS / 10). Ohne dritten Wert gilt 10 s, also genau 10 %. Für jeden Aufruf einen neuen Zufall.
bool RandomFunkDue(float secondsSinceLastFunk, float random01, float checkIntervalS = kRandomFunkIntervalS);

// Chance pro Aufruf bei diesem Abstand der Aufrufe: 1 − (1 − 0.1)^(checkIntervalS / 10). Negativ und NaN: 0.
float RandomFunkChance(float checkIntervalS);

// Zone für den Zufallsfunk: Höhe 1 bis 2 UNTEN, 3 MITTE, 4 bis 5 OBEN
std::string RandomZone(int stage);

// Zufälliger Satz der Zone: FUNK_ZUFALL_{Zone}_{Nummer}, nie lastKey. random01 wählt unter den übrigen
// (gleich wahrscheinlich, nach Nummer sortiert). Leer, wenn es keinen anderen gibt (z.B. MITTE hat nur einen Satz).
std::string RandomLine(int stage, const std::string& lastKey, const std::vector<std::string>& allKeys, float random01);
