// WeaponLogic.h
// SEILSCHAFT: Waffen-Logik für Schritt 5.1 und 5.2 (Schiessen, Nachladen, Atem anhalten)
// und die Schwelle für die Ladehemmung (Schritt 8.12).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Die Werte jeder Waffe kommen aus Vorbereitung/Werte/DT_Waffen.csv und werden mit
// ParseWeaponRow aus Kollege/Seil_Haken/CsvRows.h gelesen. Hier wird nichts davon wiederholt.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

// Die Übergabe nennt die Struktur WeaponSpec. Es ist dieselbe wie WeaponRow aus CsvRows.h.
// Feldnamen: hands (Haende), staminaPerShot (AusdauerProSchuss),
// reloadOnlyWhenSecured (NachladenNurGesichert), usableOnlyWhenSecured (NurGesichertBenutzbar).
using WeaponSpec = WeaponRow;

// ---- Einstellbare Werte ----------------------------------------------------

// Atem anhalten beim Scharfschützengewehr (Werte/README.md):
// 8 Ausdauer pro Sekunde, höchstens 4 Sekunden.
constexpr float kBreathHoldCostPerSec = 8.0f;
constexpr float kBreathHoldMaxSec = 4.0f;

// Ab so vielen Händen gilt eine Waffe als zweihändig (Werte/README.md: "Haende = 2").
constexpr int kTwoHanded = 2;

// Nachladen an der Wand (ungesichert) dauert 1.5-mal so lang wie gesichert (Entscheidung von Gian).
constexpr float kHangingReloadFactor = 1.5f;

// Abnutzung von 0 (neu) bis 1 (kaputt). Ab diesem Wert klemmt die Waffe (Schritt 8.12).
constexpr float kJamThreshold = 0.8f;

// ---- Schnittstelle ---------------------------------------------------------

// Ausdauer, die das Atem-Anhalten für eine Dauer kostet (Dauer wird auf das Maximum begrenzt).
// Negative Dauer (und NaN) kostet nichts.
float BreathHoldCost(float seconds);

// Darf man schiessen?
// Regeln:
//  - Magazin nicht leer (ammo > 0)
//  - Zweihändig (hands >= kTwoHanded) nur, wenn gesichert oder auf Vorsprung (secured == true).
//    Dasselbe gilt, wenn in der CSV NurGesichertBenutzbar = true steht. Heute ist das genau bei
//    den zweihändigen Waffen so, ein Test prüft das.
//  - genug Ausdauer für einen Schuss (stamina >= w.staminaPerShot)
// Das Messer (Magazin 0) ist eine Nahkampfwaffe und wird hier nicht abgedeckt: CanFire ist dort immer false.
bool CanFire(const WeaponSpec& w, float stamina, bool secured, int ammo);

// Darf man nachladen?
// Regel: Wenn reloadOnlyWhenSecured (NachladenNurGesichert), dann nur gesichert. Sonst immer.
bool CanReload(const WeaponSpec& w, bool secured);

// Wie lange dauert das Nachladen in Sekunden?
// Gesichert: die Nachladezeit aus der CSV. Ungesichert (hängend an der Wand): 1.5-mal so lang.
// Gilt nur für Waffen, die ungesichert nachladen dürfen (siehe CanReload). Bei Waffen, die nur
// gesichert nachladen, ist der Wert für ungesichert nur rechnerisch.
float ReloadTime(const WeaponSpec& w, bool secured);

// Ist die Waffe so abgenutzt, dass Ladehemmungen möglich sind? (Schritt 8.12)
// Ob ein einzelner Schuss klemmt, entscheidet WeaponJamChance in Kollege/Aufgaben_4/Abnutzung/WearLogic.h.
// Hier nur die Schwelle: wear von 0 (neu) bis 1 (kaputt). Ab jamThreshold (0.8) klemmt sie.
bool IsJammed(float wear, float jamThreshold = kJamThreshold);
