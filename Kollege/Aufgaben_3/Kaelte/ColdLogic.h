// ColdLogic.h
// SEILSCHAFT: Kälte-System (Schritt 10.4). Kälte spürt man ohne Anzeige.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Modell (Startwerte aus Übergabe 3):
//  - Körperwärme von 0 (erfroren) bis 100 (warm), Start 100.
//  - Kälte-Wert aus Höhe, Nacht, Wind, Sturm, Schatten, Nässe, minus Sonne (nie unter 0).
//  - Auskühlen pro Sekunde = Kälte * 1.0 * Jacke (0.6) * Schwierigkeit (Auskuehlen aus DT_Schwierigkeit.csv).
//  - Lagerfeuer und Biwakschachtel wärmen statt auszukühlen. Tee wärmt sofort.
//  - Wirkungen nach Körperwärme: steife Finger, Zielwackeln, Erfrierung.
// Wie das Spiel Sonne, Schatten, Nässe usw. erkennt, entscheidet Gian in Unreal.
#pragma once

// ---- Einstellbare Werte (Startwerte) ----------------------------------------

// Höhe: bis kColdStartAltitudeM keine Kälte, dann linear bis kAltitudeColdAtSummit am Gipfel
constexpr float kColdStartAltitudeM = 2500.0f;   // Wolkendecke (Berg_Plan.md)
constexpr float kSummitAltitudeM = 4350.0f;      // Gipfel (Berg_Plan.md)
constexpr float kAltitudeColdAtSummit = 1.0f;

// Zuschläge zum Kälte-Wert
constexpr float kNightCold = 0.3f;
constexpr float kWindCold = 0.3f;     // mal Windstärke 0..1
constexpr float kStormCold = 0.6f;
constexpr float kShadeCold = 0.2f;
constexpr float kWetCold = 0.3f;
constexpr float kSunWarmth = 0.3f;    // wird abgezogen, der Kälte-Wert bleibt aber mindestens 0

// Körperwärme
constexpr float kMinWarmth = 0.0f;
constexpr float kMaxWarmth = 100.0f;
constexpr float kStartWarmth = 100.0f;

// Auskühlen und Wärmen pro Sekunde
constexpr float kCoolingPerColdPerSec = 1.0f;   // Auskühlen = Kälte * dieser Wert * Faktoren
constexpr float kJacketCoolingFactor = 0.6f;    // Daunenjacke
constexpr float kFireWarmingPerSec = 10.0f;     // Lagerfeuer
constexpr float kShelterWarmingPerSec = 5.0f;   // Biwakschachtel

// Tee: so viel Wärme sofort, eine Portion pro Aufruf
constexpr float kTeaWarmth = 30.0f;

// Wirkungen
constexpr float kStiffFingersBelow = 40.0f;            // ohne Handschuhe
constexpr float kStiffFingersBelowWithGloves = 25.0f;  // mit Handschuhen werden die Finger später steif
constexpr float kFrostbiteBelow = 15.0f;
constexpr float kStiffStaminaMultiplier = 1.2f;
constexpr float kStiffAimMultiplier = 1.3f;
constexpr float kGlovesAimMultiplier = 1.1f;           // Handschuhe: immer etwas ungenauer
constexpr float kFrostbiteDamagePerSec = 1.0f;
constexpr float kNoEffect = 1.0f;                      // Faktor ohne Wirkung

static_assert(kColdStartAltitudeM < kSummitAltitudeM, "Kälte: Gipfel muss über der Wolkendecke liegen");
static_assert(kFrostbiteBelow <= kStiffFingersBelowWithGloves && kStiffFingersBelowWithGloves <= kStiffFingersBelow,
              "Kälte: Schwellen müssen absteigen (steif ohne Handschuhe, steif mit Handschuhen, Erfrierung)");

// ---- Typen -----------------------------------------------------------------

struct ColdInputs {
    float altitudeM;
    bool night;
    float wind01;       // 0..1
    bool storm;
    bool shade;
    bool wet;
    bool inSun;
    bool jacket;
    bool gloves;
    bool nearFire;      // Lagerfeuer
    bool inShelter;     // Biwakschachtel
};

struct ColdEffects {
    float staminaCostMultiplier;  // 1.0 = normal
    float aimShakeMultiplier;     // 1.0 = normal
    float frostbiteDamagePerSec;  // 0 = keine Erfrierung
};

// ---- Schnittstelle ---------------------------------------------------------

// Kälte-Wert (0 oder mehr). Höhe über dem Gipfel zählt wie der Gipfel. wind01 wird auf 0..1 begrenzt.
// jacket, gloves, nearFire und inShelter ändern den Kälte-Wert nicht, nur das Auskühlen bzw. die Wirkungen.
float Coldness(const ColdInputs& in);

// Körperwärme nach dt Sekunden, immer zwischen 0 und 100.
// Am Lagerfeuer +10/s, in der Biwakschachtel +5/s, jeweils statt Auskühlen. Beides zusammen zählt wie
// das Lagerfeuer (die Werte addieren sich nicht).
// Sonst: minus Coldness * kCoolingPerColdPerSec * (Jacke ? 0.6 : 1) * difficultyColdMultiplier * dt.
// Negative dt oder Faktoren zählen als 0. Handschuhe ändern das Auskühlen nicht.
float WarmthAfter(float warmth, const ColdInputs& in, float dt, float difficultyColdMultiplier);

// Eine Portion Tee: +30 sofort, höchstens bis 100.
float DrinkTea(float warmth);

// Wirkungen nach Körperwärme:
//  - unter 40 (mit Handschuhen erst unter 25): steife Finger, Ausdauer * 1.2, Zielwackeln * 1.3
//  - Handschuhe immer: Zielwackeln * 1.1 (zusätzlich)
//  - unter 15: Erfrierung, 1 Schaden pro Sekunde
// Zwischen 40 und 60 gibt es hier keine Wirkung. Sichtbare Zeichen (Atem, Zittern) macht Gian.
ColdEffects GetColdEffects(float warmth, bool gloves);
