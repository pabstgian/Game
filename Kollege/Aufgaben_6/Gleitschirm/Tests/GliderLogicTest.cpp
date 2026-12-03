// GliderLogicTest.cpp
// Tests für GliderLogic (Übergabe 6, Teil E, plus Randfälle und ganze Abläufe).
// Prüft gegen die echten Dateien DT_Items.csv (Zeile Gleitschirm) und DT_Funde.csv (wo man ihn findet).
// Fehlt eine Datei, schlägt ein Check fehl.
// Aufruf: glider_test [Ordner Werte]   (Standard: ../../Vorbereitung/Werte, relativ zu Kollege/Aufgaben_6)
#include "../GliderLogic.h"
#include "../../Tests/Tables.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cmath>
#include <cstddef>
#include <limits>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();
    const float kFloatMax = std::numeric_limits<float>::max();

    // true, wenn LandGlider auch ohne Abnutzung aufgerufen werden kann (Standardwert vorhanden)
    template <typename Surface, typename = void>
    struct LandsWithoutWear : std::false_type
    {
    };
    template <typename Surface>
    struct LandsWithoutWear<Surface, std::void_t<decltype(LandGlider(std::declval<Surface>()))>> : std::true_type
    {
    };

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    std::string Describe(const GliderLanding& landing)
    {
        return std::string(landing.landed ? "gelandet" : "nicht gelandet") + ", Schaden " + ToString(landing.damage) +
               ", Abnutzung " + ToString(landing.wear);
    }

    void TestStartValues(test::Counter& c)
    {
        test::Check(c, kGliderMinFreeFallM == 6.0f && kGliderMinClearanceM == 20.0f,
                    "Öffnen frühestens nach 6 m freiem Fall, mindestens 20 m Luft darunter");
        test::Check(c, kGliderSinkRateMps == 2.0f && kGliderForwardSpeedMps == 12.0f && test::Near(kGliderGlideRatio, 6.0f),
                    "Flug: sinkt 2 m/s, 12 m/s vorwärts, Gleitzahl 6", ToString(kGliderGlideRatio));
        test::Check(c, WallImpactDamage() == 20.0f && WallImpactWear() == 1.0f && WallImpactWear() == kBrokenWear,
                    "Wand-Treffer: 20 Schaden, Abnutzung 1.0 (= kBrokenWear aus WearLogic.h)",
                    ToString(WallImpactDamage()) + " / " + ToString(WallImpactWear()));
        test::Check(c, kGliderRepackTimeS == 60.0f, "Zusammenlegen dauert 60 s");
    }

    void TestOpen(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, !CanOpenGlider(5.0f, 100.0f), "5 m freier Fall: nicht öffnen (Übergabe)");
        test::Check(c, !CanOpenGlider(8.0f, 15.0f), "8 m freier Fall, 15 m Luft: nicht öffnen (Übergabe)");
        test::Check(c, CanOpenGlider(8.0f, 30.0f), "8 m freier Fall, 30 m Luft: öffnen (Übergabe)");

        // Grenzen
        test::Check(c, CanOpenGlider(6.0f, 30.0f) && !CanOpenGlider(5.99f, 30.0f),
                    "Genau 6 m freier Fall: öffnen, 5.99 m: nicht (inklusiv)");
        test::Check(c, CanOpenGlider(8.0f, 20.0f) && !CanOpenGlider(8.0f, 19.99f),
                    "Genau 20 m Luft: öffnen, 19.99 m: nicht (inklusiv)");
        test::Check(c, !CanOpenGlider(0.0f, 100.0f) && !CanOpenGlider(-8.0f, 100.0f) && !CanOpenGlider(8.0f, -30.0f) &&
                           !CanOpenGlider(8.0f, 0.0f),
                    "0 m oder negativer Fall, 0 m oder negative Luft: nicht öffnen");

        // Zusammengelegt und Abnutzung
        test::Check(c, !CanOpenGlider(8.0f, 30.0f, false), "Nicht zusammengelegt (nach einem Flug): nicht öffnen");
        test::Check(c, !CanOpenGlider(8.0f, 30.0f, true, 1.0f) && !CanOpenGlider(8.0f, 30.0f, true, 1.5f) &&
                           !CanOpenGlider(8.0f, 30.0f, true, kInf),
                    "Kaputt (Abnutzung 1.0, mehr, +unendlich): nicht öffnen");
        test::Check(c, CanOpenGlider(8.0f, 30.0f, true, 0.99f) && CanOpenGlider(8.0f, 30.0f, true, -0.5f) &&
                           CanOpenGlider(8.0f, 30.0f, true, -kInf),
                    "Abnutzung 0.99 und negativ: öffnen (negativ zählt wie neu)");
        test::Check(c, CanOpenGlider(8.0f, 30.0f) == CanOpenGlider(8.0f, 30.0f, true, kNewWear) &&
                           !CanOpenGlider(8.0f, 15.0f, true, kNewWear),
                    "Standardwerte: zusammengelegt und neu");

        // NaN und unendlich
        test::Check(c, !CanOpenGlider(kNaN, 30.0f) && !CanOpenGlider(8.0f, kNaN) && !CanOpenGlider(kNaN, kNaN, true, kNaN),
                    "NaN bei Fall oder Luft: nicht öffnen");
        test::Check(c, CanOpenGlider(8.0f, 30.0f, true, kNaN) && !CanOpenGlider(8.0f, 15.0f, true, kNaN) &&
                           !CanOpenGlider(8.0f, 30.0f, false, kNaN),
                    "NaN-Abnutzung zählt als neu (wie WearLogic.h): öffnen, sonst gelten Luft und zusammengelegt");
        test::Check(c, CanOpenGlider(kInf, kInf) && !CanOpenGlider(-kInf, 30.0f) && !CanOpenGlider(8.0f, -kInf),
                    "+unendlich bei Fall und Luft (kein Boden gefunden): öffnen, −unendlich: nicht");
    }

    void TestGlideTime(test::Counter& c)
    {
        test::Check(c, test::Near(GlideTime(120.0f), 60.0f), "120 m Höhe: 60 s Flug (Übergabe)", ToString(GlideTime(120.0f)));
        test::Check(c, test::Near(GlideTime(20.0f), 10.0f) && test::Near(GlideTime(1.0f), 0.5f),
                    "20 m (Mindest-Luft): 10 s, 1 m: 0.5 s", ToString(GlideTime(20.0f)));
        test::Check(c, GlideTime(0.0f) == 0.0f && GlideTime(-0.0f) == 0.0f && GlideTime(-50.0f) == 0.0f,
                    "0 m und negative Höhe: 0 s");
        test::Check(c, GlideTime(kNaN) == 0.0f && GlideTime(-kInf) == 0.0f && GlideTime(-kFloatMax) == 0.0f,
                    "Höhe NaN, −unendlich, −grösster float: 0 s");
        test::Check(c, GlideTime(kInf) == kInf && GlideTime(kFloatMax) == kFloatMax / 2.0f && std::isfinite(GlideTime(kFloatMax)),
                    "Höhe +unendlich (kein Boden gefunden): +unendlich, der Flug endet nie; grösster float: endlich, halb so gross",
                    ToString(GlideTime(kInf)) + " / " + ToString(GlideTime(kFloatMax)));
    }

    void TestForwardSpeed(test::Counter& c)
    {
        test::Check(c, test::Near(GlideForwardSpeed(0.0f), 12.0f) && test::Near(GlideForwardSpeed(3.0f), 15.0f) &&
                           test::Near(GlideForwardSpeed(-3.0f), 9.0f),
                    "Vorwärts-Tempo: kein Wind 12, Rückenwind 3 → 15, Gegenwind 3 → 9 m/s");
        test::Check(c, GlideForwardSpeed(-12.0f) == 0.0f && GlideForwardSpeed(-15.0f) == 0.0f &&
                           test::Near(GlideForwardSpeed(-11.9f), 0.1f),
                    "Gegenwind 12 und 15: 0 m/s (nie rückwärts), 11.9: 0.1 m/s", ToString(GlideForwardSpeed(-11.9f)));
        test::Check(c, GlideForwardSpeed(kNaN) == 12.0f, "Wind NaN: wie kein Wind, 12 m/s", ToString(GlideForwardSpeed(kNaN)));
        test::Check(c, GlideForwardSpeed(-kInf) == 0.0f && GlideForwardSpeed(-kFloatMax) == 0.0f,
                    "Gegenwind unendlich und grösster float: 0 m/s (Formel max(12 + Wind, 0))",
                    ToString(GlideForwardSpeed(-kInf)) + " / " + ToString(GlideForwardSpeed(-kFloatMax)));
        test::Check(c, GlideForwardSpeed(kInf) == kInf && std::isfinite(GlideForwardSpeed(kFloatMax)) &&
                           GlideForwardSpeed(kFloatMax) > 0.0f,
                    "Rückenwind unendlich: +unendlich (das Spiel begrenzt den Wind), grösster float: endlich",
                    ToString(GlideForwardSpeed(kInf)) + " / " + ToString(GlideForwardSpeed(kFloatMax)));
        const std::vector<float> rising = {-kInf, -kFloatMax, -1000.0f, -12.0f, -11.9f, -3.0f, 0.0f, 3.0f, 1000.0f, kFloatMax, kInf};
        bool speedMonotonic = true;
        for (std::size_t i = 1; i < rising.size(); ++i)
        {
            const float speed = GlideForwardSpeed(rising[i]);
            speedMonotonic = speedMonotonic && speed >= GlideForwardSpeed(rising[i - 1]) && speed >= 0.0f && !std::isnan(speed);
        }
        test::Check(c, speedMonotonic, "Mehr Rückenwind: nie weniger Tempo, nie negativ, nie NaN (von −unendlich bis +unendlich)");
    }

    void TestGlideDistance(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(GlideDistance(120.0f, 0.0f), 720.0f), "120 m, kein Wind: 720 m (Übergabe)",
                    ToString(GlideDistance(120.0f, 0.0f)));
        test::Check(c, test::Near(GlideDistance(120.0f, 3.0f), 900.0f), "120 m, 3 m/s Rückenwind: 900 m (Übergabe)",
                    ToString(GlideDistance(120.0f, 3.0f)));
        test::Check(c, test::Near(GlideDistance(120.0f, -3.0f), 540.0f), "120 m, 3 m/s Gegenwind: 540 m (Übergabe)",
                    ToString(GlideDistance(120.0f, -3.0f)));
        test::Check(c, GlideDistance(120.0f, -15.0f) == 0.0f, "Gegenwind 15 m/s: 0 m vorwärts (Übergabe)",
                    ToString(GlideDistance(120.0f, -15.0f)));

        // Zusätzlich
        test::Check(c, GlideDistance(120.0f, -12.0f) == 0.0f && test::Near(GlideDistance(120.0f, -11.0f), 60.0f),
                    "Gegenwind genau 12: 0 m, Gegenwind 11: 60 m", ToString(GlideDistance(120.0f, -11.0f)));
        test::Check(c, test::Near(GlideDistance(20.0f, 0.0f), 120.0f) &&
                           test::Near(GlideDistance(4000.0f, 0.0f), kGliderGlideRatio * 4000.0f, 0.01f),
                    "Ohne Wind: Strecke = Gleitzahl × Höhe (20 m Mindest-Luft → 120 m, 4000 m → 24 km)",
                    ToString(GlideDistance(4000.0f, 0.0f)));
        test::Check(c, GlideDistance(0.0f, 3.0f) == 0.0f && GlideDistance(-10.0f, 3.0f) == 0.0f &&
                           GlideDistance(kNaN, 3.0f) == 0.0f && GlideDistance(-kInf, 3.0f) == 0.0f,
                    "Höhe 0, negativ, NaN, −unendlich: 0 m, auch mit Rückenwind");
        test::Check(c, test::Near(GlideDistance(120.0f, kNaN), 720.0f), "Wind NaN: wie kein Wind, 720 m",
                    ToString(GlideDistance(120.0f, kNaN)));
        test::Check(c, GlideDistance(120.0f, -kInf) == 0.0f && GlideDistance(120.0f, kInf) == kInf,
                    "120 m, Gegenwind unendlich: 0 m; Rückenwind unendlich: +unendlich",
                    ToString(GlideDistance(120.0f, -kInf)) + " / " + ToString(GlideDistance(120.0f, kInf)));
        test::Check(c, GlideDistance(kInf, 0.0f) == kInf && GlideDistance(kInf, 3.0f) == kInf && GlideDistance(kInf, kNaN) == kInf,
                    "Höhe +unendlich (kein Boden) mit Vorwärts-Tempo: +unendlich, das Spiel begrenzt die Vorschau",
                    ToString(GlideDistance(kInf, 0.0f)));
        test::Check(c, GlideDistance(kInf, -12.0f) == 0.0f && GlideDistance(kInf, -15.0f) == 0.0f &&
                           GlideDistance(kInf, -kInf) == 0.0f,
                    "Höhe +unendlich mit Tempo 0 (Gegenwind ab 12 oder unendlich): 0 m, nicht NaN",
                    ToString(GlideDistance(kInf, -12.0f)));
        test::Check(c, GlideDistance(0.0f, kInf) == 0.0f && GlideDistance(-10.0f, kInf) == 0.0f &&
                           GlideDistance(kNaN, kInf) == 0.0f,
                    "Zeit 0 (Höhe 0, negativ, NaN) mit Rückenwind unendlich: 0 m, nicht NaN", ToString(GlideDistance(0.0f, kInf)));

        // Nie negativ, nie NaN; mehr Rückenwind und mehr Höhe nie kürzer
        const std::vector<float> heights = {-kInf, -5.0f, 0.0f, 0.5f, 20.0f, 120.0f, 4000.0f, kFloatMax, kInf, kNaN};
        const std::vector<float> winds = {-kInf, -kFloatMax, -20.0f, -12.0f, -3.0f, 0.0f, 3.0f, 25.0f, kFloatMax, kInf, kNaN};
        bool neverBad = true;
        std::string bad;
        for (float h : heights)
        {
            for (float w : winds)
            {
                const float d = GlideDistance(h, w);
                if (std::isnan(d) || d < 0.0f)
                {
                    neverBad = false;
                    bad = "h=" + ToString(h) + " w=" + ToString(w) + " → " + ToString(d);
                }
            }
        }
        test::Check(c, neverBad, "Gleitstrecke nie negativ und nie NaN (alle Paare aus ±unendlich, grösstem float, NaN, 0 ...)",
                    bad);
        bool monotonic = true;
        for (int step = -40; step < 40; ++step)
        {
            const float wind = 0.5f * static_cast<float>(step);
            const float height = 10.0f * static_cast<float>(step + 41);
            monotonic = monotonic && GlideDistance(120.0f, wind + 0.5f) >= GlideDistance(120.0f, wind) &&
                        GlideDistance(height + 10.0f, 3.0f) >= GlideDistance(height, 3.0f);
        }
        test::Check(c, monotonic, "Mehr Rückenwind oder mehr Höhe: nie kürzer (Wind −20 bis 20, Höhe 10 bis 810 m)");
        // heights und winds oben sind aufsteigend sortiert, NaN steht jeweils am Ende
        bool extremeMonotonic = true;
        std::string notMonotonic;
        for (std::size_t i = 0; i + 1 < heights.size(); ++i)
        {
            for (std::size_t j = 0; j + 1 < winds.size(); ++j)
            {
                if (std::isnan(heights[i + 1]) || std::isnan(winds[j + 1]))
                {
                    continue; // NaN ist weder mehr noch weniger
                }
                const float d = GlideDistance(heights[i], winds[j]);
                if (GlideDistance(heights[i + 1], winds[j]) < d || GlideDistance(heights[i], winds[j + 1]) < d)
                {
                    extremeMonotonic = false;
                    notMonotonic = "h=" + ToString(heights[i]) + " w=" + ToString(winds[j]);
                }
            }
        }
        test::Check(c, extremeMonotonic, "Mehr Höhe oder mehr Rückenwind: nie kürzer, auch bei ±unendlich und grösstem float",
                    notMonotonic);
    }

    void TestLanding(test::Counter& c)
    {
        const GliderLanding ledge = LandGlider(GliderSurface::Ledge, 0.3f);
        test::Check(c, ledge.landed && ledge.damage == 0.0f && test::Near(ledge.wear, 0.3f),
                    "Vorsprung: gelandet, kein Schaden, Abnutzung bleibt 0.3", Describe(ledge));
        const GliderLanding ground = LandGlider(GliderSurface::Ground, kNewWear);
        test::Check(c, ground.landed && ground.damage == 0.0f && ground.wear == kNewWear && !GliderBroken(ground.wear),
                    "Boden: gelandet, kein Schaden, Schirm neu", Describe(ground));
        const GliderLanding worn = LandGlider(GliderSurface::Ledge, 0.6f);
        test::Check(c, worn.landed && worn.wear == 0.6f && LandGlider(GliderSurface::Ground, 0.6f).wear == 0.6f,
                    "Abgenutzter Schirm (0.6) bleibt nach der Landung auf Vorsprung und Boden 0.6, wird nie still neu",
                    Describe(worn));
        test::Check(c, !LandsWithoutWear<GliderSurface>::value,
                    "LandGlider braucht die Abnutzung (kein Standardwert, Aufruf ohne kompiliert nicht)");
        const GliderLanding wall = LandGlider(GliderSurface::Wall, 0.3f);
        test::Check(c, !wall.landed && wall.damage == 20.0f && wall.wear == 1.0f && GliderBroken(wall.wear),
                    "Wand: nicht gelandet, 20 Schaden, Abnutzung 1.0, Schirm kaputt", Describe(wall));
        const GliderLanding unknown = LandGlider(static_cast<GliderSurface>(42), 0.0f);
        test::Check(c, !unknown.landed && unknown.damage == WallImpactDamage() && unknown.wear == WallImpactWear(),
                    "Unbekannte Fläche: wie Wand", Describe(unknown));
        test::Check(c, LandGlider(GliderSurface::Ledge, 1.5f).wear == 1.0f && LandGlider(GliderSurface::Ground, -0.5f).wear == 0.0f &&
                           LandGlider(GliderSurface::Ledge, kInf).wear == 1.0f && LandGlider(GliderSurface::Ground, -kInf).wear == 0.0f,
                    "Abnutzung nach der Landung auf 0..1 begrenzt (1.5 und +unendlich → 1, −0.5 und −unendlich → 0)");
        test::Check(c, LandGlider(GliderSurface::Ledge, kNaN).wear == kNewWear && LandGlider(GliderSurface::Ground, kNaN).wear == kNewWear &&
                           LandGlider(GliderSurface::Wall, kNaN).wear == 1.0f,
                    "NaN-Abnutzung: nach der Landung 0 = neu (wie WearLogic.h), nach einem Wand-Treffer trotzdem 1 (kaputt)");
        test::Check(c, !GliderBroken(0.0f) && !GliderBroken(0.99f) && !GliderBroken(-1.0f) && !GliderBroken(-kInf) &&
                           !GliderBroken(kNaN),
                    "Nicht kaputt: Abnutzung 0, 0.99, negativ, −unendlich, NaN (zählt als neu, wie WearLogic.h)");
        test::Check(c, GliderBroken(1.0f) && GliderBroken(1.5f) && GliderBroken(kInf),
                    "Kaputt: Abnutzung genau 1.0, mehr, +unendlich");
        const std::vector<float> wears = {-kInf, -0.5f, 0.0f, 0.3f, 0.99f, 1.0f, 1.5f, kInf, kNaN};
        bool sameAfterLanding = true;
        for (float w : wears)
        {
            sameAfterLanding = sameAfterLanding && GliderBroken(LandGlider(GliderSurface::Ledge, w).wear) == GliderBroken(w) &&
                               CanOpenGlider(8.0f, 30.0f, true, LandGlider(GliderSurface::Ground, w).wear) ==
                                   CanOpenGlider(8.0f, 30.0f, true, w);
        }
        test::Check(c, sameAfterLanding,
                    "Landung auf Vorsprung oder Boden ändert nie, ob der Schirm kaputt ist (auch bei NaN und ±unendlich)");
    }

    void TestRepack(test::Counter& c)
    {
        test::Check(c, CanRepackGlider(true) && !CanRepackGlider(false), "Zusammenlegen nur im Lager");
    }

    void TestFlows(test::Counter& c)
    {
        // Ablauf 1: Sturz, Flug mit Rückenwind, Landung auf einem Vorsprung, wiederverwenden
        {
            bool packed = true;
            float wear = kNewWear;
            const bool opened = CanOpenGlider(8.0f, 30.0f, packed, wear);
            packed = false;
            const float time = GlideTime(30.0f);
            const float distance = GlideDistance(30.0f, 3.0f);
            const GliderLanding landing = LandGlider(GliderSurface::Ledge, wear);
            wear = landing.wear;
            test::Check(c, opened && test::Near(time, 15.0f) && test::Near(distance, 225.0f) && landing.landed &&
                               landing.damage == 0.0f,
                        "Ablauf: 8 m Sturz, 30 m Luft, 3 m/s Rückenwind → 15 s, 225 m, Vorsprung ohne Schaden",
                        ToString(time) + " s, " + ToString(distance) + " m, " + Describe(landing));
            const bool againOnTheWall = CanOpenGlider(8.0f, 30.0f, packed, wear);
            if (CanRepackGlider(false))
            {
                packed = true;
            }
            const bool afterOutside = CanOpenGlider(8.0f, 30.0f, packed, wear);
            if (CanRepackGlider(true))
            {
                packed = true; // nach kGliderRepackTimeS im Lager
            }
            const bool afterCamp = CanOpenGlider(8.0f, 30.0f, packed, wear);
            test::Check(c, !againOnTheWall && !afterOutside && afterCamp,
                        "Ablauf: danach nicht mehr öffnen, erst nach Zusammenlegen im Lager wieder");
        }

        // Ablauf 2: Wand-Treffer macht den Schirm kaputt, Zusammenlegen hilft nicht
        {
            const float wearBefore = 0.4f;
            const bool opened = CanOpenGlider(12.0f, 50.0f, true, wearBefore);
            const GliderLanding hit = LandGlider(GliderSurface::Wall, wearBefore);
            const bool packed = CanRepackGlider(true);
            test::Check(c, opened && hit.damage == 20.0f && GliderBroken(hit.wear) && packed &&
                               !CanOpenGlider(12.0f, 50.0f, packed, hit.wear),
                        "Ablauf: Wand-Treffer → 20 Schaden, kaputt, auch im Lager zusammengelegt nicht mehr öffnen",
                        Describe(hit));
        }

        // Ablauf 3: Bild für Bild fliegen (0.1 s), Ergebnis wie die Vorschau mit GlideTime und GlideDistance
        {
            constexpr float kStepS = 0.1f;
            constexpr int kMaxSteps = 10000;
            const float startHeight = 120.0f;
            const float wind = 3.0f;
            float height = startHeight;
            float forward = 0.0f;
            int steps = 0;
            while (height > 0.0f && steps < kMaxSteps)
            {
                forward += GlideForwardSpeed(wind) * kStepS;
                height -= kGliderSinkRateMps * kStepS;
                ++steps;
            }
            // Das letzte Bild kann etwas unter die Landehöhe gehen (Rundung): bis zwei Bilder Toleranz
            constexpr float kFramesTolerance = 2.0f;
            const float flightTime = static_cast<float>(steps) * kStepS;
            test::Check(c, test::Near(flightTime, GlideTime(startHeight), kFramesTolerance * kStepS) &&
                               test::Near(forward, GlideDistance(startHeight, wind),
                                          kFramesTolerance * kStepS * GlideForwardSpeed(wind)),
                        "Ablauf Bild für Bild (120 m, 3 m/s Rückenwind): 60 s und 900 m wie die Vorschau, auf 2 Bilder genau",
                        ToString(flightTime) + " s, " + ToString(forward) + " m");
        }
    }

    void TestTables(test::Counter& c, const std::string& dir)
    {
        int badItems = 0;
        const std::vector<ItemRow> items = test::LoadItems(dir, badItems);
        test::Check(c, !items.empty() && badItems == 0, "DT_Items.csv gelesen",
                    dir + ": " + std::to_string(items.size()) + " Zeilen, " + std::to_string(badItems) + " fehlerhaft");
        const ItemRow* glider = test::FindByName(items, kGliderItemName);
        test::Check(c, glider != nullptr && glider->displayName == "Gleitschirm",
                    "DT_Items.csv hat die Zeile Gleitschirm (kGliderItemName)");
        test::Check(c, glider != nullptr && glider->perSlot == 1 && glider->inventorySlots >= 1 && glider->weight > 0.0f,
                    "Gleitschirm: 1 pro Platz (jeder Schirm hat eigene Abnutzung), belegt Platz, wiegt etwas",
                    glider != nullptr ? ToString(glider->weight) + " kg, " + std::to_string(glider->inventorySlots) +
                                            " Platz, " + std::to_string(glider->perSlot) + " pro Platz"
                                      : "Zeile fehlt");

        int badFinds = 0;
        const std::vector<FindRow> finds = test::LoadFinds(dir, badFinds);
        test::Check(c, !finds.empty() && badFinds == 0, "DT_Funde.csv gelesen",
                    dir + ": " + std::to_string(finds.size()) + " Zeilen, " + std::to_string(badFinds) + " fehlerhaft");
        int gliders = 0;
        bool onlyRisky = true;
        for (const FindRow& find : finds)
        {
            const int here = (find.item1 == kGliderItemName ? find.amount1 : 0) +
                             (find.item2 == kGliderItemName ? find.amount2 : 0) +
                             (find.item3 == kGliderItemName ? find.amount3 : 0);
            gliders += here;
            onlyRisky = onlyRisky && (here == 0 || find.risky);
        }
        test::Check(c, gliders == 1 && onlyRisky, "Selten: genau 1 Gleitschirm in DT_Funde.csv, in einem riskanten Fund",
                    std::to_string(gliders) + " Gleitschirme");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    std::cout << "== Gleitschirm: Startwerte (8.14) ==\n";
    TestStartValues(counter);
    std::cout << "\n== Gleitschirm: Öffnen ==\n";
    TestOpen(counter);
    std::cout << "\n== Gleitschirm: Flugzeit ==\n";
    TestGlideTime(counter);
    std::cout << "\n== Gleitschirm: Vorwärts-Tempo mit Wind ==\n";
    TestForwardSpeed(counter);
    std::cout << "\n== Gleitschirm: Gleitstrecke ==\n";
    TestGlideDistance(counter);
    std::cout << "\n== Gleitschirm: Landung und Wand-Treffer ==\n";
    TestLanding(counter);
    std::cout << "\n== Gleitschirm: Zusammenlegen ==\n";
    TestRepack(counter);
    std::cout << "\n== Gleitschirm: ganze Abläufe ==\n";
    TestFlows(counter);
    std::cout << "\n== Gleitschirm: Werte aus DT_Items.csv und DT_Funde.csv ==\n";
    TestTables(counter, dir);
    return test::Finish(counter, "GliderLogic");
}
