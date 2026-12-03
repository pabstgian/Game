// GliderLogic.h
// SEILSCHAFT: Gleitschirm (Schritt 8.14). Selten und wertvoll: bei einem Sturz öffnen und zu einer anderen Stelle der
// Wand gleiten. Wind beeinflusst den Flug. Landen geht nur auf einem Vorsprung oder dem Boden; wer die Wand trifft,
// nimmt Schaden und der Schirm ist kaputt. Wiederverwendbar: nach einem Flug muss er erst im Lager zusammengelegt
// werden.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand: das Spiel hält pro Schirm selbst fest, ob
// er zusammengelegt ist (packed) und wie abgenutzt er ist (wear, 0 = neu bis 1 = kaputt, kNewWear und kBrokenWear aus
// Kollege/Aufgaben_4/Abnutzung/WearLogic.h). Ein gefundener Schirm ist zusammengelegt und neu.
// NaN-Abnutzung zählt hier wie in WearLogic.h (WearAfterUse, Repair) als neu (0), damit dieselbe Grösse überall gleich
// gilt.
//
// Ablauf im Spiel:
//   1. Sturz: CanOpenGlider(freierFall, LuftDarunter, packed, wear). Ist es true, kann der Spieler den Schirm öffnen.
//      Ab dann ist er nicht mehr zusammengelegt (packed = false).
//   2. Flug, jedes Bild: waagrecht GlideForwardSpeed(Wind) in Flugrichtung, senkrecht kGliderSinkRateMps nach unten.
//      Vorschau (z.B. Landepunkt anzeigen): GlideTime(Höhe) und GlideDistance(Höhe, Wind). Beide können +unendlich
//      sein (Höhe +unendlich = kein Boden gefunden, Wind +unendlich): das Spiel begrenzt Höhe, Wind und Vorschau
//      selbst (z.B. auf die Länge des Traces nach unten).
//   3. Landung: LandGlider(Fläche, wear) gibt Schaden und neue Abnutzung. wear ist Pflicht (kein Standardwert).
//   4. Wiederverwenden: erst im Lager zusammenlegen (CanRepackGlider, dauert kGliderRepackTimeS), dann packed = true.
//
// Wind: windAlongMps ist der Anteil des Windes entlang der Flugrichtung (in Unreal z.B. das Skalarprodukt aus dem
// waagrechten Windvektor und der waagrechten Flugrichtung). Positiv = Rückenwind, negativ = Gegenwind. Wind quer zur
// Flugrichtung wird hier nicht berücksichtigt (kein seitliches Abdriften).
// Einheiten: Meter, Sekunden, Meter pro Sekunde, Schaden in Lebenspunkten.
#pragma once

#include "../../Aufgaben_4/Abnutzung/WearLogic.h"

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

constexpr const char* kGliderItemName = "Gleitschirm";   // Row Name in DT_Items.csv

// Öffnen: frühestens nach kGliderMinFreeFallM freiem Fall und mit mindestens kGliderMinClearanceM Luft darunter
constexpr float kGliderMinFreeFallM = 6.0f;      // Meter freier Fall seit Beginn des Sturzes (wie der Notfallschirm)
constexpr float kGliderMinClearanceM = 20.0f;    // Meter bis zum nächsten Vorsprung oder Boden unter dem Spieler

// Flug
constexpr float kGliderSinkRateMps = 2.0f;           // sinkt so viele m/s, mit und ohne Wind
constexpr float kGliderForwardSpeedMps = 12.0f;      // fliegt so viele m/s vorwärts, ohne Wind
constexpr float kGliderMinForwardSpeedMps = 0.0f;    // Gegenwind bremst höchstens bis hier, rückwärts geht es nie
constexpr float kGliderGlideRatio = kGliderForwardSpeedMps / kGliderSinkRateMps;   // Gleitzahl 6 (m vorwärts pro m Höhe)

// Wand-Treffer
constexpr float kGliderWallImpactDamage = 20.0f;      // Lebenspunkte
constexpr float kGliderWallImpactWear = kBrokenWear;   // Abnutzung danach: 1.0, der Schirm ist kaputt

// Zusammenlegen, nur im Lager
constexpr float kGliderRepackTimeS = 60.0f;

static_assert(kGliderMinFreeFallM >= 0.0f && kGliderMinClearanceM >= 0.0f,
              "Gleitschirm: Mindest-Fall und Mindest-Luft dürfen nicht negativ sein");
static_assert(kGliderSinkRateMps > 0.0f, "Gleitschirm: der Schirm muss sinken (sonst endet der Flug nie)");
static_assert(kGliderMinForwardSpeedMps >= 0.0f && kGliderForwardSpeedMps > kGliderMinForwardSpeedMps,
              "Gleitschirm: ohne Wind fliegt der Schirm vorwärts, mit Gegenwind nie rückwärts");
static_assert(kGliderWallImpactDamage >= 0.0f, "Gleitschirm: Schaden darf nicht negativ sein");
static_assert(kGliderWallImpactWear >= kBrokenWear, "Gleitschirm: ein Wand-Treffer macht den Schirm kaputt");
static_assert(kGliderRepackTimeS > 0.0f, "Gleitschirm: Zusammenlegen braucht Zeit");

// ---- Typen -----------------------------------------------------------------

// Fläche, die der Schirm am Ende des Flugs berührt
enum class GliderSurface { Ledge, Ground, Wall };

// Ergebnis von LandGlider
struct GliderLanding {
    bool landed = false;   // true = kontrolliert gelandet (Vorsprung oder Boden), false = gegen die Wand
    float damage = 0.0f;   // Schaden in Lebenspunkten
    float wear = kNewWear; // Abnutzung des Schirms danach, 0 bis 1
};

