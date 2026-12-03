// PitonLogicTest.cpp
// Tests für PitonLogic (Übergabe, Abschnitt 5, plus einige Randfälle).
#include "../PitonLogic.h"
#include "TestUtil.h"

#include <cmath>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <string>

namespace
{
    // Testwerte (keine Spielwerte)
    constexpr int kDistributionSamples = 3000;

    std::string ToString(const Piton& p)
    {
        std::ostringstream out;
        out << "fallsLeft = " << p.fallsLeft << ", bent = " << (p.bent ? "true" : "false");
        return out.str();
    }

    void TestNewPiton(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        {
            const Piton p = NewPiton(0.0f);
            test::Check(c, p.fallsLeft == 1, "NewPiton(0.0): fallsLeft = 1", ToString(p));
        }
        {
            const Piton p = NewPiton(1.0f);
            test::Check(c, p.fallsLeft == 3, "NewPiton(1.0): fallsLeft = 3", ToString(p));
        }
        {
            const Piton p = NewPiton(0.5f);
            test::Check(c, p.fallsLeft == 2, "NewPiton(0.5): fallsLeft = 2", ToString(p));
        }

        // Zusätzlich: Grenzen der Abschnitte, Werte ausserhalb, Verteilung
        test::Check(c, NewPiton(0.33f).fallsLeft == 1 && NewPiton(0.34f).fallsLeft == 2,
                    "Grenze bei 1/3: 0.33 -> 1, 0.34 -> 2");
        test::Check(c, NewPiton(0.66f).fallsLeft == 2 && NewPiton(0.67f).fallsLeft == 3,
                    "Grenze bei 2/3: 0.66 -> 2, 0.67 -> 3");
        test::Check(c, NewPiton(-0.5f).fallsLeft == kMinFalls && NewPiton(7.0f).fallsLeft == kMaxFalls,
                    "Werte ausserhalb 0..1 werden begrenzt");
        test::Check(c, NewPiton(std::numeric_limits<float>::quiet_NaN()).fallsLeft == kMinFalls,
                    "NaN ergibt einen gültigen Haken (kMinFalls)");
        test::Check(c, !NewPiton(0.0f).bent && !NewPiton(1.0f).bent, "Neuer Haken ist nie verbogen");

        // Brüchiger Fels (Übergabe 5, Teil A): immer 1 Sturz, egal welcher Zufall
        {
            const Piton p = NewPiton(1.0f, true);
            test::Check(c, p.fallsLeft == kBrittleRockFalls && p.fallsLeft == 1 && !p.bent,
                        "NewPiton(1.0, brüchig): fallsLeft = 1, nicht verbogen", ToString(p));
        }
        test::Check(c, NewPiton(0.0f, true).fallsLeft == 1 && NewPiton(0.5f, true).fallsLeft == 1 &&
                           NewPiton(std::numeric_limits<float>::quiet_NaN(), true).fallsLeft == 1,
                    "NewPiton(..., brüchig): bei 0.0, 0.5 und NaN immer 1 Sturz");
        test::Check(c, NewPiton(1.0f, false).fallsLeft == 3 && NewPiton(1.0f).fallsLeft == 3,
                    "NewPiton(1.0, false) und NewPiton(1.0) ohne zweiten Wert: wie bisher 3 Stürze");
        test::Check(c, PitonWarning(NewPiton(1.0f, true)), "Haken in brüchigem Fels warnt sofort (hält nur 1 Sturz)");

        constexpr int kChoices = kMaxFalls - kMinFalls + 1;
        int count[kChoices] = {};
        bool allInRange = true;
        for (int i = 0; i < kDistributionSamples; ++i)
        {
            // gleichmässig verteilte Werte von 0 bis knapp unter 1
            const float r = (static_cast<float>(i) + 0.5f) / static_cast<float>(kDistributionSamples);
            const int falls = NewPiton(r).fallsLeft;
            if (falls < kMinFalls || falls > kMaxFalls)
            {
                allInRange = false;
                continue;
            }
            ++count[falls - kMinFalls];
        }
        const int expected = kDistributionSamples / kChoices;
        bool evenlySpread = true;
        std::string counts;
        for (int i = 0; i < kChoices; ++i)
        {
            evenlySpread = evenlySpread && std::abs(count[i] - expected) <= 1;
            counts += (i > 0 ? " / " : "") + std::to_string(count[i]);
        }
        test::Check(c, allInRange && evenlySpread, "Jede Haltbarkeit (1, 2, 3 Stürze) ist gleich wahrscheinlich",
                    counts);
    }

