// FallLogic.h
// SEILSCHAFT: Fallhöhe mit Zwischensicherung, Aufprall-Schaden und Notfallschirm (Schritte 4.2, 6.4, 8.1).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Nicht hier: Sturz und Festkrallen (3.3, hat Gian in Unreal) und Hochziehen/Seil kappen (3.4, macht Gian).
// Diese Logik rechnet nur aus, wie tief man fällt, wie hart das ist und wie viel Schaden es macht.
//
// Fixpunkt = letzter Haken mit eingehängtem Seil oder, ohne Haken, der sichernde Mitspieler.
// Einheiten: Meter, Schaden in Lebenspunkten (Spieler haben kPlayerHealth).
#pragma once

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

// Fallhöhe = kFallDistanceFactor × Höhe über dem Fixpunkt + Schlappseil
constexpr float kFallDistanceFactor = 2.0f;

// Sturz-Stärke: leicht unter kMediumFallFromM, mittel bis unter kHardFallFromM, hart ab kHardFallFromM
constexpr float kMediumFallFromM = 3.0f;
constexpr float kHardFallFromM = 8.0f;

// Aufprall-Schaden ohne Seil: max(0, (Fallhöhe − kImpactSafeFallM) × kImpactDamagePerM)
constexpr float kImpactSafeFallM = 4.0f;
constexpr float kImpactDamagePerM = 5.0f;

// Leben eines Spielers (nur für IsDeadlyImpact und die Tests)
constexpr float kPlayerHealth = 100.0f;

// Schaden bei einem harten Sturz, den das Seil hält (Ruck im Gurt). Leichte und mittlere: 0.
constexpr float kHardCaughtFallDamage = 5.0f;

// Notfallschirm öffnet ab so viel freiem Fall
constexpr float kParachuteMinFreeFallM = 6.0f;

static_assert(kMediumFallFromM < kHardFallFromM, "Sturz: mittel muss unter hart beginnen");
static_assert(kImpactDamagePerM >= 0.0f, "Sturz: Schaden pro Meter darf nicht negativ sein");

// ---- Typen -----------------------------------------------------------------

enum class FallSeverity { Light, Medium, Hard };

// ---- Schnittstelle ---------------------------------------------------------

// Fallhöhe in Metern, wenn das Seil fängt.
// Über dem Fixpunkt: 2 × heightAboveAnchorM + slackM (3 m über dem Haken, 0.5 m Schlappseil → 6.5 m).
// Unter dem Fixpunkt (heightAboveAnchorM <= 0, Nachsteiger): nur slackM.
// Negative Werte und NaN zählen als 0.
float FallDistance(float heightAboveAnchorM, float slackM);

// Leicht unter 3 m, mittel 3 bis unter 8 m, hart ab 8 m. NaN und negative Werte: leicht.
FallSeverity ClassifyFall(float fallDistanceM);

// Zählt der Sturz für die Seil-Abnutzung (WearAfterUse mit der Zeile "Seil")? Nur ein harter Sturz.
// Für den Haken gilt LoadsPiton.
bool IsHardFall(FallSeverity severity);

// Belastet der Sturz den Haken (PitonHoldsFall, dann ApplyFall)? Mittlere und harte Stürze (Entscheid nach Übergabe 5).
bool LoadsPiton(FallSeverity severity);

// Aufprall-Schaden, wenn das Seil NICHT fängt (Boden oder Vorsprung):
// max(0, (freeFallM − 4) × 5). 10 m → 30, 24 m → 100. Nach oben nicht begrenzt (über 100 ist tödlich).
// parachuteOpened = true: 0. Ob der Schirm offen ist, entscheidet der Aufrufer mit ParachuteCanOpen.
// Negative Werte und NaN: 0.
float ImpactDamage(float freeFallM, bool parachuteOpened);

// Schaden bei einem Sturz, den das Seil hält: hart 5, sonst 0.
float CaughtFallDamage(FallSeverity severity);

// Kann der Notfallschirm öffnen? Erst ab 6 m freiem Fall (bei 5 m nicht). NaN: false.
bool ParachuteCanOpen(float freeFallM);

// Ist der Aufprall tödlich? ImpactDamage(...) >= health. health <= 0 zählt als schon tot (true).
bool IsDeadlyImpact(float freeFallM, bool parachuteOpened, float health = kPlayerHealth);
