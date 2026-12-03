// BossLogic.h
// SEILSCHAFT: Endkampf gegen Elias (Schritte 13.1 bis 13.4). 5 klare Stufen, nicht fliessend.
// Nach hitsPerStage Treffern schreit er auf, ist 2 s unverwundbar und verwandelt sich in die nächste Stufe.
// Danach kommt er 4 s lang zu sich und sagt die nächste Voiceline (VOICELINE_01 bis _05 aus Strings_DE.csv,
// der Reihe nach, jede nur einmal). Die fünfte Voiceline kommt 30 s nach Beginn von Stufe 5, die Flucht hat keine.
// Mit der Harpune festgenagelt zählen Treffer 5 s lang doppelt.
// In Stufe 5 flieht er frühestens nach 60 s und mindestens 8 Treffern (skaliert mit Spielerzahl und Schwierigkeit).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: sie geben den neuen BossState zurück.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

constexpr int kBossFirstStage = 1;
constexpr int kBossLastStage = 5;
constexpr int kBossBaseHitsPerStage = 8;          // mal GegnerLeben aus DT_Spielerzahl.csv (und DT_Schwierigkeit.csv), gerundet
constexpr float kBossInvulnerableTimeS = 2.0f;    // Aufschrei beim Stufenwechsel
constexpr float kBossLucidTimeS = 4.0f;           // "zu sich kommen" mit Voiceline
constexpr float kBossPinnedTimeS = 5.0f;          // Harpune nagelt ihn an den Fels
constexpr int kBossPinnedHitValue = 2;            // festgenagelt zählt ein Treffer doppelt
constexpr float kBossFleeMinTimeS = 60.0f;        // Flucht in Stufe 5 frühestens nach 60 s ...
constexpr int kBossFleeMinHits = 8;               // ... und mindestens 8 Treffern in Stufe 5 (Normal, 1 bis 2 Spieler)
constexpr float kBossLastVoicelineAtS = 30.0f;    // fünfte Voiceline 30 s nach Beginn von Stufe 5
constexpr float kBossLastStageCooldownFactor = 0.6f;  // Stufe 5: alle Angriffe schneller

// Toleranz für Timer (Rundung, wenn viele kleine dt zusammengezählt werden):
// 1.9 s + 0.1 s ergeben sicher 2 s, 3600 Bilder bei 60 pro Sekunde sicher 60 s
constexpr float kBossTimerTolerance = 1e-3f;

// Grösse pro Stufe 1 bis 5
constexpr float kBossScale[kBossLastStage] = {1.0f, 1.1f, 1.25f, 1.5f, 2.0f};

// Voicelines: Key = kVoicelinePrefix + zweistellige Nummer (VOICELINE_01). Ein Test prüft die Keys in Strings_DE.csv.
constexpr const char* kVoicelinePrefix = "VOICELINE_";
constexpr int kVoicelineCount = 5;

static_assert(kBossLastVoicelineAtS < kBossFleeMinTimeS, "Endkampf: letzte Voiceline vor der frühesten Flucht");
static_assert(kBossFirstStage >= 1 && kBossFirstStage < kBossLastStage, "Endkampf: Stufen 1 bis 5");

// ---- Typen -----------------------------------------------------------------

enum class BossAttack { RemovePitons, FakeRadioVoices, AttackRope, SummonCreatures, AvalancheQuake };

// Startzustand des Kampfs: BossState{} (Stufe 1, alles andere 0).
struct BossState {
    int stage = kBossFirstStage;
    int hitsInStage = 0;         // gezählte Treffer in der aktuellen Stufe (festgenagelt doppelt)
    float timeInStage = 0.0f;    // Sekunden seit Beginn der Stufe
    float invulnerableFor = 0.0f;
    float lucidFor = 0.0f;       // > 0: er ist gerade bei sich, CurrentVoicelineKey ist nicht leer
    int voicelinesUsed = 0;      // so viele Voicelines sind schon gestartet
    float pinnedFor = 0.0f;
    bool fled = false;
};

// ---- Schnittstelle ---------------------------------------------------------

