// FallLogicTest.cpp
// Tests für FallLogic (Übergabe 5, Teil B, plus Randfälle).
// Zusammen mit ApplyFall (Haken) und WearAfterUse (Seil-Abnutzung), wie es das Spiel verwenden soll.
// Aufruf: fall_test <Ordner mit den CSV-Dateien>
#include "../FallLogic.h"
#include "../../../Aufgaben_4/Abnutzung/WearLogic.h"
#include "../../../Aufgaben_4/Tests/Tables.h"
#include "../../../Seil_Haken/PitonLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    const float kNaN = std::numeric_limits<float>::quiet_NaN();

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    const char* Name(FallSeverity s)
    {
        switch (s)
        {
        case FallSeverity::Light:
            return "leicht";
        case FallSeverity::Medium:
            return "mittel";
        case FallSeverity::Hard:
            return "hart";
        }
        return "?";
    }

    void TestDistance(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        {
            const float d = FallDistance(3.0f, 0.5f);
            test::Check(c, test::Near(d, 6.5f) && ClassifyFall(d) == FallSeverity::Medium,
                        "3 m über dem Haken, 0.5 m Schlappseil: 6.5 m, mittel",
                        ToString(d) + " m, " + Name(ClassifyFall(d)));
        }
        {
            const float d = FallDistance(5.0f, 0.0f);
            test::Check(c, test::Near(d, 10.0f) && ClassifyFall(d) == FallSeverity::Hard, "5 m über dem Fixpunkt: 10 m, hart",
                        ToString(d) + " m, " + Name(ClassifyFall(d)));
        }
        {
            const float d = FallDistance(-2.0f, 1.0f);
            test::Check(c, test::Near(d, 1.0f) && ClassifyFall(d) == FallSeverity::Light,
                        "2 m unter dem Fixpunkt, 1 m Schlappseil: 1 m, leicht", ToString(d) + " m, " + Name(ClassifyFall(d)));
        }

        // Zusätzlich
        test::Check(c, FallDistance(0.0f, 0.0f) == 0.0f, "Genau auf dem Fixpunkt, straffes Seil: 0 m");
        test::Check(c, test::Near(FallDistance(0.0f, 2.0f), 2.0f), "Auf dem Fixpunkt, 2 m Schlappseil: 2 m");
        test::Check(c, test::Near(FallDistance(2.0f, -1.0f), 4.0f), "Negatives Schlappseil zählt als 0");
        test::Check(c, FallDistance(kNaN, kNaN) == 0.0f && test::Near(FallDistance(kNaN, 1.0f), 1.0f),
                    "NaN zählt als 0");
    }

    void TestSeverity(test::Counter& c)
    {
        test::Check(c, ClassifyFall(2.99f) == FallSeverity::Light, "2.99 m: leicht");
        test::Check(c, ClassifyFall(3.0f) == FallSeverity::Medium, "3 m: mittel (Grenze)");
        test::Check(c, ClassifyFall(7.99f) == FallSeverity::Medium, "7.99 m: mittel");
        test::Check(c, ClassifyFall(8.0f) == FallSeverity::Hard, "8 m: hart (Grenze)");
        test::Check(c, ClassifyFall(0.0f) == FallSeverity::Light && ClassifyFall(-5.0f) == FallSeverity::Light &&
                           ClassifyFall(kNaN) == FallSeverity::Light,
                    "0 m, negativ und NaN: leicht");
        test::Check(c, IsHardFall(FallSeverity::Hard) && !IsHardFall(FallSeverity::Medium) && !IsHardFall(FallSeverity::Light),
                    "IsHardFall nur bei hart");
        test::Check(c, LoadsPiton(FallSeverity::Hard) && LoadsPiton(FallSeverity::Medium) && !LoadsPiton(FallSeverity::Light),
                    "LoadsPiton bei mittel und hart");
        // 4 m über dem Haken ohne Schlappseil ist genau die Grenze zu hart
        test::Check(c, ClassifyFall(FallDistance(4.0f, 0.0f)) == FallSeverity::Hard &&
                           ClassifyFall(FallDistance(3.9f, 0.0f)) == FallSeverity::Medium,
                    "Ab 4 m über dem Fixpunkt (ohne Schlappseil) ist ein Sturz hart");
    }

    void TestDamage(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(ImpactDamage(10.0f, false), 30.0f), "Aufprall nach 10 m: 30 Schaden",
                    ToString(ImpactDamage(10.0f, false)));
        test::Check(c, test::Near(ImpactDamage(24.0f, false), 100.0f), "Aufprall nach 24 m: 100 Schaden",
                    ToString(ImpactDamage(24.0f, false)));
        test::Check(c, ImpactDamage(10.0f, true) == 0.0f, "Aufprall nach 10 m mit Schirm: 0");
        test::Check(c, !ParachuteCanOpen(5.0f), "Schirm nach 5 m freiem Fall: kann nicht öffnen");
        test::Check(c, test::Near(CaughtFallDamage(FallSeverity::Hard), 5.0f), "Harter, gehaltener Sturz: 5 Schaden");

        // Zusätzlich
        test::Check(c, ImpactDamage(4.0f, false) == 0.0f && ImpactDamage(2.0f, false) == 0.0f, "Bis 4 m: kein Schaden");
        test::Check(c, test::Near(ImpactDamage(5.0f, false), 5.0f), "Aufprall nach 5 m: 5 Schaden");
        test::Check(c, test::Near(ImpactDamage(30.0f, false), 130.0f), "Aufprall nach 30 m: 130 (nach oben offen)");
        test::Check(c, ImpactDamage(-3.0f, false) == 0.0f && ImpactDamage(kNaN, false) == 0.0f, "Negativ und NaN: 0");
        test::Check(c, CaughtFallDamage(FallSeverity::Medium) == 0.0f && CaughtFallDamage(FallSeverity::Light) == 0.0f,
                    "Leichter und mittlerer gehaltener Sturz: 0 Schaden");
        test::Check(c, ParachuteCanOpen(6.0f) && ParachuteCanOpen(40.0f), "Schirm ab 6 m: kann öffnen");
        test::Check(c, !ParachuteCanOpen(5.99f) && !ParachuteCanOpen(kNaN), "Schirm unter 6 m und bei NaN: nicht");
        test::Check(c, IsDeadlyImpact(24.0f, false) && !IsDeadlyImpact(23.9f, false), "24 m ist tödlich, 23.9 m nicht");
        test::Check(c, !IsDeadlyImpact(100.0f, true), "Mit offenem Schirm nie tödlich");
        test::Check(c, IsDeadlyImpact(10.0f, false, 30.0f) && !IsDeadlyImpact(10.0f, false, 31.0f),
                    "10 m mit 30 Leben tödlich, mit 31 nicht");
        test::Check(c, IsDeadlyImpact(0.0f, false, 0.0f), "Ohne Leben: schon tot");

        // Ablauf: Schirm nur, wenn er auch öffnen kann
        const float shortFall = 5.0f;
        test::Check(c, test::Near(ImpactDamage(shortFall, ParachuteCanOpen(shortFall)), 5.0f),
                    "5 m mit Schirm im Rucksack: öffnet nicht, 5 Schaden");
    }

    void TestWithPitonAndRope(test::Counter& c, const std::vector<WearRow>& wear)
    {
        const WearRow* rope = test::FindByName(wear, "Seil");
        test::Check(c, rope != nullptr, "DT_Abnutzung.csv: Zeile Seil gefunden");
        if (!rope)
        {
            return;
        }

        // Harter Sturz: Haken wird belastet, Seil nutzt sich ab
        {
            Piton piton{3, false};
            float ropeWear = 0.0f;
            const FallSeverity s = ClassifyFall(FallDistance(5.0f, 0.0f));
            if (IsHardFall(s) && LoadsPiton(s))
            {
                const bool held = PitonHoldsFall(piton);
                piton = ApplyFall(piton);
                ropeWear = WearAfterUse(ropeWear, *rope);
                test::Check(c, held && piton.fallsLeft == 2 && test::Near(ropeWear, 0.05f),
                            "Harter Sturz: Haken hält (3 → 2), Seil-Abnutzung + 0.05", ToString(ropeWear));
            }
            else
            {
                test::Check(c, false, "Harter Sturz: Haken hält (3 → 2), Seil-Abnutzung + 0.05", Name(s));
            }
        }
        // Mittlerer Sturz: belastet den Haken, das Seil nutzt sich nicht ab
        {
            Piton piton{3, false};
            const FallSeverity s = ClassifyFall(FallDistance(3.0f, 0.5f));
            if (LoadsPiton(s))
            {
                piton = ApplyFall(piton);
            }
            test::Check(c, s == FallSeverity::Medium && piton.fallsLeft == 2 && !IsHardFall(s),
                        "Mittlerer Sturz: Haken belastet (3 → 2), keine Seil-Abnutzung", Name(s));
        }
        // Leichter Sturz: weder Haken noch Seil
        {
            const FallSeverity s = ClassifyFall(FallDistance(0.5f, 0.5f));
            test::Check(c, s == FallSeverity::Light && !LoadsPiton(s) && !IsHardFall(s),
                        "Leichter Sturz: belastet weder Haken noch Seil", Name(s));
        }
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    std::cout << "== Sturz: Fallhöhe (4.2) ==\n";
    TestDistance(counter);
    std::cout << "\n== Sturz: Stärke ==\n";
    TestSeverity(counter);
    std::cout << "\n== Sturz: Schaden und Notfallschirm (6.4, 8.1) ==\n";
    TestDamage(counter);

    std::cout << "\n== Sturz: zusammen mit Haken und Seil-Abnutzung ==\n";
    int bad = 0;
    const std::vector<WearRow> wear = test::LoadWear(dir, bad);
    test::Check(counter, !wear.empty() && bad == 0, "DT_Abnutzung.csv gelesen",
                dir + ": " + std::to_string(wear.size()) + " Zeilen, " + std::to_string(bad) + " fehlerhaft");
    TestWithPitonAndRope(counter, wear);
    return test::Finish(counter, "FallLogic");
}
