// FixedRopeLogic.h
// SEILSCHAFT: Fixseil und Steigklemme (Schritt 6.4). Fixseil-Rollen an der Wand verankern, aneinanderhängen und
// mit der Steigklemme schnell hochsteigen. Ziel: Ein Abgestürzter ist in unter 1 Minute zurück beim Team.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Item: FixseilRolle in Vorbereitung/Werte/DT_Items.csv. Ausdauer: Zeile Steigklemme in DT_Ausdauer.csv
// (StaminaRow aus Kollege/Seil_Haken/CsvRows.h).
#pragma once

#include "../../Seil_Haken/CsvRows.h"

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

constexpr float kFixedRopeRollLengthM = 50.0f;   // eine Fixseil-Rolle (= Wert von FixseilRolle in DT_Items.csv, ein Test prüft das)
constexpr int kFixedRopeAnchorPitons = 1;         // Verankern verbraucht so viele Haken
constexpr float kClimbSpeedMps = 0.5f;            // normales Klettern
constexpr float kAscenderSpeedFactor = 5.0f;      // Steigklemme: fünfmal so schnell wie Klettern (2.5 m/s)
constexpr float kBackToTeamLimitS = 60.0f;        // Ziel: in unter 1 Minute zurück

static_assert(kClimbSpeedMps > 0.0f && kAscenderSpeedFactor > 0.0f, "Fixseil: Tempo muss positiv sein");

// ---- Schnittstelle ---------------------------------------------------------

// Darf man ein Fixseil verankern? Nur gesichert oder auf einem Vorsprung (secured = gesichert ODER Vorsprung,
// das entscheidet das Spiel) und mit mindestens 1 Haken. Der Haken wird dabei verbraucht (zieht das Spiel ab).
bool CanAnchorFixedRope(bool secured, int pitonsHeld);

// Tempo mit der Steigklemme in m/s: kClimbSpeedMps × kAscenderSpeedFactor = 2.5
float AscenderSpeed();

// Zeit am Fixseil mit Steigklemme in Sekunden: distanceM / 2.5 (60 m → 24 s). Negativ und NaN: 0.
float AscenderTime(float distanceM);

// Ausdauer für distanceM mit der Steigklemme: AscenderTime × VerbrauchProSekunde der Zeile Steigklemme
// (1.0 → 60 m kosten 24 Ausdauer). Ein negativer Verbrauch zählt als 0.
float AscenderStaminaCost(float distanceM, const StaminaRow& ascenderRow);

// Gesamtlänge von aneinandergehängten Fixseilen: rolls × 50 m. Negative Werte: 0.
float FixedRopeLength(int rolls);

// So viele Rollen braucht man für distanceM (aufgerundet, 120 m → 3). Negativ und NaN: 0.
int FixedRopeRollsNeeded(float distanceM);

// Ist ein Abgestürzter mit der Steigklemme in unter 1 Minute zurück? AscenderTime(distanceM) < 60 s.
// 60 m → 24 s → true, 120 m → 48 s → true, 150 m → 60 s → false.
bool BackWithinAMinute(float distanceM);