// ---- Schnittstelle ---------------------------------------------------------

// Kann der Gleitschirm jetzt aufgehen? Alles muss stimmen:
//   freeFallM >= 6        Meter freier Fall seit Beginn des Sturzes (inklusiv: genau 6 m reicht, 5.99 m nicht)
//   clearanceBelowM >= 20 Meter Luft bis zum nächsten Vorsprung oder Boden darunter (inklusiv: genau 20 m reicht)
//   packed                zusammengelegt (gefunden: ja; nach jedem Flug: nein, bis er im Lager zusammengelegt wurde)
//   nicht kaputt          !GliderBroken(wear), also wear < 1 (negative Abnutzung, −unendlich und NaN zählen wie neu)
// NaN in freeFallM oder clearanceBelowM: false. +unendlich bei Fall oder Luft zählt als genug (z.B. kein Boden
// gefunden), −unendlich und negative Werte als zu wenig.
bool CanOpenGlider(float freeFallM, float clearanceBelowM, bool packed = true, float wear = kNewWear);

// Flugdauer in Sekunden von heightM Metern über der Landefläche bis zur Landung: heightM / 2 m/s (120 m → 60 s,
// 20 m → 10 s). Der Wind ändert die Dauer nicht, er wirkt nur waagrecht.
// 0, negative Höhe, −unendlich und NaN: 0. +unendlich (kein Boden gefunden, siehe CanOpenGlider): +unendlich, der
// Flug endet nie; das Spiel begrenzt die Vorschau. Der grösste float (etwa 3.4 × 10^38 m) gibt etwa 1.7 × 10^38 s.
float GlideTime(float heightM);

// Vorwärts-Tempo in m/s: max(12 + windAlongMps, 0). Ohne Wind 12, 3 m/s Rückenwind (+3) → 15, 3 m/s Gegenwind (−3)
// → 9. Ab 12 m/s Gegenwind (−12, inklusiv) → 0: der Schirm steht in der Luft und sinkt senkrecht, rückwärts geht es nie.
// ±unendlich läuft durch dieselbe Formel: −unendlich → 0, +unendlich → +unendlich (das Spiel sollte den Wind auf
// sinnvolle Werte begrenzen). Nur windAlongMps NaN zählt als kein Wind (Ergebnis 12).
// Nie negativ und nie NaN; mehr Rückenwind gibt nie weniger Tempo.
float GlideForwardSpeed(float windAlongMps);

// Gleitstrecke waagrecht in Metern: GlideForwardSpeed(windAlongMps) × GlideTime(heightM).
// 120 m ohne Wind → 720 m, mit 3 m/s Rückenwind → 900 m, mit 3 m/s Gegenwind → 540 m, ab 12 m/s Gegenwind → 0 m.
// Randfälle wie dort: Höhe 0, negativ, −unendlich oder NaN → 0 m; Wind −unendlich → 0 m; Wind NaN → wie kein Wind.
// Ist das Tempo 0 oder die Zeit 0, kommt immer 0 m heraus, auch wenn der andere Faktor +unendlich ist (Höhe
// +unendlich mit Gegenwind ab 12 → 0 m, Höhe 0 mit Wind +unendlich → 0 m). Sonst Tempo × Zeit: Höhe oder Wind
// +unendlich → +unendlich. Nie negativ und nie NaN; mehr Höhe oder mehr Rückenwind gibt nie eine kürzere Strecke.
// Wäre die Strecke grösser als der grösste float (etwa 3.4 × 10^38, auch bei unsinnig grossen endlichen Werten wie
// 10^20 m Höhe und 10^20 m/s Wind), kommt ebenfalls +unendlich heraus.
float GlideDistance(float heightM, float windAlongMps);

// Schaden in Lebenspunkten, wenn der Schirm die Wand trifft: 20 (kGliderWallImpactDamage).
float WallImpactDamage();

// Abnutzung des Schirms nach einem Wand-Treffer: 1.0, also kaputt (kGliderWallImpactWear).
float WallImpactWear();

// Ist der Schirm kaputt? wear >= 1 (inklusiv), auch +unendlich. Negative Werte, −unendlich und NaN zählen als neu
// (nicht kaputt), NaN wie in WearLogic.h.
bool GliderBroken(float wear);

// Ende des Flugs. Landen geht nur auf einem Vorsprung oder dem Boden:
//   Ledge, Ground: landed = true, damage = 0, wear bleibt (auf 0..1 begrenzt; NaN → 0, also neu, wie WearLogic.h)
//   Wall:          landed = false, damage = 20 (WallImpactDamage), wear = 1.0 (WallImpactWear, kaputt)
// Unbekannter GliderSurface-Wert: wie Wall (nur Vorsprung und Boden sind Landeflächen).
// wear ist Pflicht, ohne Standardwert: sonst würde ein abgenutzter Schirm bei der Landung still wieder neu.
// Was nach dem Wand-Treffer passiert (Festkrallen oder weiter fallen), entscheidet das Spiel.
// Nach jeder Landung ist der Schirm nicht mehr zusammengelegt (packed = false, siehe CanRepackGlider).
GliderLanding LandGlider(GliderSurface surface, float wear);

// Darf der Schirm jetzt zusammengelegt werden? Nur im Lager: inCamp. Das Zusammenlegen dauert kGliderRepackTimeS
// (60 s), danach ist er wieder packed = true. Ein kaputter Schirm lässt sich auch zusammenlegen, öffnet aber nicht
// (CanOpenGlider prüft die Abnutzung). Ob man ihn reparieren kann (Repair aus WearLogic.h), entscheidet das Spiel.
bool CanRepackGlider(bool inCamp);