    void TestFalls(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        {
            const Piton p = ApplyFall(Piton{3, false});
            test::Check(c, p.fallsLeft == 2 && !p.bent, "fallsLeft = 3, ein Sturz: fallsLeft = 2, bent = false",
                        ToString(p));
        }
        {
            const Piton p = ApplyFall(Piton{2, false});
            test::Check(c, p.fallsLeft == 1 && p.bent, "fallsLeft = 2, ein Sturz: fallsLeft = 1, bent = true",
                        ToString(p));
        }
        {
            const Piton p = ApplyFall(Piton{1, true});
            test::Check(c, p.fallsLeft == 0 && PitonBroke(p), "fallsLeft = 1, ein Sturz: fallsLeft = 0, PitonBroke = true",
                        ToString(p));
        }
        test::Check(c, PitonWarning(Piton{1, true}), "PitonWarning bei fallsLeft = 1: true");
        test::Check(c, !PitonWarning(Piton{3, false}), "PitonWarning bei fallsLeft = 3: false");

        // Zusätzlich
        test::Check(c, PitonWarning(Piton{1, false}),
                    "PitonWarning bei neuem Haken mit fallsLeft = 1 (noch nicht verbogen): true");
        test::Check(c, !PitonWarning(Piton{2, false}), "PitonWarning bei fallsLeft = 2: false");
        test::Check(c, !PitonWarning(Piton{0, true}), "Gerissener Haken warnt nicht mehr");
        {
            const Piton p = ApplyFall(ApplyFall(Piton{0, true}));
            test::Check(c, p.fallsLeft == 0 && PitonBroke(p), "Weitere Stürze auf gerissenen Haken: bleibt 0",
                        ToString(p));
        }
        {
            // Ganzer Lebenslauf eines Hakens mit 3 Stürzen: man sieht es kommen
            Piton p = NewPiton(1.0f);
            const bool warnedBeforeFirst = PitonWarning(p);
            p = ApplyFall(p);
            const bool warnedAfterFirst = PitonWarning(p);
            p = ApplyFall(p);
            const bool warnedAfterSecond = PitonWarning(p);
            const bool brokeAfterSecond = PitonBroke(p);
            p = ApplyFall(p);
            test::Check(c, !warnedBeforeFirst && !warnedAfterFirst && warnedAfterSecond && !brokeAfterSecond &&
                               PitonBroke(p),
                        "Haken mit 3 Stürzen: warnt erst nach dem zweiten, ist nach dem dritten gerissen", ToString(p));
        }
        {
            // Ein Haken mit 1 Sturz warnt schon vor dem ersten Sturz
            Piton p = NewPiton(0.0f);
            const bool warnedBefore = PitonWarning(p);
            p = ApplyFall(p);
            test::Check(c, warnedBefore && PitonBroke(p), "Haken mit 1 Sturz: warnt schon vorher, ist nach dem ersten gerissen",
                        ToString(p));
        }

        // Fängt der Haken den Sturz noch? (Übergabe 5, Teil A: der letzte Sturz wird noch gefangen)
        test::Check(c, PitonHoldsFall(Piton{1, true}), "PitonHoldsFall(fallsLeft = 1): true (letzter Sturz wird gefangen)");
        test::Check(c, PitonHoldsFall(Piton{3, false}), "PitonHoldsFall(fallsLeft = 3): true");
        test::Check(c, !PitonHoldsFall(Piton{0, true}), "PitonHoldsFall(fallsLeft = 0): false (Haken ist weg)");
        test::Check(c, !PitonHoldsFall(Piton{-1, true}), "PitonHoldsFall(fallsLeft = -1): false (ungültig)");
        {
            // Haken mit 2 Stürzen: zwei Stürze werden gefangen, der dritte nicht
            Piton p = NewPiton(0.5f);
            const bool first = PitonHoldsFall(p);
            p = ApplyFall(p);
            const bool second = PitonHoldsFall(p);
            p = ApplyFall(p);
            const bool third = PitonHoldsFall(p);
            test::Check(c, first && second && !third && PitonBroke(p),
                        "Haken mit 2 Stürzen: fängt den 1. und 2. Sturz, den 3. nicht mehr", ToString(p));
        }
    }

    void TestPlaceAndRemove(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle (Übergabe 1), angepasst in Übergabe 5, Teil A
        test::Check(c, CanPlacePiton(8, true), "CanPlacePiton(8, true): true (8 Haken im Vorrat)");
        test::Check(c, !CanPlacePiton(7, false), "CanPlacePiton(7, false): false (kein Fels)");
        test::Check(c, CanPlacePiton(7, true), "CanPlacePiton(7, true): true");
        test::Check(c, !CanRemovePiton(false), "CanRemovePiton(false): false");
        test::Check(c, CanRemovePiton(true), "CanRemovePiton(true): true");

        // Zusätzlich
        test::Check(c, !CanPlacePiton(0, true), "CanPlacePiton(0, true): false (kein Haken im Vorrat)");
        test::Check(c, CanPlacePiton(1, true), "CanPlacePiton(1, true): true (der letzte Haken)");
        test::Check(c, CanPlacePiton(9, true), "CanPlacePiton(9, true): true (keine Grenze nach oben)");
        test::Check(c, !CanPlacePiton(-1, true), "CanPlacePiton(-1, true): false (ungültig)");
        test::Check(c, !CanPlacePiton(0, false), "CanPlacePiton(0, false): false");

        // Einstecken beim Ausschlagen (Übergabe 5, Teil A)
        test::Check(c, CanTakePiton(7), "CanTakePiton(7): true (danach 8)");
        test::Check(c, !CanTakePiton(8), "CanTakePiton(8): false (Vorrat voll)");
        test::Check(c, CanTakePiton(0), "CanTakePiton(0): true");
        test::Check(c, !CanTakePiton(9), "CanTakePiton(9): false");
        test::Check(c, !CanTakePiton(-1), "CanTakePiton(-1): false (ungültig)");
        test::Check(c, CanRemovePiton(true) && CanTakePiton(kMaxPitonsPerPerson - 1) &&
                           !(CanRemovePiton(true) && CanTakePiton(kMaxPitonsPerPerson)),
                    "Ausschlagen = CanRemovePiton && CanTakePiton: mit vollem Vorrat nicht möglich");
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Haken: neuer Haken (4.4) ==\n";
    TestNewPiton(counter);
    std::cout << "\n== Haken: Stürze, Warnung, Reissen (4.4) ==\n";
    TestFalls(counter);
    std::cout << "\n== Haken: Setzen und Ausschlagen (4.1, 4.4) ==\n";
    TestPlaceAndRemove(counter);
    return test::Finish(counter, "PitonLogic");
}
