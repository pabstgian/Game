// DayTimeLogic.h
// SEILSCHAFT: Tageszeit und Sonne (Schritte 7.3 und 10.6). Die Uhr läuft (1 Spieltag = 60 min Echtzeit), die Sonne
// wandert, die Phasen Nacht, Morgengrauen, Tag und Abend wechseln. Im Lager kann man bis zum Morgen rasten, am Gipfel
// wird die Uhr auf 05:50 gestellt, damit der Sonnenaufgang kommt (Story).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: das Spiel hält die Uhrzeit selbst und gibt
// sie jedes Mal mit.
//
// Uhrzeit immer in Stunden als Kommazahl, 0 bis unter 24 (13.5 = 13:30). Jede Funktion, die eine Uhrzeit nimmt,
// normiert sie zuerst mit NormalizeHours (25 → 1, −1 → 23, NaN und ±unendlich → 0). Dauern werden nicht normiert
// (realSeconds bei AdvanceTime, gameHours bei GameHoursToRealSeconds: 25 h ergeben 3750 s, nicht 150 s; negative
// Dauern zählen als 0). SkipToMorning braucht die Uhrzeit nicht. Der Sturm (Wetter-Regie) verdrängt nur die Sonne,
// die Uhr läuft weiter. Die Sonnenhöhe ist auch die Quelle für die Schneeblindheit (Kollege/Claude_1).
#pragma once

#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

// Uhr
constexpr float kHoursPerDay = 24.0f;       // Uhrzeit 0 bis unter 24 h
constexpr float kMinutesPerHour = 60.0f;
constexpr float kSecondsPerHour = 3600.0f;
constexpr float kGameTimeScale = 24.0f;     // Spielsekunden pro echter Sekunde (1 Spieltag = 60 min Echtzeit)
constexpr float kGameHoursPerRealSecond = kGameTimeScale / kSecondsPerHour;           // 1/150 h = 24 s Spielzeit
constexpr float kRealSecondsPerGameDay = kHoursPerDay * kSecondsPerHour / kGameTimeScale;  // 3600 s = 60 min
constexpr float kStartTimeH = 4.5f;         // 04:30, das Intro endet im Mondlicht, kurz vor dem Morgengrauen

// Sonne: zwischen Auf- und Untergang kSunMaxElevationDeg × sin(π × (t − 6) / 14), höchster Stand um 13:00
constexpr float kSunriseH = 6.0f;                 // 06:00
constexpr float kSunsetH = 20.0f;                 // 20:00
constexpr float kSunNoonH = 0.5f * (kSunriseH + kSunsetH);  // 13:00, höchster Sonnenstand (Mitte des Bogens)
constexpr float kSunMaxElevationDeg = 40.0f;      // Grad über dem Horizont
constexpr float kNightSunElevationDeg = -10.0f;   // vor Sonnenaufgang und nach Sonnenuntergang (Nacht)
constexpr float kDayTimePi = 3.14159265358979f;   // Pi (eigener Name, damit es mit anderen Headern keinen Konflikt gibt)

// Phasen in Stunden, die untere Grenze gehört jeweils zur Phase
constexpr float kDawnStartH = 5.5f;      // Morgengrauen ab 05:30
constexpr float kDayStartH = 6.5f;       // Tag ab 06:30
constexpr float kEveningStartH = 19.0f;  // Abend ab 19:00
constexpr float kNightStartH = 20.5f;    // Nacht ab 20:30 (bis 05:30)

// Rasten im Lager und Gipfel
constexpr float kMorningH = 6.0f;                                   // Rasten im Lager endet um 06:00
constexpr float kSummitSunriseH = 5.0f + 50.0f / kMinutesPerHour;   // 05:50, beim Erreichen des Gipfels

static_assert(kGameTimeScale > 0.0f, "Tageszeit: die Uhr muss vorwärts laufen");
static_assert(kStartTimeH >= 0.0f && kStartTimeH < kDawnStartH, "Tageszeit: das Spiel beginnt nachts, vor dem Morgengrauen");
static_assert(kDawnStartH < kSunriseH && kSunriseH < kDayStartH, "Tageszeit: der Sonnenaufgang liegt im Morgengrauen");
static_assert(kDayStartH < kEveningStartH && kEveningStartH < kSunsetH && kSunsetH < kNightStartH,
              "Tageszeit: der Sonnenuntergang liegt am Abend");
