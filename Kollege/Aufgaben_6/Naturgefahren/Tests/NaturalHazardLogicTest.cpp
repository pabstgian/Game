// NaturalHazardLogicTest.cpp
// Tests für NaturalHazardLogic (Übergabe 6, Teil B, plus Randfälle).
// Mit den echten Werten aus DT_Items.csv, DT_Ausdauer.csv und DT_Schwierigkeit.csv, mit Haken aus PitonLogic.h und
// ScaledStaminaCost aus DifficultyLogic.h, wie es das Spiel verwenden soll.
// Aufruf: natural_hazard_test [Ordner Werte]   (Standard ../../Vorbereitung/Werte, relativ zu Kollege/Aufgaben_6)
#include "../NaturalHazardLogic.h"
#include "../../../Aufgaben_3/Schwierigkeit/DifficultyLogic.h"
#include "../../../Aufgaben_4/Tests/Tables.h"
#include "../../../Seil_Haken/PitonLogic.h"
#include "../../../Seil_Haken/RopeLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cmath>
#include <initializer_list>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();

    // Gleichmässig verteilte Zufallswerte (i + 0.5) / kSamples für Abläufe mit vielen Würfen
    constexpr int kSamples = 1000;

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    const char* Name(AvalancheResult r)
    {
        switch (r)
        {
        case AvalancheResult::Holds:
            return "hält";
        case AvalancheResult::Swept:
            return "mitgerissen";
        }
        return "unbekannt";
    }

    std::string Describe(AvalancheResult r, float staminaAfter)
    {
        return std::string(Name(r)) + ", danach " + ToString(staminaAfter);
    }

    float Sample(int i)
    {
        return (static_cast<float>(i) + 0.5f) / static_cast<float>(kSamples);
    }

    // Eine Zeile aus DT_Schwierigkeit.csv mit nur diesem BruechigerFels-Faktor (für Randfälle)
    DifficultyRow WithBrittleRock(float factor)
    {
        DifficultyRow d{};
        d.name = "Test";
        d.brittleRock = factor;
        return d;
    }

    void TestRockfall(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, RockfallDamage(false, false) == 20.0f, "Steinschlag ohne Schutz: 20 (Übergabe)",
                    ToString(RockfallDamage(false, false)));
        test::Check(c, test::Near(RockfallDamage(true, false), 10.0f), "Steinschlag mit Schutz: 10 (Übergabe)",
                    ToString(RockfallDamage(true, false)));
        test::Check(c, RockfallDamage(false, true) == 0.0f, "Steinschlag in Deckung: 0 (Übergabe)",
                    ToString(RockfallDamage(false, true)));

        // Zusätzlich
        test::Check(c, RockfallDamage(true, true) == 0.0f, "In Deckung mit Schutz: auch 0");
        test::Check(c, RockfallDamage(true, false, 0.25f) == 5.0f && RockfallDamage(true, false, 2.0f) == 20.0f &&
                           RockfallDamage(true, false, -1.0f) == 0.0f && RockfallDamage(true, false, kInf) == 20.0f &&
                           RockfallDamage(true, false, -kInf) == 0.0f && RockfallDamage(true, false, kNaN) == 10.0f,
                    "Schutz-Faktor übergeben: 0.25 → 5, 2 und unendlich auf 1 begrenzt → 20, −1 und −unendlich auf 0 → 0, "
                    "NaN zählt als 0.5 → 10",
                    ToString(RockfallDamage(true, false, 0.25f)) + " / " + ToString(RockfallDamage(true, false, 2.0f)) +
                        " / " + ToString(RockfallDamage(true, false, -1.0f)) + " / " +
                        ToString(RockfallDamage(true, false, kNaN)));
        test::Check(c, RockfallDamage(false, false, 0.25f) == 20.0f && RockfallDamage(true, true, 0.25f) == 0.0f &&
                           RockfallDamage(false, true, kNaN) == 0.0f,
                    "Schutz-Faktor ohne Steinschlagschutz oder in Deckung egal: 20 bzw. 0");
        test::Check(c, !RockfallHits(true, 0.0f) && !RockfallHits(true, -1.0f) && !RockfallHits(true, kNaN),
                    "In Deckung trifft er nie (auch Zufall 0 oder negativ)");
        test::Check(c, RockfallHits(false, 0.0f) && RockfallHits(false, 0.5999f),
                    "Ohne Deckung: Zufall 0 und 0.5999 treffen");
        test::Check(c, !RockfallHits(false, 0.6f) && !RockfallHits(false, 0.61f) && !RockfallHits(false, 1.0f) &&
                           !RockfallHits(false, kNaN),
                    "Ohne Deckung: genau 0.6, 0.61, 1.0 und NaN treffen nicht (Grenze 0.6 exklusiv)");

        // Ganzer Ablauf: 1000 Steinschläge mit gleichmässig verteiltem Zufall, ohne Deckung
        int hits = 0;
        float damageNoHelmet = 0.0f;
        float damageHelmet = 0.0f;
        for (int i = 0; i < kSamples; ++i)
        {
            if (RockfallHits(false, Sample(i)))
            {
                ++hits;
                damageNoHelmet += RockfallDamage(false, false);
                damageHelmet += RockfallDamage(true, false);
            }
        }
        const float perRockfallNoHelmet = damageNoHelmet / static_cast<float>(kSamples);
        const float perRockfallHelmet = damageHelmet / static_cast<float>(kSamples);
        test::Check(c, hits == 600 && test::Near(perRockfallNoHelmet, 12.0f, 1e-3f) &&
                           test::Near(perRockfallHelmet, 6.0f, 1e-3f),
                    "1000 Steinschläge ohne Deckung: 600 Treffer, im Mittel 12 Schaden (mit Schutz 6)",
                    std::to_string(hits) + " Treffer, " + ToString(perRockfallNoHelmet) + " / " +
                        ToString(perRockfallHelmet));
    }

    void TestBrittleRock(test::Counter& c, const std::vector<DifficultyRow>& difficulties)
    {
        const DifficultyRow* normal = test::FindDifficulty(difficulties, "Normal");
        const DifficultyRow* expedition = test::FindDifficulty(difficulties, "Expedition");
        const DifficultyRow* beginner = test::FindDifficulty(difficulties, "Einsteiger");

        // Aus der Übergabe-Tabelle, mit den echten Zeilen aus DT_Schwierigkeit.csv
        test::Check(c, normal && test::Near(BrittleHoldChance(*normal), 0.03f), "Brüchiger Fels Normal: 0.03 (Übergabe)",
                    normal ? ToString(BrittleHoldChance(*normal)) : "Zeile Normal fehlt");
        test::Check(c, expedition && test::Near(BrittleHoldChance(*expedition), 0.045f),
                    "Brüchiger Fels Expedition: 0.045 (Übergabe)",
                    expedition ? ToString(BrittleHoldChance(*expedition)) : "Zeile Expedition fehlt");
        test::Check(c, beginner && test::Near(BrittleHoldChance(*beginner), 0.021f),
                    "Brüchiger Fels Einsteiger: 0.021 (Übergabe)",
                    beginner ? ToString(BrittleHoldChance(*beginner)) : "Zeile Einsteiger fehlt");

        // Zusätzlich
        test::Check(c, BrittleHoldChance(WithBrittleRock(0.0f)) == 0.0f && BrittleHoldChance(WithBrittleRock(-1.0f)) == 0.0f &&
                           BrittleHoldChance(WithBrittleRock(kNaN)) == 0.0f,
                    "Faktor 0, negativ und NaN: Chance 0");
        test::Check(c, BrittleHoldChance(WithBrittleRock(40.0f)) == 1.0f && BrittleHoldChance(WithBrittleRock(kInf)) == 1.0f,
                    "Faktor 40 (1.2) und unendlich: auf 1 begrenzt");
        if (normal)
        {
            test::Check(c, BrittleHoldBreaks(*normal, 0.0299f) && !BrittleHoldBreaks(*normal, 0.03f),
                        "Normal: Zufall 0.0299 bricht, genau 0.03 nicht");
        }
        else
        {
            test::Check(c, false, "Normal: Zufall 0.0299 bricht, genau 0.03 nicht", "Zeile Normal fehlt");
        }
        test::Check(c, !BrittleHoldBreaks(WithBrittleRock(0.0f), -0.5f) && !BrittleHoldBreaks(WithBrittleRock(1.0f), kNaN),
                    "Chance 0 bricht nie (auch Zufall negativ), Zufall NaN bricht nicht");
        test::Check(c, BrittleHoldBreaks(WithBrittleRock(kInf), 1.0f) && BrittleHoldBreaks(WithBrittleRock(34.0f), 1.0f) &&
                           BrittleHoldBreaks(WithBrittleRock(34.0f), kNaN) && BrittleHoldBreaks(WithBrittleRock(kInf), kNaN),
                    "Chance 1 (Faktor 34 oder unendlich) bricht immer, auch bei Zufall 1.0 oder NaN");
    }

    void TestIce(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, IceScrewHoldChance(true) == 0.5f, "Eisschraube, Eis bricht: 0.5 (Übergabe)",
                    ToString(IceScrewHoldChance(true)));
        test::Check(c, IceScrewHoldChance(false) == 1.0f, "Eisschraube, Eis bricht nicht: 1.0 (Übergabe)",
                    ToString(IceScrewHoldChance(false)));

        // Zusätzlich
        test::Check(c, IceScrewHolds(true, 0.4999f) && !IceScrewHolds(true, 0.5f) && !IceScrewHolds(true, kNaN),
                    "Brechendes Eis: Zufall 0.4999 hält, genau 0.5 und NaN nicht");
        test::Check(c, IceScrewHolds(false, 0.0f) && IceScrewHolds(false, 0.9999f) && IceScrewHolds(false, 1.0f) &&
                           IceScrewHolds(false, kNaN),
                    "Festes Eis: hält immer (auch Zufall 1.0 und NaN)");

        // Ganzer Ablauf: gesicherter Sturz in brechendem Eis, Haken hält noch 2 Stürze
        const Piton screw = NewPiton(0.5f);
        int held = 0;
        for (int i = 0; i < kSamples; ++i)
        {
            if (PitonHoldsFall(screw) && IceScrewHolds(true, Sample(i)))
            {
                ++held;
            }
        }
        test::Check(c, screw.fallsLeft == 2 && held == 500,
                    "1000 Stürze in brechendem Eis mit intakter Eisschraube: 500 gehalten", std::to_string(held));
    }

    void TestAvalanche(test::Counter& c)
    {
        float after = -1.0f;
        AvalancheResult r = AvalancheResult::Swept;

        // Aus der Übergabe-Tabelle
        r = Avalanche(true, false, 50.0f, after);
        test::Check(c, r == AvalancheResult::Holds && after == 50.0f, "Lawine, gesichert: hält (Übergabe)",
                    Describe(r, after));
        r = Avalanche(false, true, 70.0f, after);
        test::Check(c, r == AvalancheResult::Holds && test::Near(after, 3.2f),
                    "Lawine, festgekrallt, 70 Ausdauer: hält, danach 3.2 Ausdauer (Übergabe)", Describe(r, after));
        r = Avalanche(false, true, 50.0f, after);
        test::Check(c, r == AvalancheResult::Swept, "Lawine, festgekrallt, 50 Ausdauer: mitgerissen (Übergabe)",
                    Describe(r, after));
        r = Avalanche(false, false, 80.0f, after);
        test::Check(c, r == AvalancheResult::Swept, "Lawine, weder noch: mitgerissen (Übergabe)", Describe(r, after));

        // Zusätzlich: Ausdauer danach
        r = Avalanche(false, true, 50.0f, after);
        const float afterCling = after;
        r = Avalanche(false, false, 80.0f, after);
        test::Check(c, afterCling == 0.0f && after == 80.0f,
                    "Ausdauer danach: festgekrallt und mitgerissen 0 (aufgebraucht), weder noch unverändert (80)",
                    ToString(afterCling) + " / " + ToString(after));
        r = Avalanche(true, true, 30.0f, after);
        test::Check(c, r == AvalancheResult::Holds && after == 30.0f,
                    "Gesichert und festgekrallt: hält, kostet nichts (30 bleibt 30)", Describe(r, after));
        r = Avalanche(false, true, 100.0f, after);
        test::Check(c, r == AvalancheResult::Holds && test::Near(after, 33.2f), "Volle Ausdauer (100): hält, danach 33.2",
                    Describe(r, after));

        // Grenzen
        test::Check(c, test::Near(AvalancheClingCost(), 66.8f), "Kosten für die ganze Lawine: 16.7 × 4 = 66.8",
                    ToString(AvalancheClingCost()));
        r = Avalanche(false, true, 66.8f, after);
        test::Check(c, r == AvalancheResult::Holds && after >= 0.0f && test::Near(after, 0.0f),
                    "Genau 66.8 Ausdauer: hält, danach 0", Describe(r, after));
        r = Avalanche(false, true, 66.79f, after);
        test::Check(c, r == AvalancheResult::Swept && after == 0.0f, "66.79 Ausdauer: mitgerissen", Describe(r, after));
        r = Avalanche(false, true, 66.81f, after);
        test::Check(c, r == AvalancheResult::Holds && test::Near(after, 0.01f), "66.81 Ausdauer: hält, danach 0.01",
                    Describe(r, after));

        // Toleranz: Ausdauer, die als 66.8 gemeint ist, als float aber knapp unter den Kosten 16.7f × 4 = 66.800003
        // liegt. Ohne kHazardStaminaTolerance würden beide mitgerissen (darum zuerst prüfen, dass sie darunter liegen).
        float summed = 0.0f; // 668-mal 0.1 aufsummiert (z.B. Erholung in kleinen Schritten): 66.79955
        for (int i = 0; i < 668; ++i)
        {
            summed += 0.1f;
        }
        const float oneStepBelow = std::nextafter(AvalancheClingCost(), 0.0f); // nächster float darunter: 66.799995
        r = Avalanche(false, true, summed, after);
        const bool summedHolds = summed < AvalancheClingCost() && r == AvalancheResult::Holds && after == 0.0f;
        r = Avalanche(false, true, oneStepBelow, after);
        test::Check(c, summedHolds && oneStepBelow < AvalancheClingCost() && r == AvalancheResult::Holds && after == 0.0f,
                    "Knapp unter den Kosten gerechnete 66.8 (668 × 0.1 aufsummiert, ein float-Schritt darunter): "
                    "hält dank Toleranz, danach 0",
                    ToString(summed) + " → " + Describe(r, after));
        r = Avalanche(false, true, AvalancheClingCost() - 0.002f, after);
        test::Check(c, r == AvalancheResult::Swept && after == 0.0f,
                    "0.002 unter den Kosten: mitgerissen (Toleranz nur 0.001)", Describe(r, after));

        // Ungültige Ausdauer
        bool allSwept = true;
        bool allZero = true;
        for (float stamina : {0.0f, -5.0f, kNaN, -kInf})
        {
            r = Avalanche(false, true, stamina, after);
            allSwept = allSwept && r == AvalancheResult::Swept;
            allZero = allZero && after == 0.0f;
        }
        test::Check(c, allSwept && allZero, "Festgekrallt mit 0, negativer, NaN oder −unendlich Ausdauer: mitgerissen, danach 0");
        r = Avalanche(true, false, kNaN, after);
        const bool securedNaN = r == AvalancheResult::Holds && after == 0.0f;
        r = Avalanche(false, false, -5.0f, after);
        test::Check(c, securedNaN && r == AvalancheResult::Swept && after == 0.0f,
                    "Gesichert mit NaN-Ausdauer: hält, danach 0; weder noch mit −5: mitgerissen, danach 0",
                    Describe(r, after));
        r = Avalanche(false, true, kInf, after);
        test::Check(c, r == AvalancheResult::Holds && std::isinf(after) && after > 0.0f,
                    "Festgekrallt mit unendlicher Ausdauer: hält, bleibt unendlich", Describe(r, after));

        // Andere Kosten pro Sekunde
        r = Avalanche(false, true, 0.0f, after, 0.0f);
        const bool freeCling = r == AvalancheResult::Holds && after == 0.0f;
        r = Avalanche(false, true, 10.0f, after, -16.7f);
        const bool negativeCost = r == AvalancheResult::Holds && after == 10.0f;
        r = Avalanche(false, true, 10.0f, after, kNaN);
        test::Check(c, freeCling && negativeCost && r == AvalancheResult::Holds && after == 10.0f &&
                           AvalancheClingCost(-1.0f) == 0.0f && AvalancheClingCost(kNaN) == 0.0f,
                    "Kosten 0, negativ oder NaN: Festkrallen kostet nichts und hält immer", Describe(r, after));
        r = Avalanche(false, true, kInf, after, kInf);
        test::Check(c, r == AvalancheResult::Swept && after == 0.0f && std::isinf(AvalancheClingCost(kInf)),
                    "Kosten unendlich: mitgerissen, auch mit unendlicher Ausdauer", Describe(r, after));

        // Sturzhöhe
        test::Check(c, AvalancheFallDistanceM(AvalancheResult::Swept) == 15.0f &&
                           AvalancheFallDistanceM(AvalancheResult::Holds) == 0.0f &&
                           AvalancheFallDistanceM(static_cast<AvalancheResult>(42)) == 0.0f,
                    "Sturzhöhe: mitgerissen 15 m, gehalten 0 m, unbekannter Wert 0 m");
    }

    void TestClingSeconds(test::Counter& c)
    {
        test::Check(c, test::Near(AvalancheClingSeconds(50.0f), 50.0f / 16.7f),
                    "50 Ausdauer: nach 50 / 16.7 ≈ 2.99 s mitgerissen", ToString(AvalancheClingSeconds(50.0f)));
        test::Check(c, AvalancheClingSeconds(70.0f) == 4.0f && AvalancheClingSeconds(66.8f) == 4.0f,
                    "70 und genau 66.8 Ausdauer: die ganzen 4 s");
        test::Check(c, AvalancheClingSeconds(0.0f) == 0.0f && AvalancheClingSeconds(-3.0f) == 0.0f &&
                           AvalancheClingSeconds(kNaN) == 0.0f,
                    "Ausdauer 0, negativ oder NaN: 0 s");
        test::Check(c, AvalancheClingSeconds(0.0f, 0.0f) == 4.0f && AvalancheClingSeconds(5.0f, kNaN) == 4.0f &&
                           AvalancheClingSeconds(kInf, kInf) == 0.0f && AvalancheClingSeconds(50.0f, kInf) == 0.0f,
                    "Kosten 0 oder NaN: 4 s; Kosten unendlich: 0 s (auch mit unendlicher Ausdauer)");

        // Gleiche Grenze wie Avalanche: 4 s genau dann, wenn das Festkrallen hält (0 bis 100 in Schritten von 0.1)
        bool consistent = true;
        std::string firstMismatch;
        for (int step = 0; step <= 1000; ++step)
        {
            const float stamina = 0.1f * static_cast<float>(step);
            float after = 0.0f;
            const bool holds = Avalanche(false, true, stamina, after) == AvalancheResult::Holds;
            const float seconds = AvalancheClingSeconds(stamina);
            const bool ok = (seconds == kAvalancheDurationS) == holds && seconds >= 0.0f && seconds <= kAvalancheDurationS;
            if (!ok && consistent)
            {
                firstMismatch = ToString(stamina) + " Ausdauer: " + ToString(seconds) + " s";
            }
            consistent = consistent && ok;
        }
        test::Check(c, consistent, "AvalancheClingSeconds passt zu Avalanche (0 bis 100 Ausdauer)", firstMismatch);
    }

    void TestAvalancheWithPiton(test::Counter& c)
    {
        // Haken hält noch 2 Stürze (Zufall 0.5)
        Piton piton = NewPiton(0.5f);
        float after = 0.0f;

        // Erste Lawine: eingehängt, Haken hält, wird belastet
        bool secured = PitonHoldsFall(piton);
        AvalancheResult r = Avalanche(secured, false, 40.0f, after);
        piton = AvalanchePiton(piton);
        test::Check(c, secured && r == AvalancheResult::Holds && after == 40.0f && piton.fallsLeft == 1 && piton.bent &&
                           PitonWarning(piton),
                    "Erste Lawine gesichert: hält, Haken 2 → 1 und verbogen (Warnung)",
                    std::string(Name(r)) + ", fallsLeft " + std::to_string(piton.fallsLeft));

        // Zweite Lawine: der letzte Sturz wird noch gefangen, danach ist der Haken weg
        secured = PitonHoldsFall(piton);
        r = Avalanche(secured, false, 40.0f, after);
        piton = AvalanchePiton(piton);
        test::Check(c, secured && r == AvalancheResult::Holds && piton.fallsLeft == 0 && PitonBroke(piton),
                    "Zweite Lawine gesichert: hält noch, Haken 1 → 0 (gerissen)",
                    std::string(Name(r)) + ", fallsLeft " + std::to_string(piton.fallsLeft));

        // Dritte Lawine: der gerissene Haken sichert nicht mehr
        secured = PitonHoldsFall(piton);
        r = Avalanche(secured, false, 40.0f, after);
        test::Check(c, !secured && r == AvalancheResult::Swept && AvalancheFallDistanceM(r) == 15.0f,
                    "Dritte Lawine am gerissenen Haken: mitgerissen, 15 m Sturz", Name(r));

        // Brüchiger Fels: der Haken hält nur 1 Sturz. Er sichert die Lawine noch, danach ist er weg.
        Piton brittle = NewPiton(0.9f, true);
        const int brittleFallsBefore = brittle.fallsLeft;
        secured = PitonHoldsFall(brittle);
        r = Avalanche(secured, false, 40.0f, after);
        brittle = AvalanchePiton(brittle);
        test::Check(c, brittleFallsBefore == 1 && secured && r == AvalancheResult::Holds && after == 40.0f &&
                           brittle.fallsLeft == 0 && PitonBroke(brittle),
                    "Lawine am Haken in brüchigem Fels (hält 1 Sturz): gesichert hält, Haken 1 → 0 (danach weg)",
                    std::string(Name(r)) + ", fallsLeft " + std::to_string(brittleFallsBefore) + " → " +
                        std::to_string(brittle.fallsLeft));
    }

    void TestQuake(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(QuakeSlipChance(false, false), 0.2f), "Beben, frei hängend: 0.2 (Übergabe)",
                    ToString(QuakeSlipChance(false, false)));
        test::Check(c, QuakeSlipChance(true, false) == 0.0f, "Beben, gesichert: 0 (Übergabe)",
                    ToString(QuakeSlipChance(true, false)));
        test::Check(c, QuakeSlipChance(false, true) == 0.0f, "Beben, festgekrallt: 0 (Übergabe)",
                    ToString(QuakeSlipChance(false, true)));

        // Zusätzlich
        test::Check(c, QuakeSlipChance(true, true) == 0.0f, "Beben, gesichert und festgekrallt: 0");
        test::Check(c, QuakeSlips(false, false, 0.1999f) && !QuakeSlips(false, false, 0.2f) &&
                           !QuakeSlips(false, false, kNaN),
                    "Frei hängend: Zufall 0.1999 rutscht, genau 0.2 und NaN nicht");
        test::Check(c, !QuakeSlips(true, false, -1.0f) && !QuakeSlips(false, true, 0.0f),
                    "Gesichert oder festgekrallt: rutscht nie (auch Zufall 0 oder negativ)");

        int slips = 0;
        for (int i = 0; i < kSamples; ++i)
        {
            slips += QuakeSlips(false, false, Sample(i)) ? 1 : 0;
        }
        test::Check(c, slips == 200, "1000 Beben frei hängend: 200-mal abgerutscht", std::to_string(slips));
    }

    void TestStartValues(test::Counter& c)
    {
        test::Check(c, kRockfallWarningS == 2.0f && kBrittleWarningS == 0.5f && kIceCrackWarningS == 3.0f &&
                           kAvalancheWarningS == 4.0f && kAvalancheDurationS == 4.0f && kQuakeDurationS == 3.0f &&
                           kAvalancheSweptFallM == 15.0f,
                    "Warnzeiten und Dauern wie in der Übergabe (2 / 0.5 / 3 / 4 / 4 / 3 s, 15 m)");
    }

    void TestTables(test::Counter& c, const std::vector<ItemRow>& items, const std::vector<StaminaRow>& stamina,
                    const std::vector<DifficultyRow>& difficulties)
    {
        const ItemRow* protection = test::FindByName(items, "Steinschlagschutz");
        test::Check(c, protection && protection->value == kRockfallProtectionFactor && protection->effect == "SteinschlagSchaden",
                    "DT_Items.csv: Steinschlagschutz, Wirkung SteinschlagSchaden, Wert = kRockfallProtectionFactor (0.5)",
                    protection ? ToString(protection->value) + " " + protection->effect : "Zeile fehlt");
        test::Check(c, protection && test::Near(RockfallDamage(true, false, protection->value), 10.0f),
                    "Steinschlag mit Schutz und Faktor aus DT_Items.csv: 10",
                    protection ? ToString(RockfallDamage(true, false, protection->value)) : "Zeile fehlt");

        const StaminaRow* cling = test::FindByName(stamina, "Festkrallen");
        test::Check(c, cling && cling->costPerSecond == kClingCostPerSec,
                    "DT_Ausdauer.csv: Festkrallen = kClingCostPerSec (16.7, RopeLogic.h, Standard der Lawine)",
                    cling ? ToString(cling->costPerSecond) : "Zeile fehlt");

        // Lawine auf Expedition und Einsteiger, falls die Schwierigkeit hier gilt (offene Frage)
        const DifficultyRow* expedition = test::FindDifficulty(difficulties, "Expedition");
        const DifficultyRow* beginner = test::FindDifficulty(difficulties, "Einsteiger");
        if (cling && expedition && beginner)
        {
            const float expeditionCost = ScaledStaminaCost(cling->costPerSecond, *expedition);
            float after = 0.0f;
            const AvalancheResult exact = Avalanche(false, true, 86.84f, after, expeditionCost);
            const AvalancheResult rounded = Avalanche(false, true, 86.8f, after, expeditionCost);
            const AvalancheResult full = Avalanche(false, true, 100.0f, after, expeditionCost);
            test::Check(c, test::Near(AvalancheClingCost(expeditionCost), 86.84f, 1e-3f) && exact == AvalancheResult::Holds &&
                               rounded == AvalancheResult::Swept && full == AvalancheResult::Holds &&
                               test::Near(after, 13.16f, 1e-3f),
                        "Expedition (× 1.3): kostet 86.84, 86.84 hält, 86.8 nicht, 100 → danach 13.16",
                        ToString(AvalancheClingCost(expeditionCost)) + ", 100 → " + ToString(after));

            const float beginnerCost = ScaledStaminaCost(cling->costPerSecond, *beginner);
            const AvalancheResult fifty = Avalanche(false, true, 50.0f, after, beginnerCost);
            test::Check(c, test::Near(AvalancheClingCost(beginnerCost), 50.1f, 1e-3f) && fifty == AvalancheResult::Swept,
                        "Einsteiger (× 0.75): kostet 50.1, mit 50 Ausdauer trotzdem mitgerissen",
                        ToString(AvalancheClingCost(beginnerCost)));
        }
        else
        {
            test::Check(c, false, "Lawine auf Expedition", "Zeile Festkrallen oder Expedition fehlt");
            test::Check(c, false, "Lawine auf Einsteiger", "Zeile Festkrallen oder Einsteiger fehlt");
        }
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    std::cout << "== Naturgefahren: Tabellen lesen ==\n";
    int badDifficulties = 0;
    int badItems = 0;
    int badStamina = 0;
    const std::vector<DifficultyRow> difficulties = test::LoadDifficulties(dir, badDifficulties);
    const std::vector<ItemRow> items = test::LoadItems(dir, badItems);
    const std::vector<StaminaRow> stamina = test::LoadStamina(dir, badStamina);
    test::Check(counter, difficulties.size() == 3 && badDifficulties == 0, "DT_Schwierigkeit.csv gelesen (3 Stufen)",
                dir + ": " + std::to_string(difficulties.size()) + " Zeilen, " + std::to_string(badDifficulties) + " fehlerhaft");
    test::Check(counter, !items.empty() && badItems == 0, "DT_Items.csv gelesen",
                dir + ": " + std::to_string(items.size()) + " Zeilen, " + std::to_string(badItems) + " fehlerhaft");
    test::Check(counter, !stamina.empty() && badStamina == 0, "DT_Ausdauer.csv gelesen",
                dir + ": " + std::to_string(stamina.size()) + " Zeilen, " + std::to_string(badStamina) + " fehlerhaft");

    std::cout << "\n== Naturgefahren: Startwerte ==\n";
    TestStartValues(counter);
    std::cout << "\n== Naturgefahren: Steinschlag (10.1) ==\n";
    TestRockfall(counter);
    std::cout << "\n== Naturgefahren: brüchiger Fels (10.1) ==\n";
    TestBrittleRock(counter, difficulties);
    std::cout << "\n== Naturgefahren: Eisbruch (10.2) ==\n";
    TestIce(counter);
    std::cout << "\n== Naturgefahren: Lawine (10.3) ==\n";
    TestAvalanche(counter);
    std::cout << "\n== Naturgefahren: Lawine, Sekunden bis zum Loslassen ==\n";
    TestClingSeconds(counter);
    std::cout << "\n== Naturgefahren: Lawine mit echtem Haken ==\n";
    TestAvalancheWithPiton(counter);
    std::cout << "\n== Naturgefahren: Beben (10.3) ==\n";
    TestQuake(counter);
    std::cout << "\n== Naturgefahren: Werte aus DT_Items.csv, DT_Ausdauer.csv und DT_Schwierigkeit.csv ==\n";
    TestTables(counter, items, stamina, difficulties);
    return test::Finish(counter, "NaturalHazardLogic");
}
