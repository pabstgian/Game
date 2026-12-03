// ColdLogic.h
// SEILSCHAFT: Kälte-System (Schritt 10.4). Kälte spürt man ohne Anzeige.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Modell (Startwerte aus Übergabe 3, mit den Korrekturen aus Übergabe 4, A3 bis A7):
//  - Körperwärme von 0 (erfroren) bis 100 (warm), Start 100.
//  - Kälte-Wert aus Höhe, Nacht, Wind, Sturm, Schatten, Nässe, minus Sonne (nie unter 0).
//    Nacht, Schatten und Nässe wirken unter den Wolken nur zu 25 %. Der Sturm enthält den Wind.
//  - Auskühlen pro Sekunde = Kälte * 0.5 * Jacken-Faktor * Schwierigkeit (Auskuehlen aus DT_Schwierigkeit.csv).
//  - Wärmen statt Auskühlen: Lagerfeuer, Biwakschachtel, Sonne bei Kälte 0. Nur die stärkste zählt.
//    Tee wärmt sofort.
//  - Wirkungen nach Körperwärme: Kälte-Stufe 0 bis 3, steife Finger, Zielwackeln, Erfrierung.
// Wie das Spiel Sonne, Schatten, Nässe usw. erkennt, entscheidet Gian in Unreal.
#pragma once

// ---- Einstellbare Werte (Startwerte) ----------------------------------------

// Höhe: bis kColdStartAltitudeM keine Kälte, dann linear bis kAltitudeColdAtSummit am Gipfel
constexpr float kColdStartAltitudeM = 2500.0f;   // Wolkendecke (Berg_Plan.md)
constexpr float kSummitAltitudeM = 4350.0f;      // Gipfel (Berg_Plan.md)
constexpr float kAltitudeColdAtSummit = 1.0f;

// Zuschläge zum Kälte-Wert
constexpr float kNightCold = 0.3f;
constexpr float kWindCold = 0.3f;     // mal Windstärke 0..1, zählt nicht bei Sturm (der Sturm enthält den Wind)
constexpr float kStormCold = 0.6f;
constexpr float kShadeCold = 0.2f;
constexpr float kWetCold = 0.3f;
constexpr float kSunWarmth = 0.3f;    // wird abgezogen, der Kälte-Wert bleibt aber mindestens 0

// Nacht, Schatten und Nässe: unter kCloudBottomM nur zu kBelowCloudsShare, dann linear bis 100 % bei kCloudTopM
constexpr float kCloudBottomM = 2500.0f;  // Wolkendecke unten (Berg_Plan.md)
constexpr float kCloudTopM = 2800.0f;     // Wolkendecke oben (Berg_Plan.md)
constexpr float kBelowCloudsShare = 0.25f;

// Körperwärme
constexpr float kMinWarmth = 0.0f;
constexpr float kMaxWarmth = 100.0f;
constexpr float kStartWarmth = 100.0f;

// Auskühlen und Wärmen pro Sekunde
constexpr float kCoolingPerColdPerSec = 0.5f;   // Auskühlen = Kälte * dieser Wert * Faktoren
constexpr float kFireWarmingPerSec = 10.0f;     // Lagerfeuer
constexpr float kShelterWarmingPerSec = 5.0f;   // Biwakschachtel
constexpr float kSunWarmingPerSec = 2.0f;       // Sonne, nur bei Kälte 0

// Jacken-Faktor fürs Auskühlen (ColdInputs::jacketFactor)
constexpr float kNoJacket = 1.0f;
constexpr float kDownJacket = 0.6f;       // Daunenjacke
constexpr float kFeatherJacket = 0.45f;   // Federjacke, wird im Lager hergestellt (Kollege/Aufgaben_4/Herstellen)

// Tee: so viel Wärme sofort, eine Portion pro Aufruf
constexpr float kTeaWarmth = 30.0f;

// Wirkungen
constexpr float kFreezingBelow = 60.0f;                // frierend (Stufe 1)
constexpr float kStiffFingersBelow = 40.0f;            // ohne Handschuhe
constexpr float kStiffFingersBelowWithGloves = 25.0f;  // mit Handschuhen werden die Finger später steif
constexpr float kFrostbiteBelow = 15.0f;
constexpr float kStiffStaminaMultiplier = 1.2f;
constexpr float kStiffAimMultiplier = 1.3f;
constexpr float kGlovesAimMultiplier = 1.1f;           // Handschuhe: immer etwas ungenauer
constexpr float kFrostbiteDamagePerSec = 1.0f;
constexpr float kNoEffect = 1.0f;                      // Faktor ohne Wirkung