static_assert(kNightStartH < kHoursPerDay, "Tageszeit: die Nacht beginnt vor Mitternacht");
static_assert(kNightSunElevationDeg < 0.0f && kSunMaxElevationDeg > 0.0f,
              "Tageszeit: nachts unter dem Horizont, tagsüber darüber");
static_assert(kSummitSunriseH >= kDawnStartH && kSummitSunriseH < kSunriseH,
              "Tageszeit: am Gipfel kommt man im Morgengrauen an, kurz vor Sonnenaufgang");
static_assert(kMorningH >= 0.0f && kMorningH < kHoursPerDay, "Tageszeit: der Morgen muss eine gültige Uhrzeit sein");

// ---- Typen -----------------------------------------------------------------

enum class DayPhase { Night, Dawn, Day, Evening };

// ---- Schnittstelle ---------------------------------------------------------

// Uhrzeit auf [0, 24) h bringen: 25 → 1, 48 → 0, −1 → 23, −0 → 0. Das Ergebnis ist nie genau 24: was beim Runden auf
// 24 fallen würde (z.B. −0.0000001), wird 0 (Mitternacht). NaN, +unendlich und −unendlich: 0.
float NormalizeHours(float hours);

// Uhrzeit nach realSeconds echten Sekunden: hours + realSeconds × 24 / 3600 h, auf [0, 24) normiert
// (23.9 h + 60 s → 0.3 h, 150 s = 1 Spielstunde, 3600 s = ein ganzer Spieltag).
// Die Zeit läuft nie rückwärts: realSeconds negativ, 0, NaN oder ±unendlich lassen die Zeit stehen
// (Ergebnis = NormalizeHours(hours)). hours wird zuerst normiert (NaN und ±unendlich → 0).
// Ist das Ergebnis kleiner als NormalizeHours(hours), wurde Mitternacht überschritten (z.B. für einen Tageszähler).
// Das gilt nur für realSeconds unter 3600 (weniger als ein Spieltag); grössere Schritte können ganze Tage überspringen.
// Grosse realSeconds sind genau (gerechnet wird in double, 3600 s ergeben genau wieder dieselbe Uhrzeit).
// Hinweis float: das Ergebnis wird pro Aufruf auf float gerundet. Wer jedes Bild einen kleinen Schritt macht, sammelt
// diese Rundung auf: über einen ganzen Spieltag etwa 2 Spielminuten bei 30 Bildern pro Sekunde, 0.1 bei 60, 3 bei 120
// und 11 bei 240 (unter 1 %), bei 1000 aber 78 (5 %). Sehr kleine Schritte (z.B. in Zeitlupe) gehen so ab 16:00 ganz
// verloren: bis etwa 0.00014 s (1/7000 s) pro Aufruf bleibt die Uhr stehen, knapp darüber läuft sie fast doppelt so
// schnell (von 08:00 bis 16:00 liegt die Grenze bei etwa 1/14000 s, davor noch tiefer).
// Genau bleibt es, wenn das Spiel die echten Sekunden seit dem letzten Stellen der Uhr (Start, Rasten, Gipfel) in double
// zählt (z.B. GetWorld()->GetTimeSeconds() minus Zeitpunkt des Stellens, in UE5 double), erst beim Aufruf in float
// wandelt und jedes Bild AdvanceTime(gestellteUhrzeit, static_cast<float>(sekundenSeitdem)) aufruft: über einen
// Spieltag unter 0.001 Spielminuten daneben, auch bei kleinen Schritten. Ein float-Zähler sammelt selbst Rundung auf
// (60 Bilder pro Sekunde: etwa 1 Spielminute pro Spieltag, 144: etwa 8).
float AdvanceTime(float hours, float realSeconds);

