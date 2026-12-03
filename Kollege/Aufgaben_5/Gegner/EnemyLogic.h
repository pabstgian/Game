// EnemyLogic.h
// SEILSCHAFT: Gegner (Schritte 9.1 bis 9.5): Werte, Verhalten als Zustandsautomaten, Beute, Nester.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: Next(state, inputs, dt, row) gibt den
// neuen Zustand zurück. Der Zustand enthält die Timer, inputs ist, was das Spiel in diesem Tick meldet.
// Pro Aufruf gibt es höchstens einen Zustandswechsel. Negative dt und NaN zählen als 0.
//
// Werte: Vorbereitung/Werte/DT_Gegner.csv, gelesen mit ParseEnemyRow aus Kollege/Seil_Haken/CsvRows.h.
// Skalierung: ScaledEnemyRow nutzt ScaledEnemyHealth/ScaledEnemyDamage aus
// Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h (Schwierigkeit und Spielerzahl), nichts Neues.
#pragma once

#include "../../Seil_Haken/CsvRows.h"
#include "../../Aufgaben_3/Schwierigkeit/DifficultyLogic.h"

#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

// Abstände in den Inputs: negativ (oder NaN) heisst "keiner da"
constexpr float kNone = -1.0f;

// Signalpistole verscheucht in diesem Umkreis (Sturzflieger laut Übergabe, Seilnager: Annahme, gleich)
constexpr float kFlareScareRangeM = 20.0f;

// Toleranz für Timer und Seil-Schaden (Rundung, wenn viele kleine dt zusammengezählt werden):
// 15 × 0.1 s ergeben sicher 1.5 s, 1200 Bilder bei 60 pro Sekunde sicher 20 s
constexpr float kTimerTolerance = 1e-3f;

// Sturzflieger
constexpr float kDiverWarningTimeS = 1.5f;      // Schrei vor dem Sturzflug
constexpr float kDiverGrabTimeS = 2.0f;         // trägt den Spieler, lässt dann los
constexpr float kDiverStunTimeS = 2.0f;         // getroffen im Sturzflug
constexpr float kDiverFleeTimeS = 8.0f;         // vor der Signalpistole
constexpr float kDiverAttackCooldownS = 10.0f;  // Pause nach einem Angriff, bevor er wieder warnen darf

// Felskrabbler
constexpr float kCrawlerRevealDistanceM = 1.0f;  // näher als 1 m: zeigt sich
constexpr float kCrawlerRevealTimeS = 0.5f;      // Annahme: kurz zeigen, Zeit zum Reagieren
constexpr float kCrawlerAttackTimeS = 1.0f;      // Annahme: Stoss und Griff abbrechen
constexpr float kCrawlerRetreatTimeS = 3.0f;     // zurück in den Spalt
constexpr float kCrawlerPullOffTimeS = 1.0f;     // Annahme: von der Harpune abgezogen, dann tot
// Violette Adern im Spalt sind innerhalb der Wahrnehmung (DT_Gegner.csv, 8 m) zu sehen (Entscheid nach Übergabe 5)

// Seilnager und Seil
constexpr float kRopeSnapDamage = 10.0f;          // so viel Seil-Schaden hält ein Seil (auch Fixseil und Leine)
constexpr float kGnawerRopeDamagePerSec = 1.0f;   // = Schaden des Seilnagers in DT_Gegner.csv (ein Test prüft das)
constexpr float kRopeProtectorFactor = 0.5f;      // = Wert von Seilschutz in DT_Items.csv (ein Test prüft das)
constexpr const char* kGnawerName = "Seilnager";   // Zeile in DT_Gegner.csv

// Nest (ohne Zeile aus DT_Nester.csv; mit Zeile gelten MaxAktiv und Intervall der Zeile)
constexpr float kNestSpawnIntervalS = 20.0f;
constexpr int kNestMaxActive = 3;

// ---- Werte und Skalierung --------------------------------------------------

// Kopie von row mit skaliertem Leben (ScaledEnemyHealth) und Schaden (ScaledEnemyDamage).
// Sturzflieger auf Expedition mit 4 Spielern: 60 × 1.25 × 1.3 = 97.5 Leben.
// Ausnahme Seilnager (Name kGnawerName): sein Schaden ist Seil-Schaden pro Sekunde und skaliert nur mit der
// Schwierigkeit, nicht mit der Spielerzahl (GnawerRopeDamagePerSec, Entscheid nach Übergabe 5).
EnemyRow ScaledEnemyRow(const EnemyRow& row, const DifficultyRow& d, const PlayerCountRow& p);

