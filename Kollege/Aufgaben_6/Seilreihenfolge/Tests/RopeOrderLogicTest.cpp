// RopeOrderLogicTest.cpp
// Tests für RopeOrderLogic (Übergabe 6, Teil F, plus Randfälle).
// Zusammen mit CanRemovePiton und CanTakePiton aus Seil_Haken/PitonLogic.h, wie es das Spiel verwenden soll.
// Aufruf: rope_order_test   (braucht keine CSV-Dateien)
#include "../RopeOrderLogic.h"
#include "../../../Seil_Haken/PitonLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <cmath>
#include <cstddef>
#include <limits>
#include <string>
#include <vector>

namespace
{
    using Heights = std::vector<float>;
    using Alive = std::vector<bool>;

    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();
    const float kMaxFloat = std::numeric_limits<float>::max();
    const int kMaxInt = std::numeric_limits<int>::max();
    const int kMinInt = std::numeric_limits<int>::min();

    // Aufstellung aus der Übergabe
    const Heights kThree = {120.0f, 115.0f, 108.0f};
    const Alive kThreeAlive = {true, true, true};

    std::string Describe(const std::vector<int>& order)
    {
        std::string out = "{";
        for (std::size_t i = 0; i < order.size(); ++i)
        {
            out += (i == 0 ? "" : ", ") + std::to_string(order[i]);
        }
        return out + "}";
    }

    std::string LeaderAndLast(const Heights& heights, const Alive& alive)
    {
        return "Vorsteiger " + std::to_string(LeaderIndex(heights, alive)) + ", Letzter " +
               std::to_string(LastIndex(heights, alive));
    }

    // Welche Spieler 0..slots−1 dürfen Haken ausschlagen? So fragt das Spiel: CanRemovePiton(IsLastInRope(...))
    std::vector<int> Removers(const Heights& heights, const Alive& alive, int slots)
    {
        std::vector<int> out;
        for (int i = 0; i < slots; ++i)
        {
            if (CanRemovePiton(IsLastInRope(i, heights, alive)))
            {
                out.push_back(i);
            }
        }
        return out;
    }

    void TestHandover(test::Counter& c)
    {
        test::Check(c, LeaderIndex(kThree, kThreeAlive) == 0, "{120, 115, 108}: Vorsteiger 0 (Übergabe)",
                    LeaderAndLast(kThree, kThreeAlive));
        test::Check(c, LastIndex(kThree, kThreeAlive) == 2, "{120, 115, 108}: Letzter 2 (Übergabe)",
                    LeaderAndLast(kThree, kThreeAlive));
        const Heights same = {100.0f, 100.0f};
        const Alive two = {true, true};
        test::Check(c, LastIndex(same, two) == 1, "{100, 100}: Letzter ist Index 1 (Übergabe)", LeaderAndLast(same, two));
        const Alive twoDead = {true, true, false};
        test::Check(c, LastIndex(kThree, twoDead) == 1, "{120, 115, 108}, Spieler 2 tot: Letzter ist 1 (Übergabe)",
                    LeaderAndLast(kThree, twoDead));
        const Heights solo = {250.0f};
        const Alive soloAlive = {true};
        test::Check(c, LeaderIndex(solo, soloAlive) == 0 && LastIndex(solo, soloAlive) == 0,
                    "Nur ein Spieler: Vorsteiger = Letzter = 0 (Übergabe)", LeaderAndLast(solo, soloAlive));
        const Alive nobody = {false, false, false};
        test::Check(c, LeaderIndex(kThree, nobody) == -1 && LastIndex(kThree, nobody) == -1,
                    "Niemand lebt: Vorsteiger und Letzter −1 (Übergabe)", LeaderAndLast(kThree, nobody));
    }

