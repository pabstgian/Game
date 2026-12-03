// TransferLogic.h
// SEILSCHAFT: Items weitergeben (Schritt 8.11). Am Seil hoch- oder herunterlassen (sicher, langsam)
// oder zuwerfen (schnell, wer nicht fängt, verliert das Item in die Tiefe).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Ob gefangen wird, entscheidet Roll(CatchChance(...), random01) aus Abnutzung/WearLogic.h.
#pragma once

// ---- Einstellbare Werte (Startwerte) ----------------------------------------

constexpr float kRopeTransferSpeedMps = 0.5f;   // am Seil: Meter pro Sekunde
constexpr float kMaxThrowDistanceM = 10.0f;     // weiter kann man nicht werfen (Chance 0)

// Fang-Chance nach Entfernung: kCatchChanceNear bis kSureCatchDistanceM, dann linear bis kCatchChanceFar
// bei kMaxThrowDistanceM
constexpr float kSureCatchDistanceM = 2.0f;
constexpr float kCatchChanceNear = 0.95f;
constexpr float kCatchChanceFar = 0.30f;

// Faktoren auf die Fang-Chance
constexpr float kBothHandsCatchFactor = 1.0f;   // gesichert oder auf Vorsprung
constexpr float kOneHandCatchFactor = 0.7f;     // hängt, eine Hand frei
constexpr float kNoHandCatchFactor = 0.0f;      // krallt sich fest
constexpr float kThrowUpCatchFactor = 0.8f;     // Fänger höher als Werfer
constexpr float kStormCatchFactor = 0.7f;
constexpr float kThrowFromHangingFactor = 0.8f; // Werfer hängt an der Wand: Wurf ungenauer

static_assert(kSureCatchDistanceM < kMaxThrowDistanceM, "Weitergeben: sichere Fang-Distanz muss unter der Wurfweite liegen");

// ---- Typen -----------------------------------------------------------------

enum class Hands { BothFree, OneFree, NoneFree };

// ---- Schnittstelle ---------------------------------------------------------

// Am Seil weitergeben: nur zwischen Spielern am selben Seil, und der Sender muss gesichert sein oder auf einem
// Vorsprung stehen (senderSecured = gesichert ODER auf Vorsprung, das entscheidet das Spiel).
bool CanSendOnRope(bool sameRope, bool senderSecured);

// Dauer am Seil in Sekunden: Abstand / kRopeTransferSpeedMps (10 m → 20 s). Kommt immer an.
// Negative Abstände und NaN zählen als 0.
float RopeTransferTime(float distanceM);

// Fang-Chance 0..1 beim Zuwerfen:
//   0.95 bis 2 m, dann linear bis 0.30 bei 10 m, über 10 m: 0
//   mal Hände (beide 1.0, eine 0.7, keine 0), mal 0.8 nach oben, mal 0.7 im Sturm
//   mal 0.8, wenn der Werfer hängt (Werfen aus dem Hängen ist erlaubt, aber ungenauer)
// Fangen geht nur mit der Taste E: catchPressed = false gibt immer 0 (das Item fällt).
// Negative Abstände zählen als 0, NaN gibt 0. Unbekannter Hands-Wert: 0.
float CatchChance(float distanceM, bool throwingUp, Hands receiverHands, bool storm,
                  bool throwerHanging = false, bool catchPressed = true);