// Sonnenhöhe in Grad über dem Horizont: für 06:00 <= t <= 20:00 (beide Grenzen inklusiv) 40 × sin(π × (t − 6) / 14),
// also 0 um 06:00 und um 20:00 (genau 0), 28.28 um 09:30, 40 um 13:00. Sonst −10 (Nacht, sprunghaft).
// Der Verlauf ist genau symmetrisch um 13:00. Werte immer zwischen −10 und 40. NaN und ±unendlich wie 00:00: −10.
// Der Sturm ändert die Höhe nicht, nur die Sichtbarkeit (SunVisible).
float SunElevationDeg(float hours);

// Tagesphase, die untere Grenze gehört jeweils zur Phase:
//   Morgengrauen 05:30 <= t < 06:30, Tag 06:30 <= t < 19:00, Abend 19:00 <= t < 20:30, sonst Nacht.
// NaN und ±unendlich wie 00:00: Nacht.
DayPhase PhaseAt(float hours);

// Scheint die Sonne? Nur ohne Sturm und wenn SunElevationDeg(hours) > 0, also nicht um genau 06:00 und 20:00,
// aber schon um 06:01. Im Sturm nie. NaN und ±unendlich: false.
bool SunVisible(float hours, bool storm);

// Für die Kälte (ColdInputs in Kollege/Aufgaben_3/Kaelte/ColdLogic.h) nur ein Vorschlag, entscheiden muss Gian:
//   night = (PhaseAt(t) == DayPhase::Night), inSun = SunVisible(t, storm) && !shade
// (storm und shade wie in ColdInputs: Sturm, Spieler im Schatten). Damit zählen Morgengrauen und Abend nicht als
// Nacht, und von 05:30 bis 06:00 und von 20:00 bis 20:30 gibt es weder Nachtkälte noch Sonnenwärme.

// Darf die Gruppe im Lager bis zum Morgen rasten? Die Spieler sind die Einträge von alive (true = lebt),
// atCamp[i] = Spieler i ist im Lager. true, wenn mindestens ein Spieler lebt und jeder Lebende im Lager ist.
// Tote zählen nicht, egal wo sie sind. Fehlt für einen Lebenden der Eintrag in atCamp (atCamp kürzer), gilt er als
// nicht im Lager. Überzählige Einträge in atCamp zählen nicht. Niemand lebt oder alive leer: false.
bool CanSkipToMorning(const std::vector<bool>& atCamp, const std::vector<bool>& alive);

// Neue Uhrzeit nach dem Rasten: immer 06:00 (kMorningH), egal wann gerastet wird, auch bei NaN.
// Ob das am selben oder am nächsten Tag ist, sagt SkipEndsNextDay, wie lange gerastet wurde HoursUntilMorning.
// Ob gerastet werden darf, entscheidet CanSkipToMorning.
float SkipToMorning(float hours);

// Wie viele Spielstunden das Rasten bis 06:00 überspringt, im Bereich (0, 24]:
// vor 06:00 bis 06:00 am selben Tag (05:00 → 1), sonst bis 06:00 am nächsten Tag (21:00 → 9, genau 06:00 → 24).
// NaN und ±unendlich wie 00:00: 6. Für Kälte, Vorräte usw. während des Rastens.
float HoursUntilMorning(float hours);

// Endet das Rasten am nächsten Tag? true ab 06:00 (inklusiv) bis Mitternacht, vorher false (gleicher Tag).
// Für einen Tageszähler. NaN und ±unendlich wie 00:00: false.
bool SkipEndsNextDay(float hours);

// Uhrzeit, auf die das Spiel beim Erreichen des Gipfels stellt: 05:50 als Stunden (5.8333). Morgengrauen, die Sonne
// geht 10 Spielminuten später auf (25 s Echtzeit).
float SummitSunriseTime();

// Wie viele echte Sekunden eine Spielzeit dauert: gameHours × 150 (1 h → 150 s, 24 h → 3600 s).
// Negative Werte und NaN: 0. +unendlich (und Werte über etwa 2e36 h) ergeben +unendlich.
float GameHoursToRealSeconds(float gameHours);
