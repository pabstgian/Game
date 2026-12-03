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
// Festkrallen: kClingCostPerSec aus Kollege/Seil_Haken/RopeLogic.h (nur die Konstante, RopeLogic.cpp braucht es nicht).
// Mitgerissen = kAvalancheSweptFallM freier Fall, abgerutscht im Beben = normaler Sturz. Was das bedeutet (Schaden,
// Schirm, Seil), rechnet Übergabe 5, Teil B (FallLogic), siehe AvalancheFallDistanceM und QuakeSlips.
#pragma once

#include "../../Seil_Haken/CsvRows.h"
#include "../../Seil_Haken/PitonLogic.h"
#include "../../Seil_Haken/RopeLogic.h"

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

// Steinschlag (10.1)
constexpr float kRockfallWarningS = 2.0f;           // Warnsignal (Geräusch, rieselnde Steine) so lange vorher
constexpr float kRockfallDamage = 20.0f;            // Schaden eines Treffers in Lebenspunkten
constexpr float kRockfallProtectionFactor = 0.5f;   // mit Steinschlagschutz, Standard für RockfallDamage (DT_Items.csv)
constexpr float kRockfallMinProtectionFactor = 0.0f; // Faktor 0: der Schutz hebt den Schaden ganz auf
constexpr float kRockfallMaxProtectionFactor = 1.0f; // Faktor 1: der Schutz senkt den Schaden nicht
constexpr float kRockfallCoverDamage = 0.0f;        // in Deckung (Überhang)
constexpr float kRockfallHitChance = 0.6f;          // ohne Deckung trifft er mit 60 % Chance

// Brüchiger Fels (10.1): Chance pro Griff, dass er bricht = 3 % mal BruechigerFels
constexpr float kBrittleHoldBaseChance = 0.03f;
constexpr float kBrittleWarningS = 0.5f;            // Bröseln so lange vorher

// Eisbruch (10.2)
constexpr float kIceCrackWarningS = 3.0f;           // Knacken so lange vorher
constexpr float kIceScrewHoldChanceBreaking = 0.5f; // Eisschraube in brechendem Eis hält einen Sturz mit 50 %
constexpr float kIceScrewHoldChanceSolid = 1.0f;    // in festem Eis hält sie immer

// Lawine (10.3). Kosten des Festkrallens pro Sekunde: kClingCostPerSec aus RopeLogic.h (16.7, Zeile Festkrallen in
// DT_Ausdauer.csv, ein Test prüft das).
constexpr float kAvalancheWarningS = 4.0f;          // Warnung so lange vorher
constexpr float kAvalancheDurationS = 4.0f;         // so lange dauert sie (so lange muss man sich festkrallen)
constexpr float kAvalancheMinClingCostPerSec = 0.0f; // Kosten pro Sekunde negativ oder NaN zählen als 0 (gratis)
constexpr float kAvalancheNoClingS = 0.0f;          // Festkrallen hält gar nicht: sofort losgelassen
constexpr float kAvalancheSweptFallM = 15.0f;       // mitgerissen = freier Fall über so viele Meter
constexpr float kAvalancheHeldFallM = 0.0f;         // gehalten = kein Sturz

// Beben (10.3)
constexpr float kQuakeDurationS = 3.0f;             // so lange zittert die Wand
constexpr float kQuakeSlipChance = 0.2f;            // weder gesichert noch festgekrallt: rutscht mit 20 % ab
constexpr float kQuakeHeldSlipChance = 0.0f;        // gesichert oder festgekrallt: rutscht nie ab

// Ausdauer (Vorbereitung/Werte/README.md): 0 bis 100. kHazardMinStamina ist die Untergrenze dieser Skala (negativ
// oder NaN zählt als 0, nach der Lawine nie darunter). Absichtlich nicht kMinStaminaToCling aus RopeLogic.h: das ist
// die Schwelle, über der man sich noch festkrallen kann, und darf sich unabhängig von der Skala ändern.
constexpr float kHazardMinStamina = 0.0f;
constexpr float kHazardMaxStamina = 100.0f;

// Rechentoleranz beim Vergleich Ausdauer gegen Lawinen-Kosten. Ohne sie würde Ausdauer, die genau die Kosten sein
// soll, wegen float-Rundung knapp nicht reichen: z.B. Expedition 16.7 × 1.3 × 4 ergibt als float 86.840004, 86.84
// als float ist aber 86.839996. Oder 668-mal 0.1 aufsummiert ergibt 66.79955, die Kosten 16.7 × 4 sind als float
// 66.800003. Genau 66.8 (als float) reicht auch ohne Toleranz, 0.002 unter den Kosten reicht nicht mehr.
constexpr float kHazardStaminaTolerance = 1e-3f;

