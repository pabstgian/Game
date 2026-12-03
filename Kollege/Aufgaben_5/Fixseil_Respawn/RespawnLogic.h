// RespawnLogic.h
// SEILSCHAFT: Respawn im Lager (Schritt 6.2). Wer stirbt, taucht im letzten Lager auf. Er kann zum Team aufsteigen
// oder warten, bis das Team das nächste Lager erreicht, und dort einsteigen. Stirbt das ganze Team, beginnen alle
// im letzten Lager. Respawn gibt es auf allen Stufen (keine Abhängigkeit von der Schwierigkeit).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Lager sind durchnummeriert: 0 = Start, 1 bis 4 = Lager I bis IV.
#pragma once

#include <vector>

// ---- Einstellbare Werte ----------------------------------------------------

constexpr int kStartCamp = 0;   // Start (Basislager)
constexpr int kLastCamp = 4;    // Lager IV

static_assert(kStartCamp <= kLastCamp, "Respawn: Start muss vor dem letzten Lager liegen");

// ---- Schnittstelle ---------------------------------------------------------

// Lager auf kStartCamp..kLastCamp begrenzen (Werte ausserhalb sind ungültig)
int ClampCamp(int camp);

// Höchstes Lager, das jemand im Team erreicht hat. Leere Liste: 0 (Start). Werte werden auf 0..4 begrenzt.
// {1, 2, 2} → 2
int TeamLastCamp(const std::vector<int>& highestCampPerPlayer);

// Hier taucht ein Gestorbener auf: im letzten Lager des Teams. Auch wenn das ganze Team tot ist.
int RespawnCamp(int teamLastCamp);

// Ist das ganze Team tot? true, wenn niemand mehr lebt. Leere Liste: false (kein Team, nichts neu zu starten).
bool TeamWiped(const std::vector<bool>& alive);

// Wer im Lager wartet, steigt im aktuell letzten Lager des Teams ein.
int WaitingPlayerJoinCamp(int teamLastCampNow);

// Hat das Team seit dem Respawn ein neues Lager erreicht? Dann kann der Wartende dort einsteigen
// (WaitingPlayerJoinCamp). true, wenn teamLastCampNow > waitingAtCamp.
bool WaitingPlayerCanJoin(int waitingAtCamp, int teamLastCampNow);
