// RespawnLogicTest.cpp
// Tests für RespawnLogic (Übergabe 5, Teil C, plus Randfälle).
// Aufruf: respawn_test   (braucht keine CSV-Dateien)
#include "../RespawnLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <string>
#include <vector>

namespace
{
    void TestLastCamp(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, TeamLastCamp({1, 2, 2}) == 2, "Lager {1, 2, 2} erreicht: Team-Lager 2",
                    std::to_string(TeamLastCamp({1, 2, 2})));
        test::Check(c, RespawnCamp(TeamLastCamp({1, 2, 2})) == 2, "Respawn in Lager 2");
        test::Check(c, TeamLastCamp({}) == 0, "Leere Liste: Lager 0 (Start)");

        // Zusätzlich
        test::Check(c, TeamLastCamp({0, 0}) == 0, "Noch niemand im Lager: Start");
        test::Check(c, TeamLastCamp({4, 1}) == 4, "Einer in Lager IV: 4");
        test::Check(c, TeamLastCamp({-3, 9}) == kLastCamp, "Ungültige Werte werden begrenzt (9 → 4)");
        test::Check(c, TeamLastCamp({-3}) == kStartCamp, "Ungültige Werte werden begrenzt (-3 → 0)");
        test::Check(c, RespawnCamp(0) == 0 && RespawnCamp(4) == 4 && RespawnCamp(7) == 4 && RespawnCamp(-1) == 0,
                    "RespawnCamp begrenzt auf 0..4");
    }

    void TestWipe(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, TeamWiped({false, false, false}), "Alle tot: TeamWiped true");

        // Zusätzlich
        test::Check(c, !TeamWiped({false, true, false}), "Einer lebt: false");
        test::Check(c, !TeamWiped({true}), "Solo lebt: false");
        test::Check(c, TeamWiped({false}), "Solo tot: true");
        test::Check(c, !TeamWiped({}), "Leere Liste: false (kein Team)");
        // Ganzes Team tot: alle im letzten Lager
        const int camp = TeamLastCamp({3, 3, 2, 3});
        test::Check(c, TeamWiped({false, false, false, false}) && RespawnCamp(camp) == 3,
                    "Ganzes Team tot nach Lager III: alle beginnen in Lager 3");
    }

    void TestWaiting(test::Counter& c)
    {
        test::Check(c, WaitingPlayerJoinCamp(3) == 3, "Wartender steigt im aktuell letzten Lager (3) ein");
        test::Check(c, WaitingPlayerJoinCamp(9) == 4 && WaitingPlayerJoinCamp(-1) == 0, "WaitingPlayerJoinCamp begrenzt");
        test::Check(c, !WaitingPlayerCanJoin(2, 2), "Team noch nicht im nächsten Lager: warten");
        test::Check(c, WaitingPlayerCanJoin(2, 3), "Team erreicht Lager 3: Wartender aus Lager 2 kann einsteigen");
        test::Check(c, !WaitingPlayerCanJoin(4, 4), "Im letzten Lager gibt es kein nächstes");

        // Ablauf: Spieler stirbt nach Lager 2, wartet, Team erreicht Lager 3
        const int respawn = RespawnCamp(TeamLastCamp({2, 2, 2}));
        const int teamNow = TeamLastCamp({2, 3, 3});
        test::Check(c, respawn == 2 && WaitingPlayerCanJoin(respawn, teamNow) && WaitingPlayerJoinCamp(teamNow) == 3,
                    "Ablauf: stirbt nach Lager 2, wartet, steigt in Lager 3 ein");
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Respawn: letztes Lager (6.2) ==\n";
    TestLastCamp(counter);
    std::cout << "\n== Respawn: ganzes Team tot ==\n";
    TestWipe(counter);
    std::cout << "\n== Respawn: warten und einsteigen ==\n";
    TestWaiting(counter);
    return test::Finish(counter, "RespawnLogic");
}