// Grenzen einer Chance
constexpr float kHazardNoChance = 0.0f;
constexpr float kHazardSureChance = 1.0f;

static_assert(kRockfallProtectionFactor > kRockfallMinProtectionFactor &&
                  kRockfallProtectionFactor <= kRockfallMaxProtectionFactor,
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
static_assert(kAvalancheDurationS > kAvalancheNoClingS && kClingCostPerSec > kAvalancheMinClingCostPerSec,
              "Lawine: Dauer und Kosten des Festkrallens müssen positiv sein");
static_assert(kClingCostPerSec * kAvalancheDurationS <= kHazardMaxStamina,
              "Lawine: mit voller Ausdauer muss man sich durch die ganze Lawine festkrallen können");
static_assert(kAvalancheHeldFallM < kAvalancheSweptFallM, "Lawine: mitgerissen muss ein Sturz sein");
static_assert(kQuakeHeldSlipChance <= kQuakeSlipChance && kQuakeSlipChance <= kHazardSureChance,
              "Beben: gesichert oder festgekrallt darf man nicht öfter abrutschen als frei hängend");

// ---- Typen -----------------------------------------------------------------

// Ergebnis einer Lawine für einen Spieler: gehalten oder mitgerissen (freier Fall über kAvalancheSweptFallM)
enum class AvalancheResult { Holds, Swept };

// ---- Schnittstelle: Steinschlag (10.1) -------------------------------------

// Schaden eines Steinschlag-Treffers in Lebenspunkten:
//   in Deckung (Überhang): 0, auch mit Steinschlagschutz
//   sonst 20, mit Steinschlagschutz 20 × protectionFactor (Standard 0.5: 10; hasHelmet = Steinschlagschutz getragen)
// protectionFactor: Wert der Zeile Steinschlagschutz in DT_Items.csv (ItemRow::value, Wirkung SteinschlagSchaden),
// damit eine Änderung der CSV wirkt. Auf 0..1 begrenzt: 0.25 gibt 5, 2 zählt als 1 (20), −1 zählt als 0 (0).
// NaN zählt als kRockfallProtectionFactor (0.5, also 10). Ohne Steinschlagschutz oder in Deckung egal.
// Ob er überhaupt trifft, sagt RockfallHits. Die Schwierigkeit ändert den Schaden hier nicht.
float RockfallDamage(bool hasHelmet, bool inCover, float protectionFactor = kRockfallProtectionFactor);

// Trifft der Steinschlag? In Deckung nie (auch bei negativem random01). Sonst wie Roll(0.6, random01):
// true bei random01 < 0.6 (genau 0.6: nein). random01 NaN: nein.
bool RockfallHits(bool inCover, float random01);

// ---- Schnittstelle: brüchiger Fels (10.1) ----------------------------------

// Chance pro Griff (hold = Griff), dass er bricht: 0.03 × BruechigerFels, auf 0..1 begrenzt.
// Normal 0.03, Expedition 0.045, Einsteiger 0.021. Faktor negativ oder NaN: 0, unendlich: 1.
// Vor dem Bruch 0.5 s Bröseln als Warnung (kBrittleWarningS), das spielt Unreal ab.
float BrittleHoldChance(const DifficultyRow& d);

// Bricht dieser Griff? Gewürfelt mit den Sicherheitsregeln von oben, nicht mit Roll aus WearLogic.h allein:
//   Chance 0 (Faktor 0, negativ oder NaN): nie, auch bei negativem random01.
//   Chance 1 (z.B. Faktor 34 oder unendlich): immer, auch bei random01 = 1.0 oder NaN (Roll allein gäbe dort false).
//   Sonst wie Roll(BrittleHoldChance(d), random01): true bei random01 < Chance (Normal: 0.0299 bricht, genau 0.03
//   nicht). random01 NaN: nein.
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
//   nur festgekrallt (clinging): kostet clingCostPerSec × 4 s (Normal 16.7 × 4 = 66.8).
//     Reicht die Ausdauer (stamina + kHazardStaminaTolerance >= Kosten: genau 66.8 hält, ebenso als float knapp
//     darunter gerechnete 66.8, 66.79 nicht): hält, staminaAfter = stamina − Kosten (nie unter 0). Sonst
//     mitgerissen, staminaAfter = 0 (beim Festkrallen aufgebraucht, Sekunden bis zum Loslassen siehe
//     AvalancheClingSeconds).
//   weder noch: mitgerissen, Ausdauer unverändert.
// Deckung (Prompt 10.3: "festkrallen oder in Deckung") hat keinen eigenen Parameter: wer in Deckung ist, übergibt
// secured = true (hält, kostet nichts) und ruft dann KEIN AvalanchePiton auf (offene Frage an Gian).
// Mitgerissen heisst 15 m freier Fall (AvalancheFallDistanceM, dort steht, was das bedeutet).
// Ausdauer negativ oder NaN zählt als 0, +unendlich bleibt unendlich (hält). Über 100 wird nicht begrenzt.
// staminaAfter ist nie negativ und nie NaN.
// clingCostPerSec: Standard kClingCostPerSec aus RopeLogic.h (16.7). Auf anderen Stufen z.B.
// ScaledStaminaCost(kClingCostPerSec, d) aus Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h (offen, ob die
// Schwierigkeit hier gilt). Negativ oder NaN zählt als 0 (Festkrallen kostet dann nichts und hält immer).
// Unendlich: Festkrallen reicht nie.
AvalancheResult Avalanche(bool secured, bool clinging, float stamina, float& staminaAfter,
                          float clingCostPerSec = kClingCostPerSec);

// Ausdauer, die das Festkrallen durch die ganze Lawine kostet: clingCostPerSec × 4 s (Normal 66.8).
// Zum Anzeigen oder für eine Warnung. Negativ oder NaN: 0. Unendlich: unendlich.
float AvalancheClingCost(float clingCostPerSec = kClingCostPerSec);

// Sekunden, die sich ein Spieler mit dieser Ausdauer festkrallen kann, höchstens die Lawinendauer (4 s).
// Für die Animation: so lange hält er sich, danach wird er mitgerissen.
// Genau 4 s, wenn Avalanche(false, true, stamina, ...) hält, sonst stamina / clingCostPerSec (Normal: 50 → 2.99 s).
// Ausdauer negativ oder NaN: 0 s. Kosten negativ, 0 oder NaN: 4 s.
// Kosten unendlich (oder so gross, dass sie mal 4 s unendlich werden): 0 s, wie in Avalanche mitgerissen.
// Ergebnis immer zwischen 0 und 4 s, nie NaN.
float AvalancheClingSeconds(float stamina, float clingCostPerSec = kClingCostPerSec);

// Der Haken eines gesicherten Spielers nach der Lawine: ein ApplyFall (fallsLeft − 1, nie unter 0, bei 1 verbogen).
// Nur aufrufen, wenn der Spieler gesichert war.
Piton AvalanchePiton(const Piton& p);

// Sturzhöhe in Metern nach der Lawine: mitgerissen 15 m, gehalten 0. Unbekannter Wert: 0.
// Die 15 m sind freier Fall (kein Seil fängt): Schaden mit ImpactDamage(15, Schirm offen) aus Übergabe 5, Teil B
// (Kollege/Aufgaben_5/Sturz/FallLogic.h, Startwerte ohne Schirm (15 − 4) × 5 = 55). Ein Notfallschirm
// (ParachuteCanOpen, ab 6 m) oder der Gleitschirm (CanOpenGlider, Übergabe 6, Teil E) kann aufgehen.
// Fängt ihn das Seil eines Kameraden, gilt stattdessen die Seil-Sturzlogik aus Übergabe 5, Teil B (FallDistance,
// ClassifyFall, CaughtFallDamage), nicht die 15 m.
float AvalancheFallDistanceM(AvalancheResult result);

// ---- Schnittstelle: Beben (10.3) -------------------------------------------

// Chance, während des Bebens (3 s, kQuakeDurationS) abzurutschen: 0, wenn gesichert ODER festgekrallt, sonst 0.2.
float QuakeSlipChance(bool secured, bool clinging);

// Rutscht der Spieler ab? Gesichert oder festgekrallt nie (auch bei negativem random01).
// Sonst true bei random01 < 0.2 (genau 0.2: nein). random01 NaN: nein.
// Abrutschen = normaler Sturz (Übergabe 5, Teil B), die Strecke bestimmt das Spiel. Hier gibt es keine Fallhöhe.
bool QuakeSlips(bool secured, bool clinging, float random01);
