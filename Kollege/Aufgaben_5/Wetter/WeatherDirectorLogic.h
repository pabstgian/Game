// WeatherDirectorLogic.h
// SEILSCHAFT: Wetter-Regie (Schritt 10.6, optional). Sturm abhängig von Höhe und Schwierigkeit, Naturgefahren
// (Steinschlag, Eisbruch, Lawine) nie unfair gehäuft. Unten ruhiger, oben härter.
// Reines C++17 ohne Unreal-Abhängigkeit. Ohne Zustand: der Zustand der Gefahren (HazardState) wird übergeben und
// neu zurückgegeben.
//
// Sturmdauer über ScaledStormDuration aus Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h (Faktor SturmDauer).
// Häufigkeit der Gefahren nach Höhe, Tageszeit und Sturm: HazardChancePerMinute (Entscheid nach Übergabe 5).
// Beben kommen nie zufällig, nur aus der Story oder vom Endgegner. Wo genau eine Gefahr niedergeht
// (Steinschlag-Zonen usw.), setzt Gian im Level.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

// Sturm-Chance pro Minute: 0 unter 2800 m (Wolkendecke oben), dann linear bis 4 % auf 4350 m (Gipfel),
// mal SturmHaeufigkeit. Ein Test prüft, dass die Höhen gleich kCloudTopM und kSummitAltitudeM aus ColdLogic sind.
constexpr float kStormFromAltitudeM = 2800.0f;
constexpr float kStormFullAltitudeM = 4350.0f;
constexpr float kStormMaxChancePerMin = 0.04f;
constexpr float kSecondsPerMinute = 60.0f;

// Sturmdauer auf Normal (3 min), mal SturmDauer
constexpr float kStormBaseDurationS = 180.0f;

// Gefahren
constexpr int kMaxSimultaneousHazards = 2;      // höchstens 2 gleichzeitig ...
constexpr float kHazardPauseS = 60.0f;          // ... danach 60 s Pause
constexpr float kRespawnHazardProtectionS = 30.0f;  // kein Ereignis in den ersten 30 s nach einem Respawn

// Ein Rest der Pause unter 1 ms zählt als abgelaufen (Rundung, wenn viele kleine dt abgezogen werden)
constexpr float kHazardTimerTolerance = 1e-3f;

// Häufigkeit der Gefahren (Startwerte, Entscheid nach Übergabe 5). Chance pro Minute Echtzeit.
constexpr float kRockfallChancePerMin = 0.06f;    // Steinschlag unter kIceZoneFromM
constexpr float kIceBreakChancePerMin = 0.04f;    // Eisbruch ab kIceZoneFromM
constexpr float kAvalancheChancePerMin = 0.02f;   // Lawine ab kAvalancheFromM
constexpr float kIceZoneFromM = 3100.0f;          // Eiswand beginnt (Berg_Plan.md)
constexpr float kAvalancheFromM = 2800.0f;        // Gletscherterrasse beginnt (Berg_Plan.md)

// Tageszeit in Spielstunden (0 bis 24). Wärme am Tag löst Steine und Eis.
constexpr float kRockfallPeakStartH = 13.0f;      // Steinschlag × kHazardPeakFactor von 13 bis 18 Uhr
constexpr float kRockfallPeakEndH = 18.0f;
constexpr float kIceBreakPeakStartH = 10.0f;      // Eisbruch × kHazardPeakFactor von 10 bis 17 Uhr
constexpr float kIceBreakPeakEndH = 17.0f;
constexpr float kHazardPeakFactor = 1.5f;
constexpr float kHazardNightFactor = 0.5f;        // nachts Steinschlag und Eisbruch × 0.5
constexpr float kHazardNightStartH = 20.5f;       // = kNightStartH aus Aufgaben_6/Tageszeit/DayTimeLogic.h (Test)
constexpr float kHazardNightEndH = 5.5f;          // = kDawnStartH aus DayTimeLogic.h (Test)
constexpr float kHazardHoursPerDay = 24.0f;

// Lawine nach einem Sturm: × 3 für 30 min Echtzeit nach dem Ende des Sturms
constexpr float kAvalancheAfterStormFactor = 3.0f;
constexpr float kAvalancheAfterStormS = 1800.0f;
constexpr float kNoStormYet = -1.0f;              // secondsSinceStormEnd negativ: noch kein Sturm vorbei

static_assert(kStormFromAltitudeM < kStormFullAltitudeM, "Wetter: Sturm muss unter der vollen Höhe beginnen");
static_assert(kRockfallPeakStartH < kRockfallPeakEndH && kIceBreakPeakStartH < kIceBreakPeakEndH &&
                  kHazardNightEndH < kIceBreakPeakStartH && kRockfallPeakEndH < kHazardNightStartH,
              "Wetter: Spitzenzeiten liegen am Tag");

