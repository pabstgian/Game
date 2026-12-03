// PitonLogic.h
// SEILSCHAFT: Haken-Logik für Schritt 4.1 (Vorrat) und 4.4 (Haltbarkeit, Warnung, Ausschlagen).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
#pragma once

// ---- Einstellbare Werte ----------------------------------------------------

constexpr int kMaxPitonsPerPerson = 8;   // Vorrat (Schritt 4.1)
constexpr int kMinFalls = 1;             // Haltbarkeit: 1 bis 3 Stürze (Schritt 4.4)
constexpr int kMaxFalls = 3;

// Ab dieser Rest-Haltbarkeit ist der Haken verbogen und warnt (Funken, bröckelnder Fels).
constexpr int kWarningFallsLeft = 1;

// In brüchigem Fels hält ein Haken immer nur so viele Stürze (Übergabe 5, Teil A).
constexpr int kBrittleRockFalls = 1;

static_assert(kMinFalls >= 1 && kMinFalls <= kMaxFalls, "Haltbarkeit: kMinFalls muss zwischen 1 und kMaxFalls liegen");
static_assert(kBrittleRockFalls >= 1, "Haltbarkeit: auch in brüchigem Fels hält ein Haken mindestens 1 Sturz");

// ---- Typen -----------------------------------------------------------------

struct Piton {
    int fallsLeft;      // wie viele Stürze der Haken noch hält
    bool bent;          // sichtbar verbogen (Warnung)
};

// ---- Schnittstelle ---------------------------------------------------------

// Neuer Haken mit zufälliger Haltbarkeit zwischen kMinFalls und kMaxFalls.
// Zufall über einen übergebenen Wert (0..1), damit es testbar bleibt.
// Jede Haltbarkeit ist gleich wahrscheinlich: 0..1/3 -> 1, 1/3..2/3 -> 2, 2/3..1 -> 3.
// Werte ausserhalb 0..1 (und NaN) werden auf 0..1 begrenzt.
// brittleRock = true (brüchiger Fels): immer kBrittleRockFalls (1 Sturz), der Zufall zählt dann nicht.
// Ein neuer Haken ist nie verbogen (bent = false), auch wenn er nur 1 Sturz hält.
Piton NewPiton(float randomValue01, bool brittleRock = false);

// Ein Sturz, der über den Haken aufgefangen wird.
// Reduziert fallsLeft um 1 (nie unter 0). Bei 1 verbiegt sich der Haken (bent = true).
// Bei 0 reisst er (siehe PitonBroke). Ein verbogener Haken bleibt verbogen.
Piton ApplyFall(Piton p);

// Hat der Haken keine Haltbarkeit mehr? (Haken reisst)
bool PitonBroke(const Piton& p);

// Fängt der Haken diesen Sturz noch auf? before = Haken VOR dem Sturz (vor ApplyFall).
// true bei before.fallsLeft >= 1. Auch der letzte Sturz, der ihn auf 0 bringt, wird noch gefangen,
// danach ist der Haken weg (PitonBroke). Bei 0 fängt er nichts mehr.
bool PitonHoldsFall(const Piton& before);

// Warnung vor dem Reissen (Schritt 4.4: verbiegen, Funken, bröckelnder Fels).
// true, wenn der Haken noch hält, aber verbogen ist oder nur noch kWarningFallsLeft Stürze hält.
// Ein gerissener Haken warnt nicht mehr (dann gilt PitonBroke).
bool PitonWarning(const Piton& p);

// Darf man einen Haken setzen? Nur mit mindestens 1 Haken im Vorrat (pitonsHeld > 0) und in Fels oder Riss.
// pitonsHeld = Haken im Inventar. Nach oben gibt es hier keine Grenze (geändert in Übergabe 5, Teil A).
bool CanPlacePiton(int pitonsHeld, bool onRockOrCrack);

// Darf man einen Haken einstecken (beim Ausschlagen)? Nur, wenn der Vorrat danach nicht über
// kMaxPitonsPerPerson liegt: pitonsHeld < kMaxPitonsPerPerson. Negative Werte sind ungültig und liefern false.
// Ausschlagen geht also nur mit CanRemovePiton(...) && CanTakePiton(...).
bool CanTakePiton(int pitonsHeld);

// Darf man einen Haken ausschlagen? (Schritt 4.4: nur der Letzte in der Seilschaft)
bool CanRemovePiton(bool isLastInRope);
