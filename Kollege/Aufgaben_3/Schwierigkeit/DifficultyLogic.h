// DifficultyLogic.h
// SEILSCHAFT: Schwierigkeitsstufen und Anpassung an die Spielerzahl (Schritte 9.1 und 15.2).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Die Faktoren stehen in Vorbereitung/Werte/DT_Schwierigkeit.csv und DT_Spielerzahl.csv und werden
// mit ParseDifficultyRow und ParsePlayerCountRow aus Kollege/Seil_Haken/CsvRows.h gelesen.
// DifficultyRow und PlayerCountRow sind dort definiert (Felder wie die CSV-Spalten).
#pragma once

#include "../../Seil_Haken/CsvRows.h"

#include <vector>

// ---- Einstellbare Werte ----------------------------------------------------

// Spielerzahl, für die es Zeilen in DT_Spielerzahl.csv gibt. Ausserhalb wird begrenzt.
constexpr int kMinPlayers = 1;
constexpr int kMaxPlayers = 4;

// Ein Gegner hört Lärm, wenn er näher ist als loudness01 * kMaxHearingRangeM.
constexpr float kMaxHearingRangeM = 40.0f;   // Startwert

// Ab einer Grundzahl von 1 bleibt nach dem Skalieren immer mindestens so viel übrig.
constexpr int kMinScaledCount = 1;

// Rechentoleranz beim Runden. Ohne sie würde z.B. 10 * 1.15 als 11.4999 gerechnet und abgerundet.
constexpr double kRoundingTolerance = 1e-4;

// Faktor 1.0 = keine Änderung. Wird geliefert, wenn eine Spielerzahl in der Tabelle fehlt.
constexpr float kNeutralFactor = 1.0f;

// ---- Ausdauer --------------------------------------------------------------

// Verbrauch mal AusdauerVerbrauch.
// Achtung: In DT_Ausdauer.csv steht Erholung als negativer Verbrauch (z.B. Erholung_Vorsprung -10).
// Für diese Zeilen ScaledStaminaRecovery verwenden, sonst würde Expedition die Erholung beschleunigen.
float ScaledStaminaCost(float baseCost, const DifficultyRow& d);

// Erholung mal AusdauerErholung.
// Nicht für Items verwenden: Tee, Energieriegel usw. geben auf jeder Stufe gleich viel (Entscheidung von Gian).
float ScaledStaminaRecovery(float baseRecovery, const DifficultyRow& d);

// ---- Gegner ----------------------------------------------------------------

// Leben mal GegnerLeben (Schwierigkeit) mal GegnerLeben (Spielerzahl).
float ScaledEnemyHealth(float baseHealth, const DifficultyRow& d, const PlayerCountRow& p);

// Schaden mal GegnerSchaden (Schwierigkeit) mal GegnerSchaden (Spielerzahl).
float ScaledEnemyDamage(float baseDamage, const DifficultyRow& d, const PlayerCountRow& p);

// Anzahl mal GegnerAnzahl, kaufmännisch gerundet (x.5 wird aufgerundet).
// Mindestens 1, wenn baseCount >= 1. Bei baseCount <= 0 kommt 0 heraus.
int ScaledEnemyCount(int baseCount, const PlayerCountRow& p);

// ---- Lager-Kiste -----------------------------------------------------------

// Haken mal HakenInKiste, abgerundet. Mindestens 1, wenn basePitons >= 1. Bei <= 0 kommt 0 heraus.
int ScaledCratePitons(int basePitons, const DifficultyRow& d);

// Vorräte mal VorraeteInKiste, abgerundet. Mindestens 1, wenn baseSupplies >= 1. Bei <= 0 kommt 0 heraus.
int ScaledCrateSupplies(int baseSupplies, const DifficultyRow& d);

// ---- Wetter ----------------------------------------------------------------

// Sturmdauer mal SturmDauer (Übergabe 4, A2). Die Häufigkeit (SturmHaeufigkeit) steht ebenfalls in
// DifficultyRow, wie oft ein Sturm kommt, entscheidet Gian in Unreal.
float ScaledStormDuration(float baseSeconds, const DifficultyRow& d);

// ---- Lärm ------------------------------------------------------------------

// Was den Lärm macht. Bohrhaken und Schüsse locken auf allen Stufen (Spalte LaermBohrhakenSchuesse),
// Hammerschläge und Voice-Chat nur, wo LaermHammerStimme = true (Expedition). Übergabe 4, A1.
enum class NoiseSource { DrillPiton, Shot, Hammer, Voice };

// loudness01: 0 = leise, 1 = sehr laut (Schuss, Bohrhaken, Schreien ins Mikrofon). Wird auf 0..1 begrenzt.
// Ein Gegner hört den Lärm, wenn die Quelle auf dieser Stufe lockt und er näher ist als
// loudness01 * kMaxHearingRangeM (genau auf der Grenze: nein). Unbekannte Quelle: false.
bool NoiseAttractsEnemy(float loudness01, float distanceM, NoiseSource source, const DifficultyRow& d);

// ---- Spielerzahl -----------------------------------------------------------

// Zeile für eine Spielerzahl holen (1 bis 4; ausserhalb wird auf 1 bzw. 4 begrenzt).
// Gesucht wird über die Spalte Spieler, nicht über die Position in der Liste.
// Fehlt die Zeile (oder ist die Liste leer), kommt eine neutrale Zeile mit lauter 1.0 zurück.
const PlayerCountRow& RowForPlayers(const std::vector<PlayerCountRow>& rows, int players);