// Seil-Schaden pro Sekunde des Seilnagers: Schaden aus DT_Gegner.csv × GegnerSchaden aus DT_Schwierigkeit.csv.
// Normal 1.0 (Seil reisst nach 10 s), Expedition 1.25 (8 s), Einsteiger 0.8 (12.5 s). Negativ und NaN: 0.
float GnawerRopeDamagePerSec(const EnemyRow& gnawerRow, const DifficultyRow& d);

// ---- Sturzflieger ----------------------------------------------------------
// Circling → Warning (Schrei, 1.5 s) → Diving → Grabbing (trägt 2 s, lässt dann los) → Circling.
// Getroffen im Sturzflug: Stunned für 2 s, dann Circling.
// Signalpistole in 20 m Nähe (in jedem Zustand): Fleeing für 8 s, dann Circling.
// Nach einem Angriff 10 s Pause, bevor er wieder warnen darf. Ein Angriff endet beim Loslassen, beim Treffer
// im Sturzflug, wenn das Ziel verloren geht oder wenn die Signalpistole ihn mitten im Angriff verscheucht.

enum class DiverPhase { Circling, Warning, Diving, Grabbing, Stunned, Fleeing };

struct DiverState {
    DiverPhase phase = DiverPhase::Circling;
    float phaseTime = 0.0f;      // Sekunden im aktuellen Zustand
    float cooldownLeft = 0.0f;   // Pause bis zur nächsten Warnung
};

struct DiverInputs {
    float targetDistanceM = kNone;  // Abstand zum nächsten Spieler, negativ = keiner
    bool hit = false;               // in diesem Tick getroffen
    float flareDistanceM = kNone;   // Abstand zu einem Signalpistolen-Schuss in diesem Tick, negativ = keiner
};

// Circling → Warning: Ziel innerhalb Wahrnehmung (60 m) und Pause vorbei.
// Diving → Grabbing: Ziel innerhalb Angriffsabstand (3 m). Diving ohne Ziel in Wahrnehmung: zurück zu Circling.
DiverState Next(DiverState s, const DiverInputs& in, float dt, const EnemyRow& row);

// ---- Felskrabbler ----------------------------------------------------------
// Hidden → Revealed (ein Spieler greift ihn oder ist näher als 1 m) → Attacking (stösst, zerstört den Griff)
// → Retreating (3 s zurück in den Spalt) → Hidden. Harpune trifft (in jedem Zustand): PulledOff, dann Dead.
// Revealed dauert 0.5 s. Danach Attacking, wenn ein Spieler im Angriffsabstand (1.5 m) ist oder ihn greift,
// sonst gleich Retreating. Attacking dauert 1 s. Den Stoss und das Abbrechen des Griffs macht das Spiel beim
// Wechsel nach Attacking.

enum class CrawlerPhase { Hidden, Revealed, Attacking, Retreating, PulledOff, Dead };

struct CrawlerState {
    CrawlerPhase phase = CrawlerPhase::Hidden;
    float phaseTime = 0.0f;
};

struct CrawlerInputs {
    bool grabbed = false;            // ein Spieler greift ihn (hält ihn für einen Griff)
    float playerDistanceM = kNone;   // Abstand zum nächsten Spieler, negativ = keiner
    bool harpoonHit = false;         // Harpune trifft in diesem Tick
};

CrawlerState Next(CrawlerState s, const CrawlerInputs& in, float dt, const EnemyRow& row);

// Sieht der Spieler die violetten Adern des Felskrabblers im Spalt? 0 <= playerDistanceM <= Wahrnehmung (8 m),
// in jedem Zustand ausser Dead. Negativ (kein Spieler) und NaN: false.
bool CrawlerVeinsVisible(const CrawlerState& s, float playerDistanceM, const EnemyRow& row);

// ---- Seilnager -------------------------------------------------------------
// Approaching → Gnawing (im Angriffsabstand zum Seil, 0.5 m) → Fleeing (bei Treffer, Messer oder Signalpistole,
// in jedem Zustand). Fleeing bleibt Fleeing (das Spiel entfernt ihn). Ist das Seil nicht mehr im Angriffsabstand,
// geht er von Gnawing zurück zu Approaching.
// Während Gnawing steht in ropeDamageThisTick der Seil-Schaden dieses Ticks (Schaden pro Sekunde × dt,
// mit Seilschutz halb). Das Spiel zählt ihn pro Seil zusammen und fragt RopeSnaps.

enum class GnawerPhase { Approaching, Gnawing, Fleeing };

struct GnawerState {
    GnawerPhase phase = GnawerPhase::Approaching;
    float phaseTime = 0.0f;
    float ropeDamageThisTick = 0.0f;   // Seil-Schaden in diesem Tick (nur in Gnawing > 0)
};

