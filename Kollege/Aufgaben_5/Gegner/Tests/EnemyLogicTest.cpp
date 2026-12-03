// EnemyLogicTest.cpp
// Tests für EnemyLogic (Übergabe 5, Teil E, plus Randfälle) mit den Werten aus DT_Gegner.csv.
// Aufruf: enemy_test <Ordner mit den CSV-Dateien>
#include "../EnemyLogic.h"
#include "../../Tests/Tables.h"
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

    const char* Name(DiverPhase p)
    {
        switch (p)
        {
        case DiverPhase::Circling: return "Circling";
        case DiverPhase::Warning: return "Warning";
        case DiverPhase::Diving: return "Diving";
        case DiverPhase::Grabbing: return "Grabbing";
        case DiverPhase::Stunned: return "Stunned";
        case DiverPhase::Fleeing: return "Fleeing";
        }
        return "?";
    }

    const char* Name(CrawlerPhase p)
    {
        switch (p)
        {
        case CrawlerPhase::Hidden: return "Hidden";
        case CrawlerPhase::Revealed: return "Revealed";
        case CrawlerPhase::Attacking: return "Attacking";
        case CrawlerPhase::Retreating: return "Retreating";
        case CrawlerPhase::PulledOff: return "PulledOff";
        case CrawlerPhase::Dead: return "Dead";
        }
        return "?";
    }

    const char* Name(GnawerPhase p)
    {
        switch (p)
        {
        case GnawerPhase::Approaching: return "Approaching";
        case GnawerPhase::Gnawing: return "Gnawing";
        case GnawerPhase::Fleeing: return "Fleeing";
        }
        return "?";
    }

    DiverInputs Target(float distanceM)
    {
        DiverInputs in;
        in.targetDistanceM = distanceM;
        return in;
    }

    // ---- CSV ----------------------------------------------------------------

    void TestCsv(test::Counter& c, const std::vector<EnemyRow>& enemies, const std::vector<ItemRow>& items)
    {
        const EnemyRow* diver = test::FindByName(enemies, "Sturzflieger");
        const EnemyRow* crawler = test::FindByName(enemies, "Felskrabbler");
        const EnemyRow* gnawer = test::FindByName(enemies, "Seilnager");
        const EnemyRow* nest = test::FindByName(enemies, "Nest");
        test::Check(c, enemies.size() == 4 && diver && crawler && gnawer && nest, "DT_Gegner.csv: 4 Gegner",
                    std::to_string(enemies.size()) + " Zeilen");
        if (!diver || !crawler || !gnawer || !nest)
        {
            return;
        }
        test::Check(c, diver->health == 60.0f && diver->damage == 15.0f && diver->speed == 18.0f &&
                           diver->perception == 60.0f && diver->attackDistance == 3.0f,
                    "Sturzflieger: 60 Leben, 15 Schaden, 18 m/s, 60 m, 3 m");
        test::Check(c, diver->loot1 == "Flieger-Federn" && diver->lootMin1 == 1 && diver->lootMax1 == 3 &&
                           diver->loot2 == "Flieger-Krallen" && diver->lootMin2 == 0 && diver->lootMax2 == 1,
                    "Sturzflieger: Flieger-Federn 1–3, Flieger-Krallen 0–1");
        test::Check(c, crawler->health == 90.0f && test::Near(crawler->speed, 1.5f) && crawler->perception == 8.0f &&
                           test::Near(crawler->attackDistance, 1.5f) && crawler->loot2.empty(),
                    "Felskrabbler: 90 Leben, 1.5 m/s, 8 m, 1.5 m, keine Beute2");
        test::Check(c, gnawer->health == 25.0f && gnawer->damage == 1.0f && test::Near(gnawer->attackDistance, 0.5f),
                    "Seilnager: 25 Leben, 1 Seil-Schaden pro s, 0.5 m");
        test::Check(c, nest->health == 200.0f && nest->damage == 0.0f && nest->loot1 == "Altmetall" && nest->lootMax1 == 3,
                    "Nest: 200 Leben, 0 Schaden, Altmetall 1–3");

        // Beutenamen müssen in DT_Items.csv stehen
        std::string missing;
        for (const EnemyRow& enemy : enemies)
        {
            for (const std::string* loot : {&enemy.loot1, &enemy.loot2})
            {
                if (!loot->empty() && !test::FindByName(items, *loot))
                {
                    missing += (missing.empty() ? "" : ", ") + *loot;
                }
            }
        }
        test::Check(c, missing.empty(), "Alle Beutenamen stehen in DT_Items.csv", "fehlen: " + missing);

        // Konstanten passen zu den Tabellen
        test::Check(c, gnawer->damage == kGnawerRopeDamagePerSec, "Schaden Seilnager = kGnawerRopeDamagePerSec");
        const ItemRow* protector = test::FindByName(items, "Seilschutz");
        test::Check(c, protector && protector->effect == "SeilnagerSchaden" && protector->value == kRopeProtectorFactor,
                    "Seilschutz in DT_Items.csv: Wirkung SeilnagerSchaden, Wert = kRopeProtectorFactor (0.5)");
    }

    void TestParser(test::Counter& c)
    {
        const std::vector<std::string> header = SplitCsvLine(
            "Name,Leben,Schaden,Tempo,Wahrnehmung,Angriffsabstand,Beute1,Min1,Max1,Beute2,Min2,Max2");
        test::Check(c, ParseEnemyRow(header, "Test,1,2,3,4,5,,0,0,,0,0").has_value(), "Zeile ohne Beute: gültig");
        test::Check(c, !ParseEnemyRow(header, "Test,1,2,3,4,5,,0,0,,0").has_value(), "Ein Feld zu wenig: ungültig");
        test::Check(c, !ParseEnemyRow(header, "Test,viel,2,3,4,5,,0,0,,0,0").has_value(), "Leben keine Zahl: ungültig");
        test::Check(c, !ParseEnemyRow(header, "Test,1,2,3,4,5,,0,1.5,,0,0").has_value(), "Max1 keine ganze Zahl: ungültig");
        const std::vector<std::string> noLoot2 =
            SplitCsvLine("Name,Leben,Schaden,Tempo,Wahrnehmung,Angriffsabstand,Beute1,Min1,Max1,Min2,Max2");
        test::Check(c, !ParseEnemyRow(noLoot2, "Test,1,2,3,4,5,,0,0,0,0").has_value(), "Spalte Beute2 fehlt: ungültig");
        const std::vector<std::string> reordered = SplitCsvLine(
            "Leben,Name,Schaden,Tempo,Wahrnehmung,Angriffsabstand,Beute1,Min1,Max1,Beute2,Min2,Max2,Neu");
        const auto row = ParseEnemyRow(reordered, "7,Test,2,3,4,5,X,1,2,,0,0,egal");
        test::Check(c, row && row->name == "Test" && row->health == 7.0f && row->loot1 == "X",
                    "Andere Spaltenreihenfolge und zusätzliche Spalte: gültig");
    }

    void TestScaling(test::Counter& c, const EnemyRow& diver, const std::vector<DifficultyRow>& difficulties,
                     const std::vector<PlayerCountRow>& players)
    {
        const DifficultyRow* expedition = test::FindDifficulty(difficulties, "Expedition");
        const DifficultyRow* normal = test::FindDifficulty(difficulties, "Normal");
        test::Check(c, expedition && normal && !players.empty(), "DT_Schwierigkeit.csv und DT_Spielerzahl.csv gelesen");
        if (!expedition || !normal || players.empty())
        {
            return;
        }
        const EnemyRow hard = ScaledEnemyRow(diver, *expedition, RowForPlayers(players, 4));
        test::Check(c, test::Near(hard.health, 97.5f), "Sturzflieger auf Expedition mit 4 Spielern: 97.5 Leben (60 × 1.25 × 1.3)",
                    ToString(hard.health));
        test::Check(c, test::Near(hard.damage, 20.625f), "… und 20.625 Schaden (15 × 1.25 × 1.1)", ToString(hard.damage));
        test::Check(c, hard.perception == diver.perception && hard.loot1 == diver.loot1,
                    "Skalierung ändert nur Leben und Schaden");
        const EnemyRow solo = ScaledEnemyRow(diver, *normal, RowForPlayers(players, 1));
        test::Check(c, test::Near(solo.health, 60.0f) && test::Near(solo.damage, 15.0f), "Normal, 1 Spieler: unverändert");
    }

    void TestGnawerScaling(test::Counter& c, const EnemyRow& gnawer, const std::vector<DifficultyRow>& difficulties,
                           const std::vector<PlayerCountRow>& players)
    {
        const DifficultyRow* expedition = test::FindDifficulty(difficulties, "Expedition");
        const DifficultyRow* normal = test::FindDifficulty(difficulties, "Normal");
        const DifficultyRow* easy = test::FindDifficulty(difficulties, "Einsteiger");
        if (!expedition || !normal || !easy || players.size() < 4)
        {
            test::Check(c, false, "DT_Schwierigkeit.csv und DT_Spielerzahl.csv vollständig");
            return;
        }
        test::Check(c, test::Near(GnawerRopeDamagePerSec(gnawer, *normal), 1.0f) &&
                           test::Near(GnawerRopeDamagePerSec(gnawer, *expedition), 1.25f) &&
                           test::Near(GnawerRopeDamagePerSec(gnawer, *easy), 0.8f),
                    "Seil-Schaden pro s: Normal 1.0, Expedition 1.25, Einsteiger 0.8");
        const EnemyRow two = ScaledEnemyRow(gnawer, *expedition, RowForPlayers(players, 2));
        const EnemyRow four = ScaledEnemyRow(gnawer, *expedition, RowForPlayers(players, 4));
        test::Check(c, test::Near(two.damage, 1.25f) && test::Near(four.damage, 1.25f),
                    "ScaledEnemyRow Seilnager: Schaden nur mit Schwierigkeit, nicht mit Spielerzahl", ToString(four.damage));
        test::Check(c, test::Near(four.health, 25.0f * 1.25f * 1.3f), "… Leben skaliert weiter mit beidem",
                    ToString(four.health));
        test::Check(c, RopeSnaps(RopeDamageAfter(8.0f, false, GnawerRopeDamagePerSec(gnawer, *expedition))) &&
                           !RopeSnaps(RopeDamageAfter(7.9f, false, GnawerRopeDamagePerSec(gnawer, *expedition))),
                    "Expedition: Seil reisst nach 8 s Nagen");
    }

    // ---- Sturzflieger -------------------------------------------------------

    void TestDiver(test::Counter& c, const EnemyRow& row)
    {
        // Aus der Übergabe-Tabelle
        {
            const DiverState s = Next(DiverState{}, Target(50.0f), 0.1f, row);
            test::Check(c, s.phase == DiverPhase::Warning, "Sturzflieger sieht Ziel in 50 m, Pause vorbei: Circling → Warning",
                        Name(s.phase));
        }
        {
            const DiverState s = Next(DiverState{DiverPhase::Warning, 0.0f, 0.0f}, Target(50.0f), 1.5f, row);
            test::Check(c, s.phase == DiverPhase::Diving, "Warning nach 1.5 s: Diving", Name(s.phase));
        }
        {
            DiverInputs in = Target(30.0f);
            in.hit = true;
            const DiverState s = Next(DiverState{DiverPhase::Diving, 0.5f, 0.0f}, in, 0.1f, row);
            test::Check(c, s.phase == DiverPhase::Stunned, "Diving, getroffen: Stunned", Name(s.phase));
        }
        {
            DiverInputs in = Target(30.0f);
            in.flareDistanceM = 15.0f;
            const DiverState s = Next(DiverState{}, in, 0.1f, row);
            test::Check(c, s.phase == DiverPhase::Fleeing, "Signalpistole in 15 m: Fleeing", Name(s.phase));
        }

        // Zusätzlich: Wahrnehmung und Pause
        test::Check(c, Next(DiverState{}, Target(60.0f), 0.1f, row).phase == DiverPhase::Warning &&
                           Next(DiverState{}, Target(61.0f), 0.1f, row).phase == DiverPhase::Circling,
                    "Wahrnehmung 60 m: bei 60 m Warning, bei 61 m nicht");
        test::Check(c, Next(DiverState{}, DiverInputs{}, 0.1f, row).phase == DiverPhase::Circling &&
                           Next(DiverState{}, Target(kNaN), 0.1f, row).phase == DiverPhase::Circling,
                    "Kein Ziel (negativ oder NaN): bleibt Circling");
        test::Check(c, Next(DiverState{DiverPhase::Circling, 0.0f, 5.0f}, Target(20.0f), 0.1f, row).phase == DiverPhase::Circling,
                    "Pause noch nicht vorbei: bleibt Circling");
        {
            DiverState s{DiverPhase::Warning, 0.0f, 0.0f};
            for (int i = 0; i < 14; ++i)
            {
                s = Next(s, Target(50.0f), 0.1f, row);
            }
            const bool stillWarning = s.phase == DiverPhase::Warning;
            s = Next(s, Target(50.0f), 0.1f, row);
            test::Check(c, stillWarning && s.phase == DiverPhase::Diving, "Warning: 14 × 0.1 s noch Warning, 15 × 0.1 s Diving",
                        Name(s.phase));
        }
        {
            const DiverState s = Next(DiverState{DiverPhase::Diving, 1.0f, 0.0f}, Target(3.0f), 0.1f, row);
            test::Check(c, s.phase == DiverPhase::Grabbing && s.phaseTime == 0.0f, "Diving, Ziel in 3 m: Grabbing", Name(s.phase));
        }
        {
            const DiverState s = Next(DiverState{DiverPhase::Diving, 1.0f, 0.0f}, Target(70.0f), 0.1f, row);
            test::Check(c, s.phase == DiverPhase::Circling && s.cooldownLeft == kDiverAttackCooldownS,
                        "Diving, Ziel verloren: Circling mit 10 s Pause", Name(s.phase));
        }
        {
            const DiverState held = Next(DiverState{DiverPhase::Grabbing, 0.0f, 0.0f}, Target(0.0f), 1.9f, row);
            const DiverState released = Next(held, Target(0.0f), 0.1f, row);
            test::Check(c, held.phase == DiverPhase::Grabbing && released.phase == DiverPhase::Circling &&
                               released.cooldownLeft == kDiverAttackCooldownS,
                        "Grabbing: trägt 2 s, lässt dann los, 10 s Pause", Name(released.phase));
        }
        {
            DiverInputs in = Target(30.0f);
            in.hit = true;
            DiverState s = Next(DiverState{DiverPhase::Diving, 0.5f, 0.0f}, in, 0.1f, row);
            const float cooldownAtHit = s.cooldownLeft;
            s = Next(s, Target(30.0f), 2.0f, row);
            test::Check(c, cooldownAtHit == kDiverAttackCooldownS && s.phase == DiverPhase::Circling && test::Near(s.cooldownLeft, 8.0f),
                        "Stunned 2 s, dann Circling, Pause läuft schon (noch 8 s)", ToString(s.cooldownLeft));
        }
        {
            DiverInputs flare;
            flare.flareDistanceM = 20.0f;
            DiverInputs farFlare;
            farFlare.flareDistanceM = 20.5f;
            test::Check(c, Next(DiverState{}, flare, 0.1f, row).phase == DiverPhase::Fleeing &&
                               Next(DiverState{}, farFlare, 0.1f, row).phase == DiverPhase::Circling,
                        "Signalpistole: 20 m verscheucht, 20.5 m nicht");
            const DiverState diving = Next(DiverState{DiverPhase::Diving, 0.5f, 0.0f}, flare, 0.1f, row);
            test::Check(c, diving.phase == DiverPhase::Fleeing && diving.cooldownLeft == kDiverAttackCooldownS,
                        "Signalpistole mitten im Sturzflug: Fleeing, Angriff vorbei (10 s Pause)");
            const DiverState fled = Next(DiverState{DiverPhase::Fleeing, 7.9f, 0.0f}, Target(10.0f), 0.1f, row);
            const DiverState stillFleeing = Next(DiverState{DiverPhase::Fleeing, 7.0f, 0.0f}, Target(10.0f), 0.1f, row);
            test::Check(c, fled.phase == DiverPhase::Circling && stillFleeing.phase == DiverPhase::Fleeing,
                        "Fleeing dauert 8 s, dann Circling");
            const DiverState again = Next(DiverState{DiverPhase::Fleeing, 7.9f, 0.0f}, flare, 0.1f, row);
            test::Check(c, again.phase == DiverPhase::Fleeing && again.phaseTime == 0.0f, "Neuer Schuss im Fleeing: Flucht beginnt von vorn");
        }
        {
            DiverInputs in = Target(10.0f);
            in.hit = true;
            const DiverState s = Next(DiverState{DiverPhase::Warning, 0.5f, 0.0f}, in, 0.1f, row);
            test::Check(c, s.phase == DiverPhase::Warning, "Treffer während Warning: kein Stunned (nur im Sturzflug)", Name(s.phase));
        }
        {
            const DiverState before{DiverPhase::Warning, 0.5f, 3.0f};
            const DiverState s = Next(before, Target(50.0f), -1.0f, row);
            const DiverState n = Next(before, Target(50.0f), kNaN, row);
            test::Check(c, s.phaseTime == 0.5f && s.cooldownLeft == 3.0f && n.phaseTime == 0.5f && n.cooldownLeft == 3.0f,
                        "Negatives dt und NaN: keine Zeit vergeht");
        }
        {
            // Ganzer Ablauf: Angriff, loslassen, Pause, nächster Angriff erst nach 10 s
            DiverState s{};
            s = Next(s, Target(40.0f), 0.1f, row);     // Warning
            s = Next(s, Target(40.0f), 1.5f, row);     // Diving
            s = Next(s, Target(2.0f), 0.5f, row);      // Grabbing
            s = Next(s, Target(0.0f), 2.0f, row);      // Circling, 10 s Pause
            const bool circling = s.phase == DiverPhase::Circling;
            s = Next(s, Target(40.0f), 9.0f, row);
            const bool waited = s.phase == DiverPhase::Circling;
            s = Next(s, Target(40.0f), 1.0f, row);
            test::Check(c, circling && waited && s.phase == DiverPhase::Warning,
                        "Ablauf: Warnung, Sturzflug, Packen, Loslassen, nach 10 s Pause wieder Warnung", Name(s.phase));
        }
    }

    // ---- Felskrabbler -------------------------------------------------------

    void TestCrawler(test::Counter& c, const EnemyRow& row)
    {
        CrawlerInputs grab;
        grab.grabbed = true;
        // Aus der Übergabe-Tabelle
        test::Check(c, Next(CrawlerState{}, grab, 0.1f, row).phase == CrawlerPhase::Revealed, "Felskrabbler, Spieler greift ihn: Revealed");

        // Zusätzlich
        CrawlerInputs near;
        near.playerDistanceM = 0.9f;
        CrawlerInputs atOne;
        atOne.playerDistanceM = 1.0f;
        test::Check(c, Next(CrawlerState{}, near, 0.1f, row).phase == CrawlerPhase::Revealed &&
                           Next(CrawlerState{}, atOne, 0.1f, row).phase == CrawlerPhase::Hidden,
                    "Spieler näher als 1 m: Revealed, genau 1 m: bleibt Hidden");
        test::Check(c, Next(CrawlerState{}, CrawlerInputs{}, 5.0f, row).phase == CrawlerPhase::Hidden, "Niemand da: bleibt Hidden");
        {
            const CrawlerState s = Next(CrawlerState{CrawlerPhase::Revealed, 0.0f}, atOne, 0.5f, row);
            test::Check(c, s.phase == CrawlerPhase::Attacking, "Revealed nach 0.5 s, Spieler in 1 m: Attacking", Name(s.phase));
        }
        {
            const CrawlerState s = Next(CrawlerState{CrawlerPhase::Revealed, 0.0f}, CrawlerInputs{}, 0.5f, row);
            test::Check(c, s.phase == CrawlerPhase::Retreating, "Revealed nach 0.5 s, Spieler weg: gleich Retreating", Name(s.phase));
        }
        {
            const CrawlerState s = Next(CrawlerState{CrawlerPhase::Attacking, 0.0f}, atOne, 1.0f, row);
            test::Check(c, s.phase == CrawlerPhase::Retreating, "Attacking nach 1 s: Retreating", Name(s.phase));
        }
        {
            const CrawlerState early = Next(CrawlerState{CrawlerPhase::Retreating, 0.0f}, CrawlerInputs{}, 2.9f, row);
            const CrawlerState done = Next(early, CrawlerInputs{}, 0.1f, row);
            test::Check(c, early.phase == CrawlerPhase::Retreating && done.phase == CrawlerPhase::Hidden,
                        "Retreating 3 s, dann Hidden", Name(done.phase));
        }
        {
            CrawlerInputs harpoon;
            harpoon.harpoonHit = true;
            const CrawlerState pulled = Next(CrawlerState{CrawlerPhase::Attacking, 0.3f}, harpoon, 0.1f, row);
            const CrawlerState dead = Next(pulled, CrawlerInputs{}, 1.0f, row);
            const CrawlerState stillDead = Next(dead, grab, 10.0f, row);
            test::Check(c, pulled.phase == CrawlerPhase::PulledOff && dead.phase == CrawlerPhase::Dead &&
                               stillDead.phase == CrawlerPhase::Dead,
                        "Harpune trifft: PulledOff, dann tot (bleibt tot)", Name(stillDead.phase));
            test::Check(c, Next(CrawlerState{}, harpoon, 0.1f, row).phase == CrawlerPhase::PulledOff,
                        "Harpune trifft auch im Versteck");
        }
        {
            // Ganzer Ablauf: greifen, zeigen, stossen, zurück, wieder versteckt
            CrawlerState s{};
            s = Next(s, grab, 0.1f, row);
            s = Next(s, grab, 0.5f, row);
            const bool attacked = s.phase == CrawlerPhase::Attacking;
            s = Next(s, CrawlerInputs{}, 1.0f, row);
            s = Next(s, CrawlerInputs{}, 3.0f, row);
            test::Check(c, attacked && s.phase == CrawlerPhase::Hidden, "Ablauf: greifen → zeigen → stossen → zurück → versteckt",
                        Name(s.phase));
        }
    }

    void TestCrawlerVeins(test::Counter& c, const EnemyRow& row)
    {
        const CrawlerState hidden{};
        test::Check(c, row.perception == 8.0f, "Felskrabbler: Wahrnehmung 8 m (DT_Gegner.csv)");
        test::Check(c, CrawlerVeinsVisible(hidden, 8.0f, row) && CrawlerVeinsVisible(hidden, 0.0f, row) &&
                           !CrawlerVeinsVisible(hidden, 8.1f, row),
                    "Violette Adern: bis 8 m sichtbar, ab 8.1 m nicht");
        test::Check(c, !CrawlerVeinsVisible(hidden, kNone, row) && !CrawlerVeinsVisible(hidden, kNaN, row),
                    "Kein Spieler oder NaN: nicht sichtbar");
        CrawlerState dead{};
        dead.phase = CrawlerPhase::Dead;
        test::Check(c, !CrawlerVeinsVisible(dead, 2.0f, row), "Tot: keine Adern");
    }

    void TestNestTable(test::Counter& c, const std::vector<NestRow>& nests, const std::vector<EnemyRow>& enemies,
                       const EnemyRow& nestEnemy)
    {
        bool valid = true;
        std::string bad;
        for (const NestRow& n : nests)
        {
            const bool ok = test::FindByName(enemies, n.enemy) != nullptr && n.enemy != "Nest" && n.maxActive >= 1 &&
                            n.intervalS > 0.0f && n.lootFactor >= 1 && n.altitude >= 1200.0f && n.altitude <= 4350.0f;
            if (!ok)
            {
                valid = false;
                bad += n.name + " ";
            }
        }
        test::Check(c, valid, "DT_Nester.csv: Gegner aus DT_Gegner.csv, MaxAktiv >= 1, Intervall > 0, Höhe am Berg", bad);

        const NestRow* big = test::FindByName(nests, "N02_Hoehle_Gross");
        const NestRow* storm = test::FindByName(nests, "N07_Sturmzone");
        if (!big || !storm)
        {
            test::Check(c, false, "DT_Nester.csv: N02_Hoehle_Gross und N07_Sturmzone vorhanden");
            return;
        }
        test::Check(c, big->enemy == "Felskrabbler" && big->maxActive == 3 && big->intervalS == 20.0f && big->lootFactor == 2,
                    "N02_Hoehle_Gross: Felskrabbler, 3 aktiv, alle 20 s, Beute × 2");

        // Sturmzone: alle 15 s statt 20 s
        NestState s{};
        s = Next(s, NestInputs{}, 14.9f, *storm);
        const bool notYet = !s.spawnNow;
        s = Next(s, NestInputs{}, 0.1f, *storm);
        test::Check(c, notYet && s.spawnNow, "N07_Sturmzone: spawnt nach 15 s");
        test::Check(c, !NestShouldSpawn(15.0f, storm->maxActive, false, *storm) &&
                           NestShouldSpawn(15.0f, storm->maxActive - 1, false, *storm),
                    "N07_Sturmzone: höchstens MaxAktiv gleichzeitig");
        NestRow broken = *storm;
        broken.intervalS = kNaN;
        broken.maxActive = 0;
        test::Check(c, !NestShouldSpawn(100.0f, 0, false, broken), "MaxAktiv 0: spawnt nie");
        broken.maxActive = 3;
        test::Check(c, !NestShouldSpawn(19.9f, 0, false, broken) && NestShouldSpawn(20.0f, 0, false, broken),
                    "Intervall NaN: wie kNestSpawnIntervalS (20 s)");

        // Beute: Nest in DT_Gegner.csv gibt 1 bis 3 Altmetall, grosses Nest doppelt
        const std::vector<LootDrop> normalLoot = RollNestLoot(nestEnemy, *storm, 0.0f, 0.0f);
        const std::vector<LootDrop> bigLoot = RollNestLoot(nestEnemy, *big, 0.99f, 0.0f);
        const NestRow* small = test::FindByName(nests, "N01_Untere_Wand");
        const std::vector<LootDrop> smallLoot = small ? RollNestLoot(nestEnemy, *small, 0.99f, 0.0f) : std::vector<LootDrop>{};
        test::Check(c, normalLoot.size() == 1 && normalLoot[0].amount == 2 && bigLoot.size() == 1 && bigLoot[0].amount == 6 &&
                           smallLoot.size() == 1 && smallLoot[0].amount == 3,
                    "Nest-Beute mal BeuteFaktor: Sturmzone 1 × 2 = 2, Höhle 3 × 2 = 6, untere Wand 3 × 1 = 3");
    }

    // ---- Seilnager ----------------------------------------------------------

    void TestGnawer(test::Counter& c, const EnemyRow& row)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, RopeSnaps(RopeDamageAfter(10.0f, false)), "Seilnager 10 s Nagen ohne Schutz: Seil reisst",
                    ToString(RopeDamageAfter(10.0f, false)));
        test::Check(c, test::Near(RopeDamageAfter(10.0f, true), 5.0f) && !RopeSnaps(RopeDamageAfter(10.0f, true)),
                    "Gleich, mit Seilschutz: Seil hält (5 Schaden)", ToString(RopeDamageAfter(10.0f, true)));

        // Zusätzlich
        test::Check(c, !RopeSnaps(9.9f) && RopeSnaps(10.0f), "Seil reisst ab 10 Seil-Schaden");
        test::Check(c, RopeDamageAfter(-3.0f, false) == 0.0f && RopeDamageAfter(kNaN, false) == 0.0f, "Negativ und NaN: 0");
        test::Check(c, RepairRopeDamage(7.0f, false) == 7.0f && RepairRopeDamage(7.0f, true) == 0.0f,
                    "Seil-Schaden bleibt bis zur Reparatur im Lager");
        test::Check(c, RepairRopeDamage(-2.0f, false) == 0.0f && RepairRopeDamage(kNaN, false) == 0.0f,
                    "Reparatur: negativ und NaN: 0");
        // Schaden über zwei Angriffe: 6 + 6 reisst, mit Reparatur dazwischen nicht
        test::Check(c, RopeSnaps(RopeDamageAfter(6.0f, false) + RepairRopeDamage(RopeDamageAfter(6.0f, false), false)) &&
                           !RopeSnaps(RopeDamageAfter(6.0f, false) + RepairRopeDamage(RopeDamageAfter(6.0f, false), true)),
                    "Zwei Angriffe à 6 s: reisst ohne Reparatur, hält mit Reparatur im Lager");
        test::Check(c, test::Near(RopeDamageAfter(4.0f, false, 2.5f), 10.0f), "Mit anderem Schaden pro Sekunde (2.5): 4 s → 10");

        GnawerInputs atRope;
        atRope.ropeDistanceM = 0.3f;
        {
            const GnawerState s = Next(GnawerState{}, atRope, 0.1f, row);
            test::Check(c, s.phase == GnawerPhase::Gnawing && s.ropeDamageThisTick == 0.0f,
                        "Seil in 0.3 m: Approaching → Gnawing", Name(s.phase));
        }
        {
            GnawerInputs far;
            far.ropeDistanceM = 3.0f;
            test::Check(c, Next(GnawerState{}, far, 0.1f, row).phase == GnawerPhase::Approaching, "Seil in 3 m: noch Approaching");
            test::Check(c, Next(GnawerState{GnawerPhase::Gnawing, 1.0f, 0.0f}, far, 0.1f, row).phase == GnawerPhase::Approaching,
                        "Seil weg: zurück zu Approaching");
        }
        {
            // 10 s nagen in Schritten von 0.5 s: Seil reisst. Mit Seilschutz nicht.
            GnawerState s{GnawerPhase::Gnawing, 0.0f, 0.0f};
            GnawerState p = s;
            GnawerInputs protectedRope = atRope;
            protectedRope.ropeProtector = true;
            float total = 0.0f;
            float totalProtected = 0.0f;
            for (int i = 0; i < 20; ++i)
            {
                s = Next(s, atRope, 0.5f, row);
                p = Next(p, protectedRope, 0.5f, row);
                total += s.ropeDamageThisTick;
                totalProtected += p.ropeDamageThisTick;
            }
            test::Check(c, test::Near(total, 10.0f) && RopeSnaps(total), "Zustandsautomat: 10 s nagen ohne Schutz → 10, Seil reisst",
                        ToString(total));
            test::Check(c, test::Near(totalProtected, 5.0f) && !RopeSnaps(totalProtected),
                        "Zustandsautomat: 10 s nagen mit Seilschutz → 5, Seil hält", ToString(totalProtected));
        }
        {
            GnawerInputs hit = atRope;
            hit.hit = true;
            GnawerInputs knife = atRope;
            knife.knife = true;
            GnawerInputs flare = atRope;
            flare.flareDistanceM = 5.0f;
            const GnawerState gnawing{GnawerPhase::Gnawing, 2.0f, 0.0f};
            test::Check(c, Next(gnawing, hit, 0.1f, row).phase == GnawerPhase::Fleeing &&
                               Next(gnawing, knife, 0.1f, row).phase == GnawerPhase::Fleeing &&
                               Next(gnawing, flare, 0.1f, row).phase == GnawerPhase::Fleeing,
                        "Treffer, Messer oder Signalpistole: Fleeing");
            const GnawerState fled = Next(Next(gnawing, hit, 0.1f, row), atRope, 1.0f, row);
            test::Check(c, fled.phase == GnawerPhase::Fleeing && fled.ropeDamageThisTick == 0.0f,
                        "Fleeing bleibt Fleeing und nagt nicht mehr");
            test::Check(c, Next(GnawerState{}, hit, 0.1f, row).phase == GnawerPhase::Fleeing, "Treffer schon beim Anschleichen: Fleeing");
        }
    }

    // ---- Nest ---------------------------------------------------------------

    void TestNest(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, NestShouldSpawn(20.0f, 2, false), "Nest, 2 aktiv, 20 s vorbei: spawnt");
        test::Check(c, !NestShouldSpawn(20.0f, 3, false), "Nest, 3 aktiv: spawnt nicht");

        // Zusätzlich
        test::Check(c, !NestShouldSpawn(19.9f, 0, false), "19.9 s: noch nicht");
        test::Check(c, !NestShouldSpawn(100.0f, 0, true), "Zerstört: nie");
        {
            NestState s{};
            NestInputs in;
            in.activeSpawned = 0;
            int spawns = 0;
            for (int i = 0; i < 200; ++i) // 20 s in Schritten von 0.1 s
            {
                s = Next(s, in, 0.1f);
                spawns += s.spawnNow ? 1 : 0;
            }
            test::Check(c, spawns == 1 && s.sinceLastSpawn < 0.01f, "Zustand: nach 20 s genau ein Spawn, Timer neu",
                        std::to_string(spawns));
        }
        {
            NestState s{};
            int spawnFrame = -1;
            for (int frame = 1; frame <= 1200 && spawnFrame < 0; ++frame) // 20 s bei 60 Bildern pro Sekunde
            {
                s = Next(s, NestInputs{}, 1.0f / 60.0f);
                spawnFrame = s.spawnNow ? frame : -1;
            }
            test::Check(c, spawnFrame == 1200, "60 Bilder pro Sekunde: Spawn genau im 1200. Bild (20 s)", std::to_string(spawnFrame));
        }
        {
            NestState s{25.0f, false, false};
            NestInputs full;
            full.activeSpawned = 3;
            s = Next(s, full, 1.0f);
            const bool waited = !s.spawnNow;
            NestInputs two;
            two.activeSpawned = 2;
            s = Next(s, two, 0.1f);
            test::Check(c, waited && s.spawnNow, "Voll (3): wartet; sobald einer weg ist, spawnt es sofort");
        }
        {
            NestState s{19.0f, false, false};
            NestInputs destroy;
            destroy.destroyed = true;
            s = Next(s, destroy, 5.0f);
            const NestState later = Next(s, NestInputs{}, 30.0f);
            test::Check(c, s.destroyed && !s.spawnNow && !later.spawnNow && NestLootAvailable(later),
                        "Zerstört: kein Spawn mehr, Beute freigegeben");
            test::Check(c, !NestLootAvailable(NestState{}), "Nicht zerstört: Beute nicht freigegeben");
        }
    }

    // ---- Beute --------------------------------------------------------------

    void TestLoot(test::Counter& c, const std::vector<EnemyRow>& enemies)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, LootAmount(1, 3, 0.0f) == 1 && LootAmount(1, 3, 0.5f) == 2 && LootAmount(1, 3, 0.99f) == 3,
                    "Beute 1 bis 3, random 0.0 / 0.5 / 0.99: 1 / 2 / 3",
                    std::to_string(LootAmount(1, 3, 0.0f)) + " / " + std::to_string(LootAmount(1, 3, 0.5f)) + " / " +
                        std::to_string(LootAmount(1, 3, 0.99f)));

        // Zusätzlich
        test::Check(c, LootAmount(1, 3, 1.0f) == 3, "random 1.0: höchstens max (3)");
        test::Check(c, LootAmount(1, 3, kNaN) == 1 && LootAmount(1, 3, -2.0f) == 1 && LootAmount(1, 3, 7.0f) == 3,
                    "NaN, negativ und über 1: begrenzt");
        test::Check(c, LootAmount(0, 1, 0.49f) == 0 && LootAmount(0, 1, 0.5f) == 1, "Beute 0 bis 1: unter 0.5 → 0, ab 0.5 → 1");
        test::Check(c, LootAmount(1, 1, 0.7f) == 1, "Beute 1 bis 1: immer 1");
        test::Check(c, LootAmount(3, 1, 0.9f) == 3 && LootAmount(-2, -1, 0.5f) == 0, "max < min: min; negative Werte: 0");
        test::Check(c, LootAmount(0, std::numeric_limits<int>::max(), 1.0f) == std::numeric_limits<int>::max(),
                    "Riesige Werte: kein Überlauf");

        const EnemyRow* diver = test::FindByName(enemies, "Sturzflieger");
        const EnemyRow* crawler = test::FindByName(enemies, "Felskrabbler");
        if (!diver || !crawler)
        {
            test::Check(c, false, "Beute: Sturzflieger und Felskrabbler in DT_Gegner.csv");
            return;
        }
        {
            const std::vector<LootDrop> drops = RollLoot(*diver, 0.0f, 0.0f);
            test::Check(c, drops.size() == 1 && drops[0].item == "Flieger-Federn" && drops[0].amount == 1,
                        "Sturzflieger, Zufall 0 / 0: 1 Flieger-Federn, keine Krallen (0 fällt weg)");
        }
        {
            const std::vector<LootDrop> drops = RollLoot(*diver, 0.99f, 0.99f);
            test::Check(c, drops.size() == 2 && drops[0].amount == 3 && drops[1].item == "Flieger-Krallen" && drops[1].amount == 1,
                        "Sturzflieger, Zufall 0.99 / 0.99: 3 Flieger-Federn, 1 Flieger-Krallen");
        }
        {
            const std::vector<LootDrop> drops = RollLoot(*crawler, 0.5f, 0.99f);
            test::Check(c, drops.size() == 1 && drops[0].item == "Krabbler-Panzer" && drops[0].amount == 1,
                        "Felskrabbler: immer 1 Krabbler-Panzer, Beute2 leer");
        }
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    int badEnemies = 0;
    int badItems = 0;
    int badDifficulties = 0;
    int badPlayers = 0;
    const std::vector<EnemyRow> enemies = test::LoadEnemies(dir, badEnemies);
    const std::vector<ItemRow> items = test::LoadItems(dir, badItems);
    const std::vector<DifficultyRow> difficulties = test::LoadDifficulties(dir, badDifficulties);
    const std::vector<PlayerCountRow> players = test::LoadPlayerCounts(dir, badPlayers);

    std::cout << "== Gegner: DT_Gegner.csv (9.1) ==\n";
    test::Check(counter, !enemies.empty() && badEnemies == 0 && !items.empty() && badItems == 0 && badDifficulties == 0 &&
                             badPlayers == 0,
                "DT_Gegner.csv, DT_Items.csv, DT_Schwierigkeit.csv und DT_Spielerzahl.csv gelesen",
                dir + ": " + std::to_string(enemies.size()) + " Gegner, " + std::to_string(badEnemies) + " fehlerhaft");
    TestCsv(counter, enemies, items);
    std::cout << "\n== Gegner: ParseEnemyRow ==\n";
    TestParser(counter);

    const EnemyRow* diver = test::FindByName(enemies, "Sturzflieger");
    const EnemyRow* crawler = test::FindByName(enemies, "Felskrabbler");
    const EnemyRow* gnawer = test::FindByName(enemies, "Seilnager");
    if (!diver || !crawler || !gnawer)
    {
        test::Check(counter, false, "Sturzflieger, Felskrabbler und Seilnager in DT_Gegner.csv");
        return test::Finish(counter, "EnemyLogic");
    }

    std::cout << "\n== Gegner: Skalierung (Schwierigkeit und Spielerzahl) ==\n";
    TestScaling(counter, *diver, difficulties, players);
    TestGnawerScaling(counter, *gnawer, difficulties, players);
    std::cout << "\n== Gegner: Sturzflieger (9.2) ==\n";
    TestDiver(counter, *diver);
    std::cout << "\n== Gegner: Felskrabbler (9.3) ==\n";
    TestCrawler(counter, *crawler);
    TestCrawlerVeins(counter, *crawler);
    std::cout << "\n== Gegner: Seilnager (9.4) ==\n";
    TestGnawer(counter, *gnawer);
    std::cout << "\n== Gegner: Nest (9.5) ==\n";
    TestNest(counter);
    int badNests = 0;
    const std::vector<NestRow> nests = test::LoadNests(dir, badNests);
    test::Check(counter, !nests.empty() && badNests == 0, "DT_Nester.csv gelesen",
                std::to_string(nests.size()) + " Nester, " + std::to_string(badNests) + " fehlerhaft");
    const EnemyRow* nestEnemy = test::FindByName(enemies, "Nest");
    if (nestEnemy)
    {
        TestNestTable(counter, nests, enemies, *nestEnemy);
    }
    std::cout << "\n== Gegner: Beute ==\n";
    TestLoot(counter, enemies);
    return test::Finish(counter, "EnemyLogic");
}