    void TestTies(test::Counter& c)
    {
        const Alive two = {true, true};
        const Heights same = {100.0f, 100.0f};
        test::Check(c, LeaderIndex(same, two) == 0, "{100, 100}: Vorsteiger ist der kleinere Index 0",
                    LeaderAndLast(same, two));
        const Heights threeSame = {50.0f, 50.0f, 50.0f};
        test::Check(c, LeaderIndex(threeSame, kThreeAlive) == 0 && LastIndex(threeSame, kThreeAlive) == 2,
                    "Drei gleich hoch: Vorsteiger 0, Letzter 2", LeaderAndLast(threeSame, kThreeAlive));
        const Alive lastDead = {true, true, false};
        test::Check(c, LastIndex(threeSame, lastDead) == 1, "Drei gleich hoch, Spieler 2 tot: Letzter 1",
                    LeaderAndLast(threeSame, lastDead));
        const Alive firstDead = {false, true, true};
        test::Check(c, LeaderIndex(threeSame, firstDead) == 1, "Drei gleich hoch, Spieler 0 tot: Vorsteiger 1",
                    LeaderAndLast(threeSame, firstDead));

        // Knapp daneben: der kleinste Unterschied entscheidet, es gibt keine Toleranz
        const Heights justBelow = {100.0f, std::nextafter(100.0f, 0.0f)};
        test::Check(c, LeaderIndex(justBelow, two) == 0 && LastIndex(justBelow, two) == 1,
                    "Spieler 1 knapp unter 100: Vorsteiger 0, Letzter 1", LeaderAndLast(justBelow, two));
        const Heights justAbove = {100.0f, std::nextafter(100.0f, 200.0f)};
        test::Check(c, LeaderIndex(justAbove, two) == 1 && LastIndex(justAbove, two) == 0,
                    "Spieler 1 knapp über 100: Vorsteiger 1, Letzter 0 (Index zählt nicht mehr)",
                    LeaderAndLast(justAbove, two));
        const Heights zeros = {0.0f, -0.0f};
        const Heights zerosSwapped = {-0.0f, 0.0f};
        test::Check(c, LeaderIndex(zeros, two) == 0 && LastIndex(zeros, two) == 1 && LeaderIndex(zerosSwapped, two) == 0 &&
                           LastIndex(zerosSwapped, two) == 1,
                    "0.0 und −0.0 sind gleich hoch: Vorsteiger 0, Letzter 1",
                    LeaderAndLast(zeros, two) + " / " + LeaderAndLast(zerosSwapped, two));
        const Heights pairs = {100.0f, 100.0f, 50.0f, 50.0f};
        const Alive four = {true, true, true, true};
        test::Check(c, LeaderIndex(pairs, four) == 0 && LastIndex(pairs, four) == 3,
                    "{100, 100, 50, 50}: Vorsteiger 0, Letzter 3", LeaderAndLast(pairs, four));
    }

