// BossLogicTest.cpp
// Tests für BossLogic (Übergabe 5, Teil F, plus Randfälle).
// Aufruf: boss_test <Ordner Werte> <Ordner Texte>
#include "../BossLogic.h"
#include "../../Tests/StringKeys.h"
#include "../../../Aufgaben_3/Schwierigkeit/DifficultyLogic.h"
#include "../../../Aufgaben_3/Tests/ValueTables.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <algorithm>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";
    constexpr const char* kDefaultTextsDir = "../../Vorbereitung/Texte";
    constexpr int kHits = 8; // Treffer pro Stufe bei 1 bis 2 Spielern
    const float kNaN = std::numeric_limits<float>::quiet_NaN();

    std::string Describe(const BossState& s)
    {
        std::ostringstream out;
        out << "Stufe " << s.stage << ", Treffer " << s.hitsInStage << ", Zeit " << s.timeInStage << ", unverwundbar "
            << s.invulnerableFor << ", bei sich " << s.lucidFor << ", Voicelines " << s.voicelinesUsed << ", fest "
            << s.pinnedFor << (s.fled ? ", geflohen" : "");
        return out.str();
    }

    BossState Hits(BossState s, int count, int hitsPerStage = kHits)
    {
        for (int i = 0; i < count; ++i)
        {
            s = BossOnHit(s, hitsPerStage);
        }
        return s;
    }

    // Stufenwechsel abwarten: 2 s Aufschrei, 4 s bei sich
    BossState WaitThroughChange(BossState s)
    {
        return BossTick(BossTick(s, kBossInvulnerableTimeS), kBossLucidTimeS);
    }

    bool Has(const std::vector<BossAttack>& attacks, BossAttack attack)
    {
        return std::find(attacks.begin(), attacks.end(), attack) != attacks.end();
    }

    BossState StageFive();

    void TestHitsPerStage(test::Counter& c, const std::vector<PlayerCountRow>& players)
    {
        if (players.size() < 4)
        {
            test::Check(c, false, "DT_Spielerzahl.csv: 4 Zeilen");
            return;
        }
        const int one = BossHitsPerStage(RowForPlayers(players, 1));
        const int three = BossHitsPerStage(RowForPlayers(players, 3));
        const int four = BossHitsPerStage(RowForPlayers(players, 4));
        test::Check(c, one == 8 && three == 9 && four == 10, "Treffer pro Stufe: 1 Spieler 8, 3 Spieler 9 (9.2), 4 Spieler 10 (10.4)",
                    std::to_string(one) + " / " + std::to_string(three) + " / " + std::to_string(four));
        PlayerCountRow zero{2, 0.0f, 1.0f, 1.0f};
        test::Check(c, BossHitsPerStage(zero) == 1, "GegnerLeben 0: mindestens 1 Treffer");
    }

    void TestScaledByDifficulty(test::Counter& c, const std::vector<PlayerCountRow>& players,
                                const std::vector<DifficultyRow>& difficulties)
    {
        const DifficultyRow* easy = test::FindByName(difficulties, "Einsteiger");
        const DifficultyRow* normal = test::FindByName(difficulties, "Normal");
        const DifficultyRow* hard = test::FindByName(difficulties, "Expedition");
        if (players.size() < 4 || !easy || !normal || !hard)
        {
            test::Check(c, false, "DT_Spielerzahl.csv und DT_Schwierigkeit.csv: alle Zeilen");
            return;
        }
        const PlayerCountRow& one = RowForPlayers(players, 1);
        const PlayerCountRow& two = RowForPlayers(players, 2);
        const PlayerCountRow& four = RowForPlayers(players, 4);
        test::Check(c, BossHitsPerStage(two, *normal) == 8 && BossHitsPerStage(two, *normal) == BossHitsPerStage(two),
                    "Normal, 2 Spieler: 8 Treffer pro Stufe (wie ohne Schwierigkeit)");
        test::Check(c, BossHitsPerStage(one, *easy) == 6, "Einsteiger, 1 Spieler: 6 Treffer (6.4)",
                    std::to_string(BossHitsPerStage(one, *easy)));
        test::Check(c, BossHitsPerStage(four, *hard) == 13, "Expedition, 4 Spieler: 13 Treffer (8 × 1.3 × 1.25)",
                    std::to_string(BossHitsPerStage(four, *hard)));
        test::Check(c, BossFleeHits(two, *normal) == kBossFleeMinHits && BossFleeHits(four, *hard) == 13 &&
                           BossFleeHits(one, *easy) == 6,
                    "Flucht-Treffer: Normal 8, Expedition 4 Spieler 13, Einsteiger 1 Spieler 6");

        // Flucht mit 13 Treffern: 12 reichen nicht, der 13. schon
        const int fleeHits = BossFleeHits(four, *hard);
        BossState s = StageFive();
        s = BossTick(s, 60.0f, fleeHits);
        for (int i = 0; i < 12; ++i)
        {
            s = BossOnHit(s, 13, fleeHits);
        }
        const bool notYet = !s.fled;
        s = BossOnHit(s, 13, fleeHits);
        test::Check(c, notYet && s.fled, "Expedition, 4 Spieler: flieht erst beim 13. Treffer in Stufe 5");
        test::Check(c, !BossShouldFlee(s, 0) && BossShouldFlee(BossState{5, 1, 60.0f, 0, 0, 4, 0, false}, 0),
                    "fleeHits <= 0 zählt als 1");
    }

    void TestStages(test::Counter& c)
    {
        // Aus der Übergabe
        {
            const BossState s = Hits(BossState{}, 8);
            test::Check(c, s.stage == 2 && s.invulnerableFor == kBossInvulnerableTimeS && s.hitsInStage == 0,
                        "8 Treffer in Stufe 1: Stufe 2 und 2 s Unverwundbarkeit", Describe(s));
        }
        {
            BossState s = Hits(BossState{}, 8);
            s = Hits(s, 5);
            test::Check(c, s.stage == 2 && s.hitsInStage == 0, "Treffer während der Unverwundbarkeit zählen nicht", Describe(s));
        }
        {
            BossState s = BossPinned(BossState{});
            s = BossOnHit(s, kHits);
            test::Check(c, s.hitsInStage == 2, "Festgenagelt zählt ein Treffer als 2", Describe(s));
        }

        // Zusätzlich
        test::Check(c, Hits(BossState{}, 7).stage == 1, "7 Treffer: noch Stufe 1");
        {
            BossState s = Hits(BossState{}, 8);
            s = BossTick(s, 1.9f);
            const bool stillInvulnerable = s.invulnerableFor > 0.0f && BossOnHit(s, kHits).hitsInStage == 0;
            s = BossTick(s, 0.1f);
            s = BossOnHit(s, kHits);
            test::Check(c, stillInvulnerable && s.hitsInStage == 1, "Nach 2 s zählen Treffer wieder (auch im Moment bei sich)",
                        Describe(s));
        }
        {
            BossState s = BossPinned(BossState{});
            s = Hits(s, 4);
            test::Check(c, s.stage == 2, "Festgenagelt: 4 Treffer reichen für eine Stufe", Describe(s));
            test::Check(c, s.pinnedFor == 0.0f, "Stufenwechsel beendet das Festnageln", Describe(s));
        }
        {
            BossState s = BossPinned(Hits(BossState{}, 7));
            s = BossOnHit(s, kHits);
            test::Check(c, s.stage == 2 && s.hitsInStage == 0, "7 + 2 Treffer: Stufe 2, überzähliger Treffer verfällt",
                        Describe(s));
        }
        {
            BossState s = BossPinned(BossState{});
            s = BossTick(s, 4.9f);
            const bool stillPinned = s.pinnedFor > 0.0f;
            s = BossTick(s, 0.1f);
            s = BossOnHit(s, kHits);
            test::Check(c, stillPinned && s.pinnedFor == 0.0f && s.hitsInStage == 1, "Festgenagelt dauert 5 s, danach zählt 1",
                        Describe(s));
        }
        {
            BossState s{};
            for (int stage = 1; stage < 5; ++stage)
            {
                s = WaitThroughChange(Hits(s, kHits));
            }
            const BossState more = WaitThroughChange(Hits(s, kHits * 2));
            test::Check(c, s.stage == 5 && more.stage == 5, "Nach Stufe 5 kommt keine weitere", Describe(more));
        }
        test::Check(c, BossOnHit(BossState{}, 0).stage == 2 && BossOnHit(BossState{}, -5).stage == 2,
                    "hitsPerStage 0 oder negativ zählt als 1");
        {
            BossState s = BossState{};
            s = BossTick(s, -3.0f);
            s = BossTick(s, kNaN);
            test::Check(c, s.timeInStage == 0.0f, "Negatives dt und NaN: keine Zeit vergeht", Describe(s));
        }
    }

    BossState StageFive()
    {
        BossState s{};
        for (int stage = 1; stage < 5; ++stage)
        {
            s = WaitThroughChange(Hits(s, kHits));
        }
        return s;
    }

    void TestFlee(test::Counter& c)
    {
        // Aus der Übergabe: Stufe 5 flieht nach 30 s noch nicht, nach 60 s mit 8 Treffern schon
        {
            BossState s = StageFive();
            s = BossTick(s, 30.0f - s.timeInStage);
            s = Hits(s, 8);
            test::Check(c, s.stage == 5 && !s.fled, "Stufe 5, 30 s und 8 Treffer: flieht noch nicht", Describe(s));
            s = BossTick(s, 30.0f);
            test::Check(c, s.fled, "Stufe 5, 60 s und 8 Treffer: flieht", Describe(s));
        }

        // Zusätzlich
        {
            BossState s = StageFive();
            s = BossTick(s, 60.0f);
            s = Hits(s, 7);
            const bool notYet = !s.fled;
            s = BossOnHit(s, kHits);
            test::Check(c, notYet && s.fled, "Stufe 5, 60 s: flieht beim 8. Treffer", Describe(s));
            const BossState after = BossPinned(Hits(BossTick(s, 10.0f), 3));
            test::Check(c, after.fled && after.hitsInStage == s.hitsInStage && after.pinnedFor == 0.0f,
                        "Nach der Flucht ändern Treffer und Harpune nichts mehr");
        }
        {
            BossState s{};
            s = BossTick(s, 120.0f);
            s = Hits(s, 7);
            test::Check(c, !s.fled, "Stufe 1 flieht nie", Describe(s));
        }
        {
            BossState s = Hits(StageFive(), 8);
            s.timeInStage = 0.0f;
            int fledFrame = -1;
            for (int frame = 1; frame <= 3600 && fledFrame < 0; ++frame) // 60 s bei 60 Bildern pro Sekunde
            {
                s = BossTick(s, 1.0f / 60.0f);
                fledFrame = s.fled ? frame : -1;
            }
            test::Check(c, fledFrame == 3600, "60 Bilder pro Sekunde: Flucht genau im 3600. Bild (60 s)", std::to_string(fledFrame));
        }
        {
            BossState s = StageFive();
            s = BossPinned(BossTick(s, 60.0f));
            s = Hits(s, 4);
            test::Check(c, s.fled, "Festgenagelt in Stufe 5: 4 Treffer zählen als 8, flieht", Describe(s));
        }
    }

    void TestVoicelines(test::Counter& c, const std::vector<std::string>& keys)
    {
        // Aus der Übergabe: der Reihe nach, jede einmal
        std::vector<std::string> heard;
        BossState s{};
        test::Check(c, CurrentVoicelineKey(s).empty(), "Zu Beginn: keine Voiceline");
        for (int stage = 1; stage < 5; ++stage)
        {
            s = Hits(s, kHits);
            const bool silentWhileScreaming = CurrentVoicelineKey(s).empty();
            s = BossTick(s, kBossInvulnerableTimeS);
            const std::string key = CurrentVoicelineKey(s);
            heard.push_back(key);
            s = BossTick(s, kBossLucidTimeS - 0.1f);
            const bool stillLucid = CurrentVoicelineKey(s) == key;
            s = BossTick(s, 0.1f);
            test::Check(c, silentWhileScreaming && stillLucid && CurrentVoicelineKey(s).empty(),
                        "Stufenwechsel nach " + std::to_string(stage + 1) + ": 2 s Schrei, dann 4 s " + key);
        }
        // Stufe 5: nach 29.9 s noch nichts, nach 30 s die fünfte, 4 s lang
        s = BossTick(s, kBossLastVoicelineAtS - 0.1f - s.timeInStage);
        const bool silentBefore = CurrentVoicelineKey(s).empty();
        s = BossTick(s, 0.1f);
        heard.push_back(CurrentVoicelineKey(s));
        s = BossTick(s, kBossLucidTimeS);
        test::Check(c, silentBefore && CurrentVoicelineKey(s).empty(), "Stufe 5: fünfte Voiceline genau nach 30 s, 4 s lang");
        s = BossTick(Hits(BossTick(s, 60.0f), 8), 0.0f);
        test::Check(c, s.fled && CurrentVoicelineKey(s).empty() && s.lucidFor == 0.0f, "Flucht ohne Voiceline");
        std::string all;
        for (const std::string& key : heard)
        {
            all += key + " ";
        }
        test::Check(c, heard == std::vector<std::string>{"VOICELINE_01", "VOICELINE_02", "VOICELINE_03", "VOICELINE_04", "VOICELINE_05"},
                    "Voicelines der Reihe nach, jede einmal (die fünfte nach 30 s in Stufe 5)", all);
        test::Check(c, s.voicelinesUsed == 5 && s.fled, "Nach der Flucht: alle 5 Voicelines gebraucht");

        bool allInCsv = true;
        std::string missing;
        for (int n = 1; n <= kVoicelineCount; ++n)
        {
            if (!test::Contains(keys, VoicelineKey(n)))
            {
                allInCsv = false;
                missing += VoicelineKey(n) + " ";
            }
        }
        test::Check(c, !keys.empty() && allInCsv, "VOICELINE_01 bis _05 stehen in Strings_DE.csv", "fehlen: " + missing);
        test::Check(c, VoicelineKey(0).empty() && VoicelineKey(6).empty(), "VoicelineKey ausserhalb 1..5: leer");

        // Stufenwechsel mitten im Moment: der Moment endet, die nächste Voiceline kommt nach dem Schrei
        {
            BossState t = BossTick(Hits(BossState{}, kHits), kBossInvulnerableTimeS);
            const std::string first = CurrentVoicelineKey(t);
            t = Hits(t, kHits);
            const bool silent = CurrentVoicelineKey(t).empty();
            t = BossTick(t, kBossInvulnerableTimeS);
            test::Check(c, first == "VOICELINE_01" && silent && CurrentVoicelineKey(t) == "VOICELINE_02",
                        "Schnelle Stufenwechsel: Voicelines bleiben in Reihenfolge", Describe(t));
        }
        // Grosses dt: Rest der Zeit zählt schon zum Moment
        {
            const BossState t = BossTick(Hits(BossState{}, kHits), 3.0f);
            test::Check(c, t.invulnerableFor == 0.0f && test::Near(t.lucidFor, 3.0f) && CurrentVoicelineKey(t) == "VOICELINE_01",
                        "dt = 3 s nach dem Wechsel: 2 s Schrei, 1 s vom Moment schon vorbei", Describe(t));
        }
    }

    void TestAttacks(test::Counter& c)
    {
        // Aus der Übergabe
        test::Check(c, AvailableAttacks(3).size() == 4, "In Stufe 3 sind 4 Angriffe verfügbar",
                    std::to_string(AvailableAttacks(3).size()));

        // Zusätzlich
        const std::vector<BossAttack> one = AvailableAttacks(1);
        test::Check(c, one.size() == 2 && Has(one, BossAttack::RemovePitons) && Has(one, BossAttack::FakeRadioVoices),
                    "Stufe 1: Haken ausschlagen, falsche Funkstimmen");
        test::Check(c, AvailableAttacks(2).size() == 3 && Has(AvailableAttacks(2), BossAttack::AttackRope), "Stufe 2: + Seil angreifen");
        test::Check(c, Has(AvailableAttacks(3), BossAttack::SummonCreatures) && !Has(AvailableAttacks(3), BossAttack::AvalancheQuake),
                    "Stufe 3: + Kreaturen rufen, noch keine Lawinen");
        test::Check(c, AvailableAttacks(4).size() == 5 && Has(AvailableAttacks(4), BossAttack::AvalancheQuake),
                    "Stufe 4: + Lawinen und Beben");
        test::Check(c, AvailableAttacks(5).size() == 5, "Stufe 5: alle 5 Angriffe");
        test::Check(c, AvailableAttacks(0).size() == 2 && AvailableAttacks(9).size() == 5, "Stufen ausserhalb 1..5 begrenzt");

        test::Check(c, AttackCooldownFactor(5) == 0.6f && AttackCooldownFactor(4) == 1.0f && AttackCooldownFactor(1) == 1.0f,
                    "Abklingzeiten: Stufe 5 × 0.6, sonst × 1.0");
        test::Check(c, BossScale(1) == 1.0f && BossScale(2) == 1.1f && BossScale(3) == 1.25f && BossScale(4) == 1.5f &&
                           BossScale(5) == 2.0f,
                    "Grösse: 1.0 / 1.1 / 1.25 / 1.5 / 2.0");
        test::Check(c, BossScale(0) == 1.0f && BossScale(7) == 2.0f, "Grösse ausserhalb 1..5 begrenzt");

        BossState s{};
        const bool normal = BossCanAttack(s);
        s = Hits(s, kHits);
        const bool screaming = BossCanAttack(s);
        s = BossTick(s, kBossInvulnerableTimeS);
        const bool lucid = BossCanAttack(s);
        s = BossTick(s, kBossLucidTimeS);
        const bool again = BossCanAttack(s);
        const bool pinned = BossCanAttack(BossPinned(s));
        test::Check(c, normal && !screaming && !lucid && again && !pinned,
                    "Angreifen: nicht beim Schrei, nicht bei sich, nicht festgenagelt");
    }
}

