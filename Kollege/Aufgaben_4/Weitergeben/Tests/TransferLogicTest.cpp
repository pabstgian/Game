// TransferLogicTest.cpp
// Tests für TransferLogic (Übergabe 4, Abschnitt 5, plus einige Randfälle).
// Zusammen mit Roll aus Abnutzung/WearLogic.h, wie es das Spiel verwenden soll.
// Aufruf: transfer_test   (braucht keine CSV-Dateien)
#include "../TransferLogic.h"
#include "../../Abnutzung/WearLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <limits>
#include <sstream>
#include <string>

namespace
{
    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    float Chance(float distance, Hands hands = Hands::BothFree, bool up = false, bool storm = false)
    {
        return CatchChance(distance, up, hands, storm);
    }

    void TestRope(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(RopeTransferTime(10.0f), 20.0f), "RopeTransferTime(10): 20 s",
                    ToString(RopeTransferTime(10.0f)));
        test::Check(c, !CanSendOnRope(true, false), "CanSendOnRope(true, false): false (Sender nicht gesichert)");

        // Zusätzlich
        test::Check(c, CanSendOnRope(true, true), "CanSendOnRope(true, true): true");
        test::Check(c, !CanSendOnRope(false, true) && !CanSendOnRope(false, false), "Nicht am selben Seil: false");
        test::Check(c, test::Near(RopeTransferTime(8.0f), 16.0f), "8 m (Seilabstand): 16 s");
        test::Check(c, RopeTransferTime(0.0f) == 0.0f && RopeTransferTime(-3.0f) == 0.0f &&
                           RopeTransferTime(std::numeric_limits<float>::quiet_NaN()) == 0.0f,
                    "0 m, negativer Abstand und NaN: 0 s");
    }

    void TestCatch(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(Chance(2.0f), 0.95f), "CatchChance(2, false, BothFree, false): 0.95", ToString(Chance(2.0f)));
        test::Check(c, test::Near(Chance(6.0f), 0.625f), "CatchChance(6, false, BothFree, false): 0.625",
                    ToString(Chance(6.0f)));
        test::Check(c, test::Near(Chance(10.0f), 0.30f), "CatchChance(10, false, BothFree, false): 0.30",
                    ToString(Chance(10.0f)));
        test::Check(c, Chance(11.0f) == 0.0f && Chance(11.0f, Hands::OneFree, true, true) == 0.0f, "CatchChance(11, ...): 0");
        test::Check(c, test::Near(Chance(2.0f, Hands::OneFree), 0.665f), "CatchChance(2, false, OneFree, false): 0.665",
                    ToString(Chance(2.0f, Hands::OneFree)));
        test::Check(c, Chance(2.0f, Hands::NoneFree) == 0.0f, "CatchChance(2, false, NoneFree, false): 0");
        test::Check(c, test::Near(Chance(2.0f, Hands::BothFree, true, true), 0.532f),
                    "CatchChance(2, true, BothFree, true): 0.532 (0.95 × 0.8 × 0.7)",
                    ToString(Chance(2.0f, Hands::BothFree, true, true)));

        // Zusätzlich
        test::Check(c, test::Near(Chance(0.0f), 0.95f) && test::Near(Chance(-1.0f), 0.95f), "0 m und negativer Abstand: 0.95");
        test::Check(c, Chance(10.01f) == 0.0f, "Knapp über 10 m: 0 (Item fällt)");
        test::Check(c, Chance(std::numeric_limits<float>::quiet_NaN()) == 0.0f, "Abstand NaN: 0");
        test::Check(c, test::Near(Chance(10.0f, Hands::OneFree, true, true), 0.3f * 0.7f * 0.8f * 0.7f),
                    "Alles zusammen bei 10 m: 0.30 × 0.7 × 0.8 × 0.7 ≈ 0.118", ToString(Chance(10.0f, Hands::OneFree, true, true)));
        test::Check(c, Chance(1.0f, Hands::NoneFree, false, false) == 0.0f, "Keine Hand frei: 0, auch ganz nah");
        test::Check(c, Chance(2.0f, static_cast<Hands>(42)) == 0.0f, "Unbekannter Hands-Wert: 0");
        bool falling = true;
        float previous = Chance(0.0f);
        for (int step = 1; step <= 24; ++step)
        {
            const float now = Chance(0.5f * static_cast<float>(step));
            falling = falling && now <= previous;
            previous = now;
        }
        test::Check(c, falling, "Fang-Chance wird mit der Entfernung nie grösser (0 bis 12 m)");
    }

    void TestWithRoll(test::Counter& c)
    {
        // So entscheidet das Spiel, ob gefangen wird
        const float chance = Chance(6.0f);
        test::Check(c, Roll(chance, 0.6f) && !Roll(chance, 0.7f), "6 m: Zufall 0.6 gefangen, 0.7 fällt (Chance 0.625)");
        test::Check(c, !Roll(Chance(2.0f, Hands::NoneFree), 0.0f), "Keine Hand frei: nie gefangen, auch bei Zufall 0");
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Weitergeben: am Seil ==\n";
    TestRope(counter);
    std::cout << "\n== Weitergeben: Zuwerfen ==\n";
    TestCatch(counter);
    std::cout << "\n== Weitergeben: aus dem Hängen werfen, Fangen mit E ==\n";
    test::Check(counter, test::Near(CatchChance(2.0f, false, Hands::BothFree, false, true), 0.76f),
                "Werfer hängt: 0.95 x 0.8 = 0.76");
    test::Check(counter, CatchChance(2.0f, false, Hands::BothFree, false, false, false) == 0.0f,
                "E nicht gedrückt: Chance 0, das Item fällt");
    test::Check(counter, test::Near(CatchChance(2.0f, false, Hands::BothFree, false, false, true), 0.95f),
                "E gedrückt: normale Chance 0.95");
    std::cout << "\n== Weitergeben: mit Roll ==\n";
    TestWithRoll(counter);
    return test::Finish(counter, "TransferLogic");
}
