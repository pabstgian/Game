// RopeOrderLogic.h
// SEILSCHAFT: Reihenfolge am Seil (Schritt 4.4). Wer ist Vorsteiger (der Höchste), wer ist der Letzte (der Tiefste)?
// Nur der Letzte in der Seilschaft darf Haken ausschlagen: CanRemovePiton(IsLastInRope(...)) aus
// Seil_Haken/PitonLogic.h, für den Vorrat zusätzlich CanTakePiton(...).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: das Spiel gibt jedes Mal die aktuellen
// Höhen mit.
//
// Eingabe: die Spieler EINER Seilschaft. Index i = Platz am Seil, heights[i] = Höhe von Spieler i, alive[i] = lebt.
// Die Einheit der Höhe ist egal (Meter oder Unreal-Zentimeter, z.B. die Z-Koordinate), es zählt nur der Vergleich.
// Ein Spieler zählt nur mit, wenn
//   - er in beiden Listen einen Eintrag hat (i < heights.size() und i < alive.size()); ungleich lange Listen sind
//     erlaubt, überzählige Einträge der längeren Liste zählen nicht,
//   - er lebt (alive[i] = true; tote Spieler zählen nicht, Übergabe 6),
//   - seine Höhe endlich ist. NaN und ±unendlich gelten als ungültige Messung, dieser Spieler zählt dann nicht
//     (Annahme: sonst wäre +unendlich immer Vorsteiger und −unendlich immer Letzter).
// Negative Höhen sind normale Höhen (unter dem Nullpunkt der Welt) und zählen. Indizes über dem grössten int zählen
// nie (nur der Vollständigkeit halber, so viele Spieler gibt es nicht).
//
// Gleichstand (Übergabe 6): bei genau gleicher Höhe gilt der mit dem höheren Index als weiter hinten. Vorsteiger ist
// dann der kleinere Index, Letzter der grössere. 0.0 und −0.0 sind gleich hoch. Es gibt keine Toleranz: schon der
// kleinste Unterschied (100 und 100.00001) entscheidet.
#pragma once

#include <vector>

// ---- Feste Werte (Übergabe 6, nicht einstellbar) ---------------------------

// Rückgabe von LeaderIndex und LastIndex, wenn niemand zählt (niemand lebt). Nicht einstellbar: die Übergabe 6 legt
// −1 fest ("Niemand lebt: −1"), das Spiel und die Tests verlassen sich auf genau diese Zahl. Es gibt in diesem Teil
// keine einstellbaren Werte.
constexpr int kNoRopePlayer = -1;

static_assert(kNoRopePlayer == -1,
              "Reihenfolge am Seil: Übergabe 6 legt -1 fest, wenn niemand zählt (nicht einstellbar)");

// ---- Typen -----------------------------------------------------------------

// Keine eigenen Typen: Höhen als std::vector<float>, lebend als std::vector<bool>, Reihenfolge als std::vector<int>.

// ---- Schnittstelle ---------------------------------------------------------

// Vorsteiger: Index des höchsten Spielers, der zählt (siehe oben). Gleich hoch: der kleinere Index.
// Allein (Solo-Test): dieser Spieler, er ist dann auch der Letzte.
// Niemand zählt (alle tot, eine Liste leer, nur NaN- oder unendliche Höhen): kNoRopePlayer (−1).
// Beispiel: {120, 115, 108} → 0.
int LeaderIndex(const std::vector<float>& heights, const std::vector<bool>& alive);

// Letzter: Index des tiefsten Spielers, der zählt. Gleich hoch: der grössere Index.
// Allein (Solo-Test): dieser Spieler, er ist dann auch Vorsteiger. Niemand zählt: kNoRopePlayer (−1).
// Beispiele: {120, 115, 108} → 2; {100, 100} → 1; {120, 115, 108} mit Spieler 2 tot → 1.
int LastIndex(const std::vector<float>& heights, const std::vector<bool>& alive);

// Ist playerIndex der Letzte und darf damit Haken ausschlagen? true genau dann, wenn playerIndex >= 0 und
// playerIndex == LastIndex(heights, alive). Allein: true für diesen Spieler.
// false für tote Spieler, Spieler mit NaN- oder unendlicher Höhe, negative Indizes und Indizes ausserhalb einer der
// beiden Listen. Niemand lebt: false für jeden Index, auch für −1.
bool IsLastInRope(int playerIndex, const std::vector<float>& heights, const std::vector<bool>& alive);

// Ist playerIndex der Vorsteiger? true genau dann, wenn playerIndex >= 0 und playerIndex == LeaderIndex(...).
// Sonst wie IsLastInRope (tote, ungültige und ausserhalb liegende Spieler: false). Allein ist man beides.
bool IsLeader(int playerIndex, const std::vector<float>& heights, const std::vector<bool>& alive);

// Alle Spieler, die zählen, vom Vorsteiger bis zum Letzten: nach Höhe absteigend, gleich hoch der kleinere Index
// zuerst (gleiche Regel wie LeaderIndex und LastIndex). Erster Eintrag = LeaderIndex, letzter Eintrag = LastIndex.
// Wer nicht zählt, fehlt in der Liste. Niemand zählt: leere Liste.
// Beispiel: {100, 130, 90, 110} → {1, 3, 0, 2}.
std::vector<int> RopeOrder(const std::vector<float>& heights, const std::vector<bool>& alive);