int main(int argc, char** argv)
{
    const std::string valuesDir = argc > 1 ? argv[1] : kDefaultValuesDir;
    const std::string textsDir = argc > 2 ? argv[2] : kDefaultTextsDir;
    test::Counter counter;

    int bad = 0;
    const std::vector<PlayerCountRow> players = test::LoadPlayerCounts(valuesDir, bad);
    const std::vector<DifficultyRow> difficulties = test::LoadDifficulties(valuesDir, bad);
    const std::vector<std::string> keys = test::LoadStringKeys(textsDir);
    test::Check(counter, !players.empty() && bad == 0 && !keys.empty(), "DT_Spielerzahl.csv und Strings_DE.csv gelesen",
                valuesDir + ", " + textsDir);

    std::cout << "\n== Endkampf: Treffer pro Stufe (13.1) ==\n";
    TestHitsPerStage(counter, players);
    TestScaledByDifficulty(counter, players, difficulties);
    std::cout << "\n== Endkampf: Stufen, Unverwundbarkeit, Festnageln (13.1, 13.3) ==\n";
    TestStages(counter);
    std::cout << "\n== Endkampf: Flucht (13.4) ==\n";
    TestFlee(counter);
    std::cout << "\n== Endkampf: Voicelines (13.2) ==\n";
    TestVoicelines(counter, keys);
    std::cout << "\n== Endkampf: Angriffe und Grösse (13.2) ==\n";
    TestAttacks(counter);
    return test::Finish(counter, "BossLogic");
}