    void TestDeadAndInvalidHeights(test::Counter& c)
    {
        const Alive leaderDead = {false, true, true};
        test::Check(c, LeaderIndex(kThree, leaderDead) == 1 && LastIndex(kThree, leaderDead) == 2,
                    "{120, 115, 108}, Spieler 0 tot: Vorsteiger 1, Letzter 2", LeaderAndLast(kThree, leaderDead));
        const Alive middleOnly = {false, true, false};
        test::Check(c, LeaderIndex(kThree, middleOnly) == 1 && LastIndex(kThree, middleOnly) == 1,
                    "Nur der Mittlere lebt: er ist Vorsteiger und Letzter", LeaderAndLast(kThree, middleOnly));
        const Heights nanTop = {kNaN, 115.0f, 108.0f};
        const Heights nanBottom = {120.0f, 115.0f, kNaN};
        test::Check(c, LeaderIndex(nanTop, kThreeAlive) == 1 && LastIndex(nanBottom, kThreeAlive) == 1,
                    "Höhe NaN zählt nicht: Vorsteiger bzw. Letzter ist der Nächste",
                    LeaderAndLast(nanTop, kThreeAlive) + " / " + LeaderAndLast(nanBottom, kThreeAlive));
        const Heights infTop = {kInf, 115.0f, 108.0f};
        const Heights infBottom = {120.0f, 115.0f, -kInf};
        test::Check(c, LeaderIndex(infTop, kThreeAlive) == 1 && LastIndex(infBottom, kThreeAlive) == 1,
                    "+unendlich und −unendlich zählen nicht",
                    LeaderAndLast(infTop, kThreeAlive) + " / " + LeaderAndLast(infBottom, kThreeAlive));
        const Heights allInvalid = {kNaN, kInf, -kInf};
        test::Check(c, LeaderIndex(allInvalid, kThreeAlive) == -1 && LastIndex(allInvalid, kThreeAlive) == -1,
                    "Nur NaN und unendlich: −1 wie niemand lebt", LeaderAndLast(allInvalid, kThreeAlive));
        const Heights negative = {-10.0f, -20.0f, -5.0f};
        test::Check(c, LeaderIndex(negative, kThreeAlive) == 2 && LastIndex(negative, kThreeAlive) == 1,
                    "Negative Höhen {−10, −20, −5}: Vorsteiger 2, Letzter 1", LeaderAndLast(negative, kThreeAlive));
        const Heights extremes = {-kMaxFloat, kMaxFloat};
        const Alive two = {true, true};
        test::Check(c, LeaderIndex(extremes, two) == 1 && LastIndex(extremes, two) == 0,
                    "Grösste endliche Höhen ±3.4e38 zählen normal: Vorsteiger 1, Letzter 0", LeaderAndLast(extremes, two));
    }

    void TestEmptyAndUnequalLists(test::Counter& c)
    {
        const Heights noHeights;
        const Alive noAlive;
        test::Check(c, LeaderIndex(noHeights, noAlive) == -1 && LastIndex(noHeights, noAlive) == -1 &&
                           RopeOrder(noHeights, noAlive).empty(),
                    "Beide Listen leer: −1, Reihenfolge leer");
        test::Check(c, LeaderIndex(noHeights, kThreeAlive) == -1 && LastIndex(kThree, noAlive) == -1,
                    "Nur eine Liste leer: −1 (niemand hat beide Einträge)");
        const Alive twoAlive = {true, true};
        test::Check(c, LeaderIndex(kThree, twoAlive) == 0 && LastIndex(kThree, twoAlive) == 1,
                    "alive kürzer {true, true}: Spieler 2 zählt nicht, Letzter 1", LeaderAndLast(kThree, twoAlive));
        const Heights twoHeights = {120.0f, 115.0f};
        test::Check(c, LastIndex(twoHeights, kThreeAlive) == 1 && !IsLastInRope(2, twoHeights, kThreeAlive),
                    "Höhen kürzer: Spieler 2 ohne Höhe zählt nicht, Letzter 1", LeaderAndLast(twoHeights, kThreeAlive));
    }

