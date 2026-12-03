// NaturalHazardLogic.h
// SEILSCHAFT: Naturgefahren und ihre Auswirkungen (Schritte 10.1 bis 10.3): Steinschlag, brüchiger Fels, Eisbruch,
// Lawine und Beben. Nur, WAS passiert. WANN etwas passiert, regelt die Wetter-Regie (Übergabe 5, Teil I).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand, damit Lawinen und Beben später
// auch der Endgegner auslösen kann (Schritt 10.3).
//
// Zufall kommt von aussen (random01, in Unreal z.B. FMath::FRand()), damit alles testbar bleibt. Gewürfelt wird
// wie mit Roll aus Kollege/Aufgaben_4/Abnutzung/WearLogic.h (true, wenn random01 < Chance), mit zwei
// Sicherheitsregeln: Chance 0 (oder weniger, NaN) trifft nie, auch bei negativem random01, und Chance 1 (oder mehr)
// trifft immer, auch bei random01 = 1.0 oder NaN.
//
// Schwierigkeit: BruechigerFels aus DT_Schwierigkeit.csv (DifficultyRow aus Kollege/Seil_Haken/CsvRows.h).
// Haken: Piton, ApplyFall und PitonHoldsFall aus Kollege/Seil_Haken/PitonLogic.h.
// Was ein Sturz von kAvalancheSweptFallM bedeutet (Schaden, Haken, Seil), rechnet Übergabe 5, Teil B (FallLogic).
#pragma once

#include "../../Seil_Haken/CsvRows.h"
#include "../../Seil_Haken/PitonLogic.h"

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

// Steinschlag (10.1)
constexpr float kRockfallWarningS = 2.0f;           // Warnsignal (Geräusch, rieselnde Steine) so lange vorher
constexpr float kRockfallDamage = 20.0f;            // Schaden eines Treffers in Lebenspunkten
constexpr float kRockfallProtectionFactor = 0.5f;   // mit Steinschlagschutz (Wert der Zeile in DT_Items.csv)
constexpr float kRockfallCoverDamage = 0.0f;        // in Deckung (Überhang)
constexpr float kRockfallHitChance = 0.6f;          // ohne Deckung trifft er mit 60 % Chance

// Brüchiger Fels (10.1): Chance pro Griff, dass er bricht = 3 % mal BruechigerFels
constexpr float kBrittleHoldBaseChance = 0.03f;
constexpr float kBrittleWarningS = 0.5f;            // Bröseln so lange vorher

// Eisbruch (10.2)
constexpr float kIceCrackWarningS = 3.0f;           // Knacken so lange vorher
constexpr float kIceScrewHoldChanceBreaking = 0.5f; // Eisschraube in brechendem Eis hält einen Sturz mit 50 %
constexpr float kIceScrewHoldChanceSolid = 1.0f;    // in festem Eis hält sie immer

// Lawine (10.3)
constexpr float kAvalancheWarningS = 4.0f;          // Warnung so lange vorher
constexpr float kAvalancheDurationS = 4.0f;         // so lange dauert sie (so lange muss man sich festkrallen)
constexpr float kClingStaminaPerSecond = 16.7f;     // Festkrallen (VerbrauchProSekunde in DT_Ausdauer.csv)
constexpr float kAvalancheSweptFallM = 15.0f;       // mitgerissen = Sturz über so viele Meter
constexpr float kAvalancheHeldFallM = 0.0f;         // gehalten = kein Sturz

// Beben (10.3)
constexpr float kQuakeDurationS = 3.0f;             // so lange zittert die Wand
constexpr float kQuakeSlipChance = 0.2f;            // weder gesichert noch festgekrallt: rutscht mit 20 % ab
constexpr float kQuakeHeldSlipChance = 0.0f;        // gesichert oder festgekrallt: rutscht nie ab

// Ausdauer (Vorbereitung/Werte/README.md): 0 bis 100
constexpr float kHazardMinStamina = 0.0f;
constexpr float kHazardMaxStamina = 100.0f;

// Rechentoleranz beim Vergleich Ausdauer gegen Lawinen-Kosten. Ohne sie könnte genau passende Ausdauer
// (z.B. 66.8 oder ScaledStaminaCost-Werte) wegen Rundung knapp nicht reichen.
constexpr float kHazardStaminaTolerance = 1e-3f;

// Grenzen einer Chance
constexpr float kHazardNoChance = 0.0f;
constexpr float kHazardSureChance = 1.0f;