// Kälte-Stufen für die sichtbaren Effekte (macht Gian in Unreal)
constexpr int kStageWarm = 0;          // ab 60
constexpr int kStageFreezing = 1;      // unter 60: Atemdampf, Zittern, Frost am Rand
constexpr int kStageStiffFingers = 2;  // steife Finger: Hände rötlich, dann bläulich
constexpr int kStageFrostbite = 3;     // unter 15: Erfrierung

static_assert(kColdStartAltitudeM < kSummitAltitudeM, "Kälte: Gipfel muss über der Wolkendecke liegen");
static_assert(kCloudBottomM < kCloudTopM, "Kälte: Wolkendecke oben muss über unten liegen");
static_assert(kFrostbiteBelow <= kStiffFingersBelowWithGloves && kStiffFingersBelowWithGloves <= kStiffFingersBelow &&
                  kStiffFingersBelow <= kFreezingBelow,
              "Kälte: Schwellen müssen absteigen (frierend, steif ohne Handschuhe, steif mit Handschuhen, Erfrierung)");
static_assert(kFireWarmingPerSec >= kShelterWarmingPerSec && kShelterWarmingPerSec >= kSunWarmingPerSec,
              "Kälte: Reihenfolge der Wärmequellen (Feuer, Biwakschachtel, Sonne) ist im Code so angenommen");

// ---- Typen -----------------------------------------------------------------

// Mit Standardwerten, damit ColdInputs{} "Tag, windstill, trocken, ohne Jacke" bedeutet
// (ohne sie wäre jacketFactor 0, also gar kein Auskühlen).
struct ColdInputs {
    float altitudeM = 0.0f;
    bool night = false;
    float wind01 = 0.0f;              // 0..1
    bool storm = false;
    bool shade = false;
    bool wet = false;
    bool inSun = false;
    float jacketFactor = kNoJacket;   // kNoJacket, kDownJacket oder kFeatherJacket
    bool gloves = false;
    bool nearFire = false;            // Lagerfeuer
    bool inShelter = false;           // Biwakschachtel
};

struct ColdEffects {
    float staminaCostMultiplier;  // 1.0 = normal
    float aimShakeMultiplier;     // 1.0 = normal
    float frostbiteDamagePerSec;  // 0 = keine Erfrierung
    int stage;                    // kStageWarm .. kStageFrostbite
};

// ---- Schnittstelle ---------------------------------------------------------

// Kälte-Wert (0 oder mehr):
//   Höhe (0 bis 2500 m, dann linear bis 1.0 am Gipfel; darüber wie am Gipfel)
// + Anteil * (Nacht 0.3 + Schatten 0.2 + nass 0.3), Anteil 0.25 unter 2500 m, linear bis 1.0 bei 2800 m
// + Sturm 0.6, sonst Wind 0.3 * wind01 (wind01 auf 0..1 begrenzt)
// - Sonne 0.3
// jacketFactor, gloves, nearFire und inShelter ändern den Kälte-Wert nicht, nur das Auskühlen bzw. die Wirkungen.
float Coldness(const ColdInputs& in);

// Körperwärme nach dt Sekunden, immer zwischen 0 und 100.
// Wärmen statt Auskühlen, nur die stärkste Quelle zählt: Lagerfeuer +10/s, Biwakschachtel +5/s,
// Sonne +2/s (nur wenn Coldness = 0).
// Sonst: minus Coldness * kCoolingPerColdPerSec * jacketFactor * difficultyColdMultiplier * dt.
// Ohne Wärmequelle und bei Kälte 0 bleibt die Wärme gleich.
// Negative dt oder Faktoren (auch jacketFactor) zählen als 0. Handschuhe ändern das Auskühlen nicht.
float WarmthAfter(float warmth, const ColdInputs& in, float dt, float difficultyColdMultiplier);

// Eine Portion Tee: +30 sofort, höchstens bis 100.
float DrinkTea(float warmth);

// Wirkungen nach Körperwärme (Werte ausserhalb 0..100 werden begrenzt, NaN zählt als 0):
//  - unter 40 (mit Handschuhen erst unter 25): steife Finger, Ausdauer * 1.2, Zielwackeln * 1.3
//  - Handschuhe immer: Zielwackeln * 1.1 (zusätzlich)
//  - unter 15: Erfrierung, 1 Schaden pro Sekunde
// stage: 0 ab 60, 1 unter 60, 2 bei steifen Fingern, 3 unter 15. Die sichtbaren Effekte dazu macht Gian.
ColdEffects GetColdEffects(float warmth, bool gloves);
