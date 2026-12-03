// RopeLogic.h
// SEILSCHAFT: Seil-Logik für Schritt 3.2 (Abstandsregel) und 3.3 (Festkrallen).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Einheiten: Längen in Metern, Zeiten in Sekunden, Ausdauer 0..100.
// Achtung: Unreal rechnet in Zentimetern. Entweder Positionen durch 100 teilen
// oder maxLength in Zentimetern übergeben (z.B. 1000.0f). Die Rechnung selbst
// funktioniert in jeder Einheit, solange Positionen und maxLength gleich sind.
#pragma once

// Einfacher 3D-Vektor als Ersatz für FVector.
struct Vec3 { float x, y, z; };

// ---- Einstellbare Werte ----------------------------------------------------

// Abstand, den das Seil höchstens erlaubt (in Metern, Schritt 3.2).
constexpr float kMaxRopeLength = 10.0f;

// Standard-Zugstärke der Korrektur (0 = gar nicht, 1 = sofort auf die Grenze).
constexpr float kDefaultRopeStiffness = 0.5f;

// Festkrallen: Ausdauerverbrauch pro Sekunde (DT_Ausdauer.csv, Zeile "Festkrallen").
// Mit 100 Ausdauer hält man damit etwa 6 Sekunden.
constexpr float kClingCostPerSec = 16.7f;

// Festkrallen geht nur, solange die Ausdauer über diesem Wert liegt.
constexpr float kMinStaminaToCling = 0.0f;

// Unter diesem Abstand gibt es keine sinnvolle Richtung (verhindert Division durch 0).
constexpr float kRopeDistanceEpsilon = 1e-6f;

// ---- Schnittstelle ---------------------------------------------------------

// Gibt die Korrektur für Spieler B zurück, damit der Abstand zu A höchstens maxLength beträgt.
// Liefert (0,0,0), wenn der Abstand im Rahmen ist.
// stiffness 0..1: wie stark gezogen wird (0 = gar nicht, 1 = sofort auf die Grenze).
// Werte ausserhalb 0..1 werden auf 0..1 begrenzt, ein negatives maxLength gilt als 0.
// Anwendung: neuePosB = posB + Korrektur. Die Korrektur zeigt immer von B zu A hin.
Vec3 ComputeRopeCorrection(Vec3 posA, Vec3 posB,
                           float maxLength = kMaxRopeLength,
                           float stiffness = kDefaultRopeStiffness);

// Festkrallen (Schritt 3.3): Ausdauer sinkt pro Sekunde um clingCostPerSec.
// Gibt die neue Ausdauer zurück, nie unter 0.
// Negative dt oder Kosten zählen als 0, Festkrallen erhöht die Ausdauer also nie.
float StaminaAfterCling(float stamina, float dt, float clingCostPerSec = kClingCostPerSec);

// Kann man sich noch festkrallen? (Ausdauer über kMinStaminaToCling, also über 0)
bool CanKeepClinging(float stamina);