    void TestRopeOrder(test::Counter& c)
    {
        const Heights mixed = {100.0f, 130.0f, 90.0f, 110.0f};
        const Alive four = {true, true, true, true};
        const std::vector<int> order = RopeOrder(mixed, four);
        test::Check(c, order == std::vector<int>{1, 3, 0, 2}, "{100, 130, 90, 110}: Reihenfolge {1, 3, 0, 2}",
                    Describe(order));
        const Heights threeSame = {50.0f, 50.0f, 50.0f};
        test::Check(c, RopeOrder(threeSame, kThreeAlive) == std::vector<int>{0, 1, 2},
                    "Drei gleich hoch: Reihenfolge {0, 1, 2}", Describe(RopeOrder(threeSame, kThreeAlive)));
        const Heights pairs = {50.0f, 100.0f, 50.0f, 100.0f};
        test::Check(c, RopeOrder(pairs, four) == std::vector<int>{1, 3, 0, 2},
                    "{50, 100, 50, 100}: Reihenfolge {1, 3, 0, 2} (gleich hoch: kleinerer Index vorne)",
                    Describe(RopeOrder(pairs, four)));

        // Gleichstand-Regel für jede Länge: RopeOrder muss stabil sortieren. std::sort ist nicht stabil, das fällt
        // aber erst ab 17 Einträgen auf (libstdc++ von g++ und clang sortiert bis 16 Einträge per Einfügen und behält
        // dabei zufällig die Index-Reihenfolge). Deshalb 40 gleich hohe Spieler, mehr als je in einer Seilschaft.
        constexpr int kManySame = 40;
        const Heights manySame(static_cast<std::size_t>(kManySame), 50.0f);
        const Alive manyAlive(static_cast<std::size_t>(kManySame), true);
        std::vector<int> indexOrder;
        for (int i = 0; i < kManySame; ++i)
        {
            indexOrder.push_back(i);
        }
        test::Check(c, RopeOrder(manySame, manyAlive) == indexOrder,
                    "40 gleich hoch: Reihenfolge {0, 1, ..., 39} (stabil sortiert, nicht nur bei wenigen Spielern)",
                    Describe(RopeOrder(manySame, manyAlive)));
        const Alive middleDead = {true, false, true};
        test::Check(c, RopeOrder(kThree, middleDead) == std::vector<int>{0, 2}, "Spieler 1 tot: Reihenfolge {0, 2}",
                    Describe(RopeOrder(kThree, middleDead)));
        const Heights withInvalid = {kNaN, 50.0f, 70.0f, 10.0f};
        test::Check(c, RopeOrder(withInvalid, kThreeAlive) == std::vector<int>{2, 1},
                    "NaN-Höhe und Spieler ohne alive-Eintrag fehlen: Reihenfolge {2, 1}",
                    Describe(RopeOrder(withInvalid, kThreeAlive)));
        const Alive nobody = {false, false, false};
        test::Check(c, RopeOrder(kThree, nobody).empty(), "Niemand lebt: Reihenfolge leer");
    }

    void TestIsLastAndLeader(test::Counter& c)
    {
        test::Check(c, !IsLastInRope(0, kThree, kThreeAlive) && !IsLastInRope(1, kThree, kThreeAlive) &&
                           IsLastInRope(2, kThree, kThreeAlive),
                    "{120, 115, 108}: nur Spieler 2 ist der Letzte");
        test::Check(c, IsLeader(0, kThree, kThreeAlive) && !IsLeader(1, kThree, kThreeAlive) &&
                           !IsLeader(2, kThree, kThreeAlive),
                    "{120, 115, 108}: nur Spieler 0 ist Vorsteiger");
        const Alive lastDead = {true, true, false};
        test::Check(c, !IsLastInRope(2, kThree, lastDead) && IsLastInRope(1, kThree, lastDead),
                    "Toter Spieler 2 ist nicht mehr der Letzte, Spieler 1 übernimmt");
        test::Check(c, !IsLastInRope(-1, kThree, kThreeAlive) && !IsLastInRope(3, kThree, kThreeAlive) &&
                           !IsLastInRope(kMaxInt, kThree, kThreeAlive) && !IsLastInRope(kMinInt, kThree, kThreeAlive),
                    "Ungültige Indizes −1, 3, grösster und kleinster int: nicht der Letzte");
        test::Check(c, !IsLeader(-1, kThree, kThreeAlive) && !IsLeader(3, kThree, kThreeAlive),
                    "Ungültige Indizes −1 und 3: nicht Vorsteiger");
        const Alive nobody = {false, false, false};
        test::Check(c, !IsLastInRope(-1, kThree, nobody) && !IsLeader(-1, kThree, nobody) &&
                           !IsLastInRope(0, kThree, nobody),
                    "Niemand lebt: auch Index −1 ist nicht der Letzte (−1 ist kein Spieler)");
        const Heights solo = {250.0f};
        const Alive soloAlive = {true};
        test::Check(c, IsLastInRope(0, solo, soloAlive) && IsLeader(0, solo, soloAlive),
                    "Allein: Vorsteiger und Letzter zugleich");
        const Heights nanPlayer = {kNaN, 115.0f, 108.0f};
        test::Check(c, !IsLeader(0, nanPlayer, kThreeAlive) && !IsLastInRope(0, nanPlayer, kThreeAlive),
                    "Spieler mit NaN-Höhe ist weder Vorsteiger noch Letzter");
    }