static_assert(kRockfallProtectionFactor > 0.0f && kRockfallProtectionFactor <= 1.0f,
              "Steinschlag: der Schutz muss den Schaden senken, aber nicht ganz aufheben");
static_assert(kRockfallCoverDamage <= kRockfallDamage * kRockfallProtectionFactor,
              "Steinschlag: Deckung muss mindestens so gut sein wie der Steinschlagschutz");
static_assert(kRockfallHitChance >= kHazardNoChance && kRockfallHitChance <= kHazardSureChance,
              "Steinschlag: Trefferchance muss zwischen 0 und 1 liegen");
static_assert(kBrittleHoldBaseChance >= kHazardNoChance && kBrittleHoldBaseChance <= kHazardSureChance,
              "Brüchiger Fels: Grundchance muss zwischen 0 und 1 liegen");
static_assert(kIceScrewHoldChanceBreaking >= kHazardNoChance && kIceScrewHoldChanceBreaking <= kIceScrewHoldChanceSolid &&
                  kIceScrewHoldChanceSolid <= kHazardSureChance,
              "Eisbruch: in brechendem Eis darf eine Eisschraube nicht besser halten als in festem Eis");
static_assert(kAvalancheDurationS > 0.0f && kClingStaminaPerSecond > 0.0f,
              "Lawine: Dauer und Kosten des Festkrallens müssen positiv sein");
static_assert(kClingStaminaPerSecond * kAvalancheDurationS <= kHazardMaxStamina,
              "Lawine: mit voller Ausdauer muss man sich durch die ganze Lawine festkrallen können");
static_assert(kAvalancheHeldFallM < kAvalancheSweptFallM, "Lawine: mitgerissen muss ein Sturz sein");
static_assert(kQuakeHeldSlipChance <= kQuakeSlipChance && kQuakeSlipChance <= kHazardSureChance,
              "Beben: gesichert oder festgekrallt darf man nicht öfter abrutschen als frei hängend");

// ---- Typen -----------------------------------------------------------------

// Ergebnis einer Lawine für einen Spieler: gehalten oder mitgerissen (Sturz über kAvalancheSweptFallM)
enum class AvalancheResult { Holds, Swept };

// ---- Schnittstelle: Steinschlag (10.1) -------------------------------------

// Schaden eines Steinschlag-Treffers in Lebenspunkten:
//   in Deckung (Überhang): 0, auch mit Steinschlagschutz
//   sonst 20, mit Steinschlagschutz 20 × 0.5 = 10 (hasHelmet = Steinschlagschutz getragen)
// Ob er überhaupt trifft, sagt RockfallHits. Die Schwierigkeit ändert den Schaden hier nicht.
float RockfallDamage(bool hasHelmet, bool inCover);

// Trifft der Steinschlag? In Deckung nie (auch bei negativem random01). Sonst wie Roll(0.6, random01):
// true bei random01 < 0.6 (genau 0.6: nein). random01 NaN: nein.
bool RockfallHits(bool inCover, float random01);

// ---- Schnittstelle: brüchiger Fels (10.1) ----------------------------------

// Chance pro Griff (hold = Griff), dass er bricht: 0.03 × BruechigerFels, auf 0..1 begrenzt.
// Normal 0.03, Expedition 0.045, Einsteiger 0.021. Faktor negativ oder NaN: 0, unendlich: 1.
// Vor dem Bruch 0.5 s Bröseln als Warnung (kBrittleWarningS), das spielt Unreal ab.
float BrittleHoldChance(const DifficultyRow& d);

// Bricht dieser Griff? true bei random01 < BrittleHoldChance(d). Chance 0: nie. random01 NaN: nein.
bool BrittleHoldBreaks(const DifficultyRow& d, float random01);

// ---- Schnittstelle: Eisbruch (10.2) ----------------------------------------

// Chance, dass eine Eisschraube einen Sturz hält: in brechendem Eis 0.5, sonst 1.0.
// Gilt zusätzlich zur Haltbarkeit des Hakens (PitonHoldsFall). Knacken 3 s vorher (kIceCrackWarningS).
float IceScrewHoldChance(bool iceBreaking);

// Hält die Eisschraube diesen Sturz? In festem Eis immer (auch bei random01 = 1.0 oder NaN).
// In brechendem Eis: true bei random01 < 0.5 (genau 0.5: nein). random01 NaN: nein.
bool IceScrewHolds(bool iceBreaking, float random01);

