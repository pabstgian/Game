// WearLogic.h
// SEILSCHAFT: Abnutzung und Reparatur (Schritt 8.12). Steigeisen, Messer, Seil und Waffen nutzen sich ab,
// sichtbar am Gegenstand, ohne Balken. Reparatur nur im Lager. Kaputte Funde starten abgenutzt.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Die Werte stehen in Vorbereitung/Werte/DT_Abnutzung.csv (eine Zeile pro Gegenstand) und werden mit
// ParseWearRow aus Kollege/Seil_Haken/CsvRows.h gelesen. WearRow ist dort definiert.
// Abnutzung geht von 0 (neu) bis 1 (kaputt).
//
// Waffe: Ab 0.8 (IsJammed aus Kollege/Aufgaben_2/Waffen/WeaponLogic.h) sind Ladehemmungen möglich.
// Ob ein Schuss klemmt, entscheidet Roll(WeaponJamChance(...), random01): Chance steigt bis 100 % bei 1.0.
// Die Zeile Waffe in DT_Abnutzung.csv liefert die Abnutzung pro Schuss und den Startwert für kaputte Funde.
// Ein Test prüft, dass WirkungAb der Waffe gleich kJamThreshold ist.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

// ---- Einstellbare Werte ----------------------------------------------------

constexpr float kNewWear = 0.0f;       // neu bzw. frisch repariert
constexpr float kBrokenWear = 1.0f;    // ganz abgenutzt, mehr geht nicht

// Messer ohne Abnutzung: Kapp-Zeit unverändert
constexpr float kNoFactor = 1.0f;

// ---- Schnittstelle ---------------------------------------------------------

// Abnutzung nach uses Gebrauch (z.B. Tritte auf Eis): wear + uses * AbnutzungProGebrauch, nie über 1.0.
// Negative uses zählen als 0. Das Ergebnis liegt immer zwischen 0 und 1 (NaN zählt als 0).
float WearAfterUse(float wear, const WearRow& row, int uses = 1);

// Wie weit die Wirkung schon ist: 0 bis WirkungAb, dann linear bis 1 bei Abnutzung 1.0.
// Grundlage der drei Funktionen darunter.
float WearEffectShare(float wear, const WearRow& row);

// Steigeisen: Rutsch-Chance pro Tritt auf Eis. 0 bis WirkungAb (0.5), dann linear bis WirkungMax (15 %).
float CramponSlipChance(float wear, const WearRow& row);

// Messer: Faktor für die Kapp-Zeit. 1.0 bei neu, linear bis 1 + WirkungMax (3-mal so lang) bei 1.0.
float KnifeCutTimeFactor(float wear, const WearRow& row);

// Seil: Reiss-Chance bei einem harten Sturz. 0 bis WirkungAb (0.6), dann linear bis WirkungMax (50 %).
float RopeBreakChance(float wear, const WearRow& row);

// Waffe: Chance pro Schuss, dass sie klemmt. 0 bis WirkungAb (0.8), dann linear bis WirkungMax (100 %).
float WeaponJamChance(float wear, const WearRow& row);

// Reparatur: nur im Lager. Setzt die Abnutzung auf 0. Ausserhalb des Lagers bleibt sie gleich
// (auf 0..1 begrenzt).
float Repair(float wear, bool inCamp);

// Startwert für einen kaputten Fund (KaputterFundStart, auf 0..1 begrenzt)
float BrokenFindWear(const WearRow& row);

// Zufall von aussen, damit testbar: true, wenn random01 < chance.
// random01 kommt in Unreal z.B. aus FMath::FRand() (0 bis unter 1). Chance 0 trifft nie, NaN nie.
bool Roll(float chance, float random01);