    void TestWithPitons(test::Counter& c)
    {
        test::Check(c, Removers(kThree, kThreeAlive, 3) == std::vector<int>{2},
                    "CanRemovePiton(IsLastInRope(...)): nur der Letzte (Spieler 2) darf ausschlagen",
                    Describe(Removers(kThree, kThreeAlive, 3)));
        const Heights solo = {250.0f};
        const Alive soloAlive = {true};
        test::Check(c, CanRemovePiton(IsLastInRope(0, solo, soloAlive)), "Allein: man darf selbst ausschlagen");
        test::Check(c, CanRemovePiton(IsLastInRope(2, kThree, kThreeAlive)) && CanTakePiton(kMaxPitonsPerPerson - 1) &&
                           !(CanRemovePiton(IsLastInRope(2, kThree, kThreeAlive)) && CanTakePiton(kMaxPitonsPerPerson)),
                    "Letzter mit 7 Haken darf ausschlagen, mit vollem Vorrat (8) nicht");

        // Ganzer Ablauf: drei Spieler klettern, der Letzte wechselt
        Heights heights = kThree;
        Alive alive = kThreeAlive;
        heights[2] = 118.0f; // Spieler 2 klettert an Spieler 1 vorbei
        test::Check(c, Removers(heights, alive, 3) == std::vector<int>{1} && LeaderIndex(heights, alive) == 0,
                    "Ablauf: Spieler 2 überholt Spieler 1 (118 > 115), jetzt darf nur Spieler 1 ausschlagen",
                    Describe(Removers(heights, alive, 3)));
        heights[2] = 125.0f; // Spieler 2 steigt jetzt vor
        test::Check(c, RopeOrder(heights, alive) == std::vector<int>{2, 0, 1} && IsLeader(2, heights, alive),
                    "Ablauf: Spieler 2 auf 125 ist Vorsteiger, Reihenfolge {2, 0, 1}",
                    Describe(RopeOrder(heights, alive)));
        alive[1] = false; // der Letzte stürzt tödlich
        test::Check(c, Removers(heights, alive, 3) == std::vector<int>{0} && RopeOrder(heights, alive) == std::vector<int>{2, 0},
                    "Ablauf: Letzter (Spieler 1) tot, jetzt darf Spieler 0 ausschlagen",
                    Describe(Removers(heights, alive, 3)));
        alive[0] = false;
        test::Check(c, Removers(heights, alive, 3) == std::vector<int>{2} && IsLeader(2, heights, alive),
                    "Ablauf: nur noch Spieler 2 lebt, er ist Vorsteiger und Letzter und darf ausschlagen",
                    Describe(Removers(heights, alive, 3)));
        alive[2] = false;
        test::Check(c, Removers(heights, alive, 3).empty() && LastIndex(heights, alive) == -1,
                    "Ablauf: alle tot, niemand darf ausschlagen", Describe(Removers(heights, alive, 3)));
    }