// Treffer pro Stufe: 8 × GegnerLeben aus DT_Spielerzahl.csv, kaufmännisch gerundet, mindestens 1.
// 1 und 2 Spieler: 8, 3 Spieler: 9 (9.2), 4 Spieler: 10 (10.4).
int BossHitsPerStage(const PlayerCountRow& players);

// Wie oben, zusätzlich mal GegnerLeben aus DT_Schwierigkeit.csv (Entscheid nach Übergabe 5).
// Normal 2 Spieler: 8, Einsteiger 1 Spieler: 6 (6.4), Expedition 4 Spieler: 13 (8 × 1.3 × 1.25).
int BossHitsPerStage(const PlayerCountRow& players, const DifficultyRow& difficulty);

// Treffer für die Flucht in Stufe 5: 8 × GegnerLeben (Spielerzahl) × GegnerLeben (Schwierigkeit), gerundet, mindestens 1.
// Wird an BossOnHit, BossTick und BossShouldFlee übergeben. Ohne Angabe gilt kBossFleeMinHits (8).
int BossFleeHits(const PlayerCountRow& players, const DifficultyRow& difficulty);

// Ein Treffer. Zählt nicht, solange er unverwundbar ist oder schon geflohen. Festgenagelt zählt er doppelt.
// Erreicht hitsInStage in Stufe 1 bis 4 hitsPerStage: nächste Stufe, Treffer und Zeit auf 0, 2 s unverwundbar,
// Festnageln endet. Überzählige Treffer verfallen. In Stufe 5 prüft er die Flucht.
// hitsPerStage <= 0 zählt als 1. fleeHits: siehe BossFleeHits.
BossState BossOnHit(BossState s, int hitsPerStage, int fleeHits = kBossFleeMinHits);

// Zeit vergeht (dt in Sekunden, negativ und NaN zählen als 0). Endet die Unverwundbarkeit nach einem Stufenwechsel,
// beginnt der 4-s-Moment mit der nächsten Voiceline (falls noch eine übrig ist). In Stufe 5 kommt nach 30 s die
// fünfte Voiceline (ebenfalls 4 s), danach prüft er die Flucht. fleeHits: siehe BossFleeHits.
BossState BossTick(BossState s, float dt, int fleeHits = kBossFleeMinHits);

// Harpune nagelt ihn fest: 5 s, Treffer zählen doppelt. Nach der Flucht: keine Wirkung.
BossState BossPinned(BossState s);

// Flieht er? Stufe 5, timeInStage >= 60 s und hitsInStage >= fleeHits (<= 0 zählt als 1).
// Bei der Flucht sagt er nichts mehr (die fünfte Voiceline kam schon nach 30 s).
bool BossShouldFlee(const BossState& s, int fleeHits = kBossFleeMinHits);

// Angriffe der Stufe (kommen dazu, bleiben): 1 Haken ausschlagen, falsche Funkstimmen; 2 + Seil angreifen;
// 3 + Kreaturen rufen; 4 + Lawinen und Beben; 5 alle. Stufen ausserhalb 1..5 werden begrenzt.
std::vector<BossAttack> AvailableAttacks(int stage);

// Darf er gerade angreifen? Nicht unverwundbar (Verwandlung), nicht bei sich, nicht festgenagelt, nicht geflohen.
bool BossCanAttack(const BossState& s);

// Grösse: Stufe 1 bis 5 = 1.0 / 1.1 / 1.25 / 1.5 / 2.0. Stufen ausserhalb 1..5 werden begrenzt.
float BossScale(int stage);

// Faktor für alle Abklingzeiten: Stufe 5 = 0.6, sonst 1.0.
float AttackCooldownFactor(int stage);

// Key der Voiceline, die gerade läuft (z.B. "VOICELINE_01"), leer, wenn er gerade nicht bei sich ist.
std::string CurrentVoicelineKey(const BossState& s);

// Key der Voiceline Nummer n (1 bis 5): "VOICELINE_01". Ausserhalb 1..5: leer.
std::string VoicelineKey(int number);
