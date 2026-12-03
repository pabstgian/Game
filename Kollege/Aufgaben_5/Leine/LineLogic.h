// LineLogic.h
// SEILSCHAFT: Harpunen-Leine (Schritt 8.6) und Enterhaken (Schritt 8.7).
// Zwei Schüsse spannen eine Leine von höchstens 30 m, nur in Fels. Sie trägt höchstens 2 Spieler.
// Nutzen: Seilrutsche (abwärts, Hände belegt), Quergang (hangeln), Brücke, Pendelpunkt.
// Bolzen sind knapp und lassen sich zurückholen. Der Enterhaken zieht einen zu einem Vorsprung hoch.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Die Reichweite der Harpune steht auch in DT_Waffen.csv (Spalte Reichweite, 30). Ein Test prüft,
// dass sie gleich kMaxLineLengthM ist.
#pragma once

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

// Leine
constexpr float kMaxLineLengthM = 30.0f;
constexpr int kMaxPlayersOnLine = 2;          // bei 3 reisst sie
constexpr int kBoltsPerLine = 2;              // zwei Schüsse (mit eigenem Haken als erstem Anker: 1)

// Nutzung nach Gefälle (positiv = abwärts)
constexpr float kZiplineMinSlopeDeg = 10.0f;     // mehr als 10° abwärts: Seilrutsche
constexpr float kTraverseMaxSlopeDeg = 10.0f;    // −10° bis +10°: Quergang, steiler aufwärts: nicht nutzbar
constexpr float kZiplineSpeedMps = 6.0f;
constexpr float kZiplineStaminaPerSec = 0.0f;
constexpr float kTraverseSpeedMps = 1.0f;
constexpr float kTraverseStaminaPerSec = 2.0f;   // = Zeile Quergang in DT_Ausdauer.csv (ein Test prüft das)

// Schiessen auf der Leine. Rutsche: Hände belegt (Übergabe). Quergang: nein, hangeln braucht beide Hände (bestätigt).
constexpr bool kCanShootOnZipline = false;
constexpr bool kCanShootOnTraverse = false;

// LineTravelTime für eine nicht nutzbare Leine
constexpr float kLineNotUsable = -1.0f;

// Bolzen
constexpr int kMaxBoltsHeld = 6;
constexpr float kBoltRetrieveRangeM = 2.0f;

// Enterhaken
constexpr float kGrappleRangeM = 15.0f;
constexpr float kGrappleSpeedMps = 4.0f;
constexpr float kGrappleStaminaCost = 5.0f;   // einmalig, = Zeile Enterhaken in DT_Ausdauer.csv (ein Test prüft das)

static_assert(kZiplineSpeedMps > 0.0f && kTraverseSpeedMps > 0.0f && kGrappleSpeedMps > 0.0f,
              "Leine: Tempo muss positiv sein");

// ---- Typen -----------------------------------------------------------------

enum class LineUse { Zipline, Traverse, Unusable };

// ---- Schnittstelle ---------------------------------------------------------

// Lässt sich eine Leine spannen? 0 < distanceM <= 30 und beide Anker in Fels (im Eis braucht es eine Eisspitze,
// die gibt es noch nicht). NaN: false.
bool CanSpanLine(float distanceM, bool anchorAIsRock, bool anchorBIsRock);

// Genug Bolzen für eine Leine? 2, oder 1, wenn der erste Anker ein eigener Haken ist.
bool HasBoltsForLine(int boltsHeld, bool ownPitonAsFirstAnchor = false);

// Hält die Leine? Höchstens 2 Spieler, bei 3 reisst sie. Negative Werte zählen als 0.
bool LineHolds(int playersOnLine);

// Nutzung nach Gefälle in Grad, positiv = abwärts (vom Startpunkt aus gesehen):
// mehr als 10° abwärts: Seilrutsche, −10° bis +10° (Grenzen eingeschlossen): Quergang, steiler aufwärts: nicht nutzbar.
// NaN: nicht nutzbar.
LineUse ClassifyLine(float slopeDegrees);

// Dauer auf der Leine in Sekunden: Rutsche 6 m/s (30 m → 5 s), Quergang 1 m/s (30 m → 30 s).
// Nicht nutzbar: kLineNotUsable (−1). Negative Längen und NaN zählen als 0.
float LineTravelTime(float lengthM, LineUse use);

// Ausdauer pro Sekunde auf der Leine: Rutsche 0, Quergang 2, nicht nutzbar 0
float LineStaminaPerSecond(LineUse use);

// Ausdauer für die ganze Strecke: LineTravelTime × LineStaminaPerSecond (Quergang 30 m → 60). Nicht nutzbar: 0.
float LineStaminaCost(float lengthM, LineUse use);

// Kann man auf der Leine schiessen? Rutsche nein (Hände belegt), Quergang nach kCanShootOnTraverse.
bool CanShootOnLine(LineUse use);

// Bolzen zurückholen: höchstens 2 m entfernt und weniger als 6 im Vorrat. Negativer Vorrat und NaN: false.
bool CanRetrieveBolt(float distanceM, int boltsHeld);

// Enterhaken: 0 < distanceM <= 15 und das Ziel ist ein Vorsprung. NaN: false.
bool CanGrapple(float distanceM, bool targetIsLedge);

// Dauer des Zugs in Sekunden: distanceM / 4 (15 m → 3.75 s). Negativ und NaN: 0.
float GrappleTime(float distanceM);

// Ausdauer für einen Enterhaken-Zug: einmalig 5
float GrappleStaminaCost();