    // Viele Aufstellungen: Reihenfolge, Vorsteiger und Letzter passen immer zusammen
    void TestManyLineups(test::Counter& c)
    {
        const float values[] = {100.0f, 50.0f, 50.0f, -20.0f, kNaN, kInf};
        constexpr int kValueCount = static_cast<int>(sizeof(values) / sizeof(values[0]));
        constexpr int kPlayers = 3;
        int lineups = 0;
        std::string orderProblem;
        std::string countProblem;
        for (int code = 0; code < kValueCount * kValueCount * kValueCount; ++code)
        {
            Heights heights;
            int rest = code;
            for (int p = 0; p < kPlayers; ++p)
            {
                heights.push_back(values[rest % kValueCount]);
                rest /= kValueCount;
            }
            // alive mit 0 bis 4 Einträgen (auch kürzer und länger als heights), jede Kombination lebt/tot einmal
            for (int aliveSize = 0; aliveSize <= kPlayers + 1; ++aliveSize)
            {
                for (int aliveBits = 0; aliveBits < (1 << aliveSize); ++aliveBits)
                {
                    Alive alive;
                    for (int p = 0; p < aliveSize; ++p)
                    {
                        alive.push_back(((aliveBits >> p) & 1) != 0);
                    }
                    ++lineups;
                    const std::vector<int> order = RopeOrder(heights, alive);
                    const int leader = LeaderIndex(heights, alive);
                    const int last = LastIndex(heights, alive);
                    bool ordered = order.empty() ? (leader == -1 && last == -1)
                                                 : (order.front() == leader && order.back() == last);
                    for (std::size_t k = 1; k < order.size(); ++k)
                    {
                        const float above = heights[static_cast<std::size_t>(order[k - 1])];
                        const float below = heights[static_cast<std::size_t>(order[k])];
                        ordered = ordered && (above > below || (above == below && order[k - 1] < order[k]));
                    }
                    int lastCount = 0;
                    int leaderCount = 0;
                    std::size_t counted = 0;
                    for (int i = -1; i <= kPlayers + 1; ++i)
                    {
                        lastCount += IsLastInRope(i, heights, alive) ? 1 : 0;
                        leaderCount += IsLeader(i, heights, alive) ? 1 : 0;
                        const bool counts = i >= 0 && i < kPlayers && i < aliveSize &&
                                            alive[static_cast<std::size_t>(i)] &&
                                            std::isfinite(heights[static_cast<std::size_t>(i)]);
                        counted += counts ? 1 : 0;
                    }
                    const int expected = counted > 0 ? 1 : 0;
                    if (!ordered && orderProblem.empty())
                    {
                        orderProblem = "Aufstellung " + std::to_string(lineups) + ": " + Describe(order);
                    }
                    if ((lastCount != expected || leaderCount != expected || order.size() != counted) &&
                        countProblem.empty())
                    {
                        countProblem = "Aufstellung " + std::to_string(lineups) + ": " + std::to_string(lastCount) +
                                       " Letzte, " + std::to_string(leaderCount) + " Vorsteiger, " +
                                       std::to_string(order.size()) + " in der Reihenfolge";
                    }
                }
            }
        }
        test::Check(c, orderProblem.empty(),
                    std::to_string(lineups) + " Aufstellungen: RopeOrder absteigend, beginnt beim Vorsteiger, endet beim Letzten",
                    orderProblem);
        test::Check(c, countProblem.empty(),
                    std::to_string(lineups) +
                        " Aufstellungen: genau ein Letzter und ein Vorsteiger, wenn jemand zählt, sonst keiner; "
                        "jeder Zählende genau einmal in der Reihenfolge",
                    countProblem);
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Reihenfolge am Seil: Fälle aus der Übergabe ==\n";
    TestHandover(counter);
    std::cout << "\n== Reihenfolge am Seil: Gleichstand und knapp daneben ==\n";
    TestTies(counter);
    std::cout << "\n== Reihenfolge am Seil: Tote, NaN, unendlich, negative Höhen ==\n";
    TestDeadAndInvalidHeights(counter);
    std::cout << "\n== Reihenfolge am Seil: leere und ungleich lange Listen ==\n";
    TestEmptyAndUnequalLists(counter);
    std::cout << "\n== Reihenfolge am Seil: RopeOrder ==\n";
    TestRopeOrder(counter);
    std::cout << "\n== Reihenfolge am Seil: IsLastInRope und IsLeader ==\n";
    TestIsLastAndLeader(counter);
    std::cout << "\n== Reihenfolge am Seil: Haken ausschlagen (CanRemovePiton) ==\n";
    TestWithPitons(counter);
    std::cout << "\n== Reihenfolge am Seil: viele Aufstellungen ==\n";
    TestManyLineups(counter);
    return test::Finish(counter, "RopeOrderLogic");
}