struct GnawerInputs {
    float ropeDistanceM = kNone;   // Abstand zum nächsten Seil (Seil, Fixseil oder Leine), negativ = keins
    bool hit = false;              // Treffer mit einer Waffe
    bool knife = false;            // Messer-Treffer
    float flareDistanceM = kNone;  // Signalpistolen-Schuss in diesem Tick, negativ = keiner
    bool ropeProtector = false;    // das Seil hat Seilschutz
};

GnawerState Next(GnawerState s, const GnawerInputs& in, float dt, const EnemyRow& row);

// Seil-Schaden nach seconds Nagen: seconds × damagePerSecond, mit Seilschutz × 0.5.
// 10 s ohne Schutz: 10, mit Schutz: 5. Negative Werte und NaN zählen als 0.
float RopeDamageAfter(float seconds, bool hasRopeProtector, float damagePerSecond = kGnawerRopeDamagePerSec,
                      float protectorFactor = kRopeProtectorFactor);

// Reisst das Seil? Ab 10 Seil-Schaden.
bool RopeSnaps(float totalRopeDamage);

// Seil-Schaden bleibt am Seil, bis es im Lager repariert wird (Entscheid nach Übergabe 5). Er ist unabhängig
// von der Seil-Abnutzung (DT_Abnutzung.csv): die Abnutzung kommt von Stürzen, der Seil-Schaden nur von Seilnagern.
// Im Lager: 0, sonst unverändert. Negativ und NaN: 0.
float RepairRopeDamage(float totalRopeDamage, bool inCamp);

// ---- Nest ------------------------------------------------------------------
// Spawnt alle 20 s einen Gegner, höchstens 3 gleichzeitig aktiv. Ist das Maximum erreicht, läuft der Timer weiter:
// Sobald einer weg ist, spawnt das Nest sofort. Zerstört (Leben 0, das zählt das Spiel): kein Spawn mehr,
// Beute freigegeben. Pro Nest legt DT_Nester.csv fest, welcher Gegner kommt, wie viele höchstens aktiv sind,
// wie oft gespawnt wird und wie viel Beute es gibt (Entscheid nach Übergabe 5). Die Funktionen ohne NestRow
// nutzen kNestSpawnIntervalS und kNestMaxActive.

struct NestState {
    float sinceLastSpawn = 0.0f;
    bool destroyed = false;
    bool spawnNow = false;          // true genau in dem Tick, in dem das Spiel einen Gegner spawnen soll
};

struct NestInputs {
    int activeSpawned = 0;          // aktive Gegner aus diesem Nest
    bool destroyed = false;         // das Spiel meldet: Nest zerstört
};

NestState Next(NestState s, const NestInputs& in, float dt);

// Wie oben mit den Werten des Nests aus DT_Nester.csv. Intervall <= 0 oder NaN zählt als kNestSpawnIntervalS,
// MaxAktiv <= 0: spawnt nie.
NestState Next(NestState s, const NestInputs& in, float dt, const NestRow& nest);

// Soll das Nest jetzt spawnen? Nicht zerstört, mindestens 20 s seit dem letzten Spawn und weniger als 3 aktiv.
bool NestShouldSpawn(float secondsSinceLastSpawn, int activeSpawned, bool destroyed);

// Wie oben mit MaxAktiv und Intervall aus DT_Nester.csv
bool NestShouldSpawn(float secondsSinceLastSpawn, int activeSpawned, bool destroyed, const NestRow& nest);

// Ist die Beute des Nests freigegeben? Erst, wenn es zerstört ist.
bool NestLootAvailable(const NestState& s);

// ---- Beute -----------------------------------------------------------------

struct LootDrop {
    std::string item;   // Item-Name aus DT_Items.csv
    int amount;
};

// min + floor(random01 × (max − min + 1)), höchstens max. Beute 1 bis 3: 0.0 → 1, 0.5 → 2, 0.99 → 3.
// random01 ausserhalb 0..1 wird begrenzt, NaN zählt als 0. max < min: min. Negative Werte zählen als 0.
int LootAmount(int min, int max, float random01);

// Beute eines Gegners: Beute1 mit random1, Beute2 mit random2. Nur Einträge mit Namen und Menge > 0.
std::vector<LootDrop> RollLoot(const EnemyRow& row, float random1, float random2);

// Beute eines zerstörten Nests: RollLoot mit der Zeile Nest aus DT_Gegner.csv, jede Menge mal BeuteFaktor
// aus DT_Nester.csv (grosse Nester 2). BeuteFaktor < 1 zählt als 1.
std::vector<LootDrop> RollNestLoot(const EnemyRow& nestEnemyRow, const NestRow& nest, float random1, float random2);