// ---- Schnittstelle: Lawine (10.3) ------------------------------------------

// Lawine für einen Spieler, entschieden für die ganze Dauer (4 s):
//   gesichert (secured): hält. Kostet keine Ausdauer, auch wenn er sich zusätzlich festkrallt.
//     Der Haken wird belastet: danach AvalanchePiton aufrufen. secured = an einem Haken eingehängt, der den
//     Sturz noch hält (PitonHoldsFall mit dem Haken vor der Lawine).
//   nur festgekrallt (clinging): kostet clingCostPerSecond × 4 s (Normal 16.7 × 4 = 66.8).
//     Reicht die Ausdauer (stamina >= Kosten, mit kHazardStaminaTolerance, genau 66.8 hält): hält,
//     staminaAfter = stamina − Kosten (nie unter 0). Sonst mitgerissen, staminaAfter = 0 (beim Festkrallen
//     aufgebraucht, Sekunden bis zum Loslassen siehe AvalancheClingSeconds).
//   weder noch: mitgerissen, Ausdauer unverändert.
// Deckung (Prompt 10.3: "festkrallen oder in Deckung") hat keinen eigenen Parameter: wer in Deckung ist, übergibt
// secured = true (hält, kostet nichts) und ruft dann KEIN AvalanchePiton auf (offene Frage an Gian).
// Mitgerissen heisst 15 m Sturz (AvalancheFallDistanceM), den rechnet Übergabe 5, Teil B.
// Ausdauer negativ oder NaN zählt als 0, +unendlich bleibt unendlich (hält). Über 100 wird nicht begrenzt.
// staminaAfter ist nie negativ und nie NaN.
// clingCostPerSecond: auf anderen Stufen z.B. ScaledStaminaCost(kClingStaminaPerSecond, d) aus
// Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h (offen, ob die Schwierigkeit hier gilt).
// Negativ oder NaN zählt als 0 (Festkrallen kostet dann nichts und hält immer). Unendlich: Festkrallen reicht nie.
AvalancheResult Avalanche(bool secured, bool clinging, float stamina, float& staminaAfter,
                          float clingCostPerSecond = kClingStaminaPerSecond);

// Ausdauer, die das Festkrallen durch die ganze Lawine kostet: clingCostPerSecond × 4 s (Normal 66.8).
// Zum Anzeigen oder für eine Warnung. Negativ oder NaN: 0. Unendlich: unendlich.
float AvalancheClingCost(float clingCostPerSecond = kClingStaminaPerSecond);

// Sekunden, die sich ein Spieler mit dieser Ausdauer festkrallen kann, höchstens die Lawinendauer (4 s).
// Für die Animation: so lange hält er sich, danach wird er mitgerissen.
// Genau 4 s, wenn Avalanche(false, true, stamina, ...) hält, sonst stamina / clingCostPerSecond (Normal: 50 → 2.99 s).
// Ausdauer negativ oder NaN: 0 s. Kosten negativ, 0 oder NaN: 4 s.
// Kosten unendlich (oder so gross, dass sie mal 4 s unendlich werden): 0 s, wie in Avalanche mitgerissen.
// Ergebnis immer zwischen 0 und 4 s, nie NaN.
float AvalancheClingSeconds(float stamina, float clingCostPerSecond = kClingStaminaPerSecond);

// Der Haken eines gesicherten Spielers nach der Lawine: ein ApplyFall (fallsLeft − 1, nie unter 0, bei 1 verbogen).
// Nur aufrufen, wenn der Spieler gesichert war.
Piton AvalanchePiton(const Piton& p);

// Sturzhöhe in Metern nach der Lawine: mitgerissen 15 m, gehalten 0. Unbekannter Wert: 0.
float AvalancheFallDistanceM(AvalancheResult result);

// ---- Schnittstelle: Beben (10.3) -------------------------------------------

// Chance, während des Bebens (3 s, kQuakeDurationS) abzurutschen: 0, wenn gesichert ODER festgekrallt, sonst 0.2.
float QuakeSlipChance(bool secured, bool clinging);

// Rutscht der Spieler ab? Gesichert oder festgekrallt nie (auch bei negativem random01).
// Sonst true bei random01 < 0.2 (genau 0.2: nein). random01 NaN: nein.
bool QuakeSlips(bool secured, bool clinging, float random01);