// ---- Sturm -----------------------------------------------------------------

// Chance pro Minute, dass ein Sturm beginnt: 0 bis 2800 m, linear bis 0.04 auf 4350 m, darüber 0.04,
// mal SturmHaeufigkeit (negativ zählt als 0). NaN-Höhe: 0. Beispiel Normal, 3575 m: 0.02.
float StormChancePerMinute(float altitudeM, const DifficultyRow& d);

// Chance für einen Abschnitt von intervalS Sekunden: 1 − (1 − Chance pro Minute)^(intervalS / 60).
// Bei 60 s genau die Chance pro Minute. So ist es egal, wie oft das Spiel fragt. Negativ und NaN: 0.
float StormChanceForInterval(float altitudeM, const DifficultyRow& d, float intervalS);

// Beginnt jetzt ein Sturm? random01 < StormChanceForInterval(...). Ohne vierten Wert: einmal pro Minute fragen.
// Während ein Sturm läuft, fragt das Spiel nicht.
bool StormStarts(float altitudeM, const DifficultyRow& d, float random01, float intervalS = kSecondsPerMinute);

// Sturmdauer in Sekunden: 3 min × SturmDauer (Normal 180 s, Expedition 270 s, Einsteiger 144 s).
float StormDurationS(const DifficultyRow& d);

// ---- Gefahren (Steinschlag, Eisbruch, Lawine) ------------------------------
// Höchstens 2 gleichzeitig. Waren 2 gleichzeitig aktiv, kommt keine neue, bis beide vorbei sind, und danach
// 60 s Pause. In den ersten 30 s nach einem Respawn kommt keine.

enum class Hazard { Rockfall, IceBreak, Avalanche };

struct HazardState {
    int active = 0;            // laufende Gefahren
    float pauseLeft = 0.0f;    // Pause nach 2 gleichzeitigen
    bool hadTwo = false;       // seit der letzten Pause waren 2 gleichzeitig aktiv
};

// Darf jetzt eine Gefahr beginnen? Weniger als 2 aktiv, keine Pause, nicht nach 2 gleichzeitigen, und mindestens
// 30 s seit dem letzten Respawn (secondsSinceRespawn: Zeit seit dem letzten Respawn im Team; noch nie: gross wählen).
bool CanStartHazard(const HazardState& s, float secondsSinceRespawn);

// Eine Gefahr beginnt (das Spiel ruft das nur, wenn CanStartHazard true war). Bei 2 aktiven: hadTwo = true.
HazardState HazardStarted(HazardState s);

// Eine Gefahr ist vorbei. Sind danach keine mehr aktiv und waren es vorher 2 gleichzeitig: 60 s Pause.
HazardState HazardEnded(HazardState s);

// Zeit vergeht: die Pause läuft ab. Negativ und NaN zählen als 0.
HazardState HazardTick(HazardState s, float dt);

// ---- Häufigkeit der Gefahren -----------------------------------------------
// Das Spiel fragt pro Gefahr HazardStarts und startet sie nur, wenn auch CanStartHazard true ist.

// Chance pro Minute, dass die Gefahr beginnt:
// - Steinschlag: 0.06 unter 3100 m, darüber 0. × 1.5 von 13 bis 18 Uhr, × 0.5 nachts (20:30 bis 05:30).
// - Eisbruch: 0.04 ab 3100 m, darunter 0. × 1.5 von 10 bis 17 Uhr, × 0.5 nachts.
// - Lawine: 0.02 ab 2800 m, darunter 0. × 3, wenn ein Sturm vor weniger als 30 min zu Ende ging
//   (0 <= secondsSinceStormEnd < 1800). Tageszeit egal.
// hours wird auf 0..24 gebracht (25 = 1 Uhr), NaN zählt als Mittag ohne Faktor (1.0). NaN-Höhe: 0.
float HazardChancePerMinute(Hazard h, float altitudeM, float hours, float secondsSinceStormEnd = kNoStormYet);

// Chance für einen Abschnitt von intervalS Sekunden, gleiche Formel wie StormChanceForInterval. Negativ und NaN: 0.
float HazardChanceForInterval(Hazard h, float altitudeM, float hours, float intervalS,
                              float secondsSinceStormEnd = kNoStormYet);

// Beginnt jetzt die Gefahr? random01 < HazardChanceForInterval(...). NaN: false.
bool HazardStarts(Hazard h, float altitudeM, float hours, float random01, float intervalS = kSecondsPerMinute,
                  float secondsSinceStormEnd = kNoStormYet);
