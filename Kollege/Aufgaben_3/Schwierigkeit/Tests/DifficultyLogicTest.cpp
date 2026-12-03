// DifficultyLogicTest.cpp
// Tests für DifficultyLogic (Übergabe 3, Abschnitt 3, mit den Korrekturen aus Übergabe 4, A1, A2, A8).
// Die Faktoren kommen aus DT_Schwierigkeit.csv und DT_Spielerzahl.csv, Tee aus DT_Ausdauer.csv.
// Aufruf: difficulty_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../DifficultyLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/ValueTables.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    // Werte aus dem Prompt bzw. Vorbereitung/Werte/README.md, die in der CSV stehen müssen
    constexpr float kPromptBeginnerCost = 0.75f;
    constexpr float kPromptExpeditionCost = 1.3f;
    constexpr float kPromptExpeditionRecovery = 0.8f;

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    struct Tables
    {
        std::vector<DifficultyRow> difficulties;
        std::vector<PlayerCountRow> players;
        std::vector<StaminaRow> stamina;
        const DifficultyRow* beginner = nullptr;
        const DifficultyRow* normal = nullptr;
        const DifficultyRow* expedition = nullptr;
    };

    void TestCsv(test::Counter& c, const Tables& t)
    {
        const DifficultyRow* b = t.beginner;
        const DifficultyRow* n = t.normal;
        const DifficultyRow* e = t.expedition;

        test::Check(c, b && b->staminaCost == kPromptBeginnerCost,
                    "CSV: Einsteiger Verbrauch 0.75 (Prompt)", b ? ToString(b->staminaCost) : "Zeile fehlt");
        test::Check(c, e && e->staminaCost == kPromptExpeditionCost && e->staminaRecovery == kPromptExpeditionRecovery,
                    "CSV: Expedition Verbrauch 1.3 und Erholung 0.8 (Prompt)");
        test::Check(c, e && e->cratePitons < 1.0f && e->crateSupplies < 1.0f,
                    "CSV: Expedition hat weniger Haken und Vorräte in der Kiste (Prompt)");
        test::Check(c, e && e->coldRate > 1.0f && e->stormFrequency > 1.0f && e->stormDuration > 1.0f,
                    "CSV: Expedition hat härteres Wetter (schneller auskühlen, Stürme öfter und länger)");
        test::Check(c, e && e->brittleRock > 1.0f && e->radioRange < 1.0f && e->noiseHammerVoice,
                    "CSV: Expedition hat brüchigeren Fels, kürzeren Funk, Hammer und Stimme locken Gegner");
        test::Check(c, b && n && e && b->noiseDrillPitonShots && n->noiseDrillPitonShots && e->noiseDrillPitonShots &&
                           !b->noiseHammerVoice && !n->noiseHammerVoice,
                    "CSV: Bohrhaken und Schüsse locken auf allen Stufen, Hammer und Stimme nur auf Expedition (Prompt)");
        test::Check(c, e && e->enemyHealth > 1.0f && e->enemyDamage > 1.0f, "CSV: Expedition hat stärkere Monster");
        test::Check(c, n && n->staminaCost == 1.0f && n->staminaRecovery == 1.0f && n->enemyHealth == 1.0f &&
                           n->enemyDamage == 1.0f && n->cratePitons == 1.0f && n->crateSupplies == 1.0f &&
                           n->coldRate == 1.0f && n->stormFrequency == 1.0f && n->stormDuration == 1.0f &&
                           n->brittleRock == 1.0f && n->radioRange == 1.0f,
                    "CSV: Normal hat überall 1.0");

        const PlayerCountRow& one = RowForPlayers(t.players, 1);
        const PlayerCountRow& two = RowForPlayers(t.players, 2);
        const PlayerCountRow& four = RowForPlayers(t.players, 4);
        test::Check(c, one.players == 1 && two.players == 2 && one.enemyHealth == two.enemyHealth &&
                           one.enemyDamage == two.enemyDamage && one.enemyCount == two.enemyCount,
                    "CSV: 1 Spieler zählt wie 2 (Prompt)");
        bool growing = true;
        for (int players = kMinPlayers + 1; players <= kMaxPlayers; ++players)
        {
            const PlayerCountRow& less = RowForPlayers(t.players, players - 1);
            const PlayerCountRow& more = RowForPlayers(t.players, players);
            growing = growing && more.enemyHealth >= less.enemyHealth && more.enemyDamage >= less.enemyDamage &&
                      more.enemyCount >= less.enemyCount;
        }
        test::Check(c, growing && four.enemyHealth > two.enemyHealth,
                    "CSV: mehr Spieler, nie schwächere Gegner; bei 4 spürbar zäher als bei 2 (Prompt 9.1)");
    }

    void TestStamina(test::Counter& c, const Tables& t)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(ScaledStaminaCost(1.2f, *t.expedition), 1.56f), "Klettern 1.2/s auf Expedition: 1.56/s",
                    ToString(ScaledStaminaCost(1.2f, *t.expedition)));
        test::Check(c, test::Near(ScaledStaminaCost(1.2f, *t.beginner), 0.9f), "Klettern 1.2/s auf Einsteiger: 0.9/s",
                    ToString(ScaledStaminaCost(1.2f, *t.beginner)));
        test::Check(c, test::Near(ScaledStaminaRecovery(10.0f, *t.expedition), 8.0f), "Erholung 10/s auf Expedition: 8/s",
                    ToString(ScaledStaminaRecovery(10.0f, *t.expedition)));

        // Zusätzlich
        test::Check(c, ScaledStaminaCost(1.2f, *t.normal) == 1.2f, "Klettern 1.2/s auf Normal: unverändert");
        test::Check(c, test::Near(ScaledStaminaRecovery(-10.0f, *t.expedition), -8.0f),
                    "Erholung als negativer Wert (wie in DT_Ausdauer.csv): -10 wird -8");

        // Übergabe 4, A8: Tee aus DT_Ausdauer.csv
        const StaminaRow* tea = test::FindByName(t.stamina, "Tee");
        test::Check(c, tea && tea->costOneTime == -15.0f && ScaledStaminaRecovery(tea->costOneTime, *t.normal) == -15.0f,
                    "Tee: Zeile in DT_Ausdauer.csv, ergibt -15 (15 Ausdauer zurück) auf Normal",
                    tea ? ToString(tea->costOneTime) : "Zeile fehlt");
        test::Check(c, tea && test::Near(ScaledStaminaRecovery(tea->costOneTime, *t.expedition), -12.0f),
                    "Tee als Erholung gerechnet: auf Expedition -12 (siehe Rückmeldung, offene Frage)");
    }

    void TestStorm(test::Counter& c, const Tables& t)
    {
        // Übergabe 4, A2 (Grunddauer 60 s als Testwert)
        test::Check(c, ScaledStormDuration(60.0f, *t.normal) == 60.0f, "Sturm 60 s auf Normal: 60 s");
        test::Check(c, test::Near(ScaledStormDuration(60.0f, *t.expedition), 90.0f), "Sturm 60 s auf Expedition: 90 s",
                    ToString(ScaledStormDuration(60.0f, *t.expedition)));
        test::Check(c, test::Near(ScaledStormDuration(60.0f, *t.beginner), 48.0f), "Sturm 60 s auf Einsteiger: 48 s",
                    ToString(ScaledStormDuration(60.0f, *t.beginner)));
    }

    void TestEnemies(test::Counter& c, const Tables& t)
    {
        const PlayerCountRow& two = RowForPlayers(t.players, 2);
        const PlayerCountRow& three = RowForPlayers(t.players, 3);
        const PlayerCountRow& four = RowForPlayers(t.players, 4);

        // Aus der Übergabe-Tabelle
        test::Check(c, test::Near(ScaledEnemyHealth(60.0f, *t.normal, two), 60.0f),
                    "Gegner 60 Leben, Normal, 2 Spieler: 60", ToString(ScaledEnemyHealth(60.0f, *t.normal, two)));
        test::Check(c, test::Near(ScaledEnemyHealth(60.0f, *t.expedition, four), 97.5f),
                    "Gegner 60 Leben, Expedition, 4 Spieler: 97.5 (60 × 1.25 × 1.3)",
                    ToString(ScaledEnemyHealth(60.0f, *t.expedition, four)));
        test::Check(c, ScaledEnemyCount(4, three) == 5, "4 Gegner, 3 Spieler: 5 (4.6 gerundet)",
                    std::to_string(ScaledEnemyCount(4, three)));
        test::Check(c, ScaledEnemyCount(1, four) == 1, "1 Gegner, 4 Spieler: 1 (1.3 gerundet)",
                    std::to_string(ScaledEnemyCount(1, four)));

        // Zusätzlich
        test::Check(c, test::Near(ScaledEnemyDamage(20.0f, *t.expedition, four), 27.5f),
                    "Schaden 20, Expedition, 4 Spieler: 27.5 (20 × 1.25 × 1.1)",
                    ToString(ScaledEnemyDamage(20.0f, *t.expedition, four)));
        test::Check(c, ScaledEnemyCount(2, three) == 2 && ScaledEnemyCount(2, four) == 3,
                    "2 Gegner: bei 3 Spielern 2 (2.3), bei 4 Spielern 3 (2.6)");
        test::Check(c, ScaledEnemyCount(10, three) == 12,
                    "10 Gegner, 3 Spieler: 12 (11.5 wird aufgerundet, trotz Rechenungenauigkeit)",
                    std::to_string(ScaledEnemyCount(10, three)));
        test::Check(c, ScaledEnemyCount(0, four) == 0 && ScaledEnemyCount(-3, four) == 0,
                    "0 oder negative Gegner: 0");
        PlayerCountRow zero = four;
        zero.enemyCount = 0.0f;
        test::Check(c, ScaledEnemyCount(3, zero) == 1, "Faktor 0, aber mindestens 1 Gegner, wenn vorher mindestens 1");
    }

    void TestCrate(test::Counter& c, const Tables& t)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, ScaledCratePitons(8, *t.expedition) == 6, "8 Haken, Expedition: 6",
                    std::to_string(ScaledCratePitons(8, *t.expedition)));
        test::Check(c, ScaledCratePitons(1, *t.expedition) == 1, "1 Haken, Expedition: 1 (nie 0)",
                    std::to_string(ScaledCratePitons(1, *t.expedition)));

        // Zusätzlich
        test::Check(c, ScaledCratePitons(8, *t.beginner) == 10, "8 Haken, Einsteiger: 10",
                    std::to_string(ScaledCratePitons(8, *t.beginner)));
        test::Check(c, ScaledCratePitons(7, *t.expedition) == 5, "7 Haken, Expedition: 5 (5.25 abgerundet)",
                    std::to_string(ScaledCratePitons(7, *t.expedition)));
        test::Check(c, ScaledCrateSupplies(6, *t.expedition) == 4 && ScaledCrateSupplies(6, *t.normal) == 6,
                    "6 Vorräte: Expedition 4 (4.5 abgerundet), Normal 6");
        DifficultyRow seventy = *t.normal;
        seventy.crateSupplies = 0.7f;
        test::Check(c, ScaledCrateSupplies(10, seventy) == 7,
                    "10 Vorräte mal 0.7: 7 (nicht 6 wegen Rechenungenauigkeit)",
                    std::to_string(ScaledCrateSupplies(10, seventy)));
        test::Check(c, ScaledCratePitons(0, *t.expedition) == 0, "0 Haken bleiben 0");
    }

    void TestNoise(test::Counter& c, const Tables& t)
    {
        using NS = NoiseSource;

        // Aus Übergabe 4, A1
        test::Check(c, NoiseAttractsEnemy(1.0f, 30.0f, NS::DrillPiton, *t.normal), "Bohrhaken 1.0 in 30 m, Normal: true");
        test::Check(c, !NoiseAttractsEnemy(1.0f, 10.0f, NS::Hammer, *t.normal), "Hammer 1.0 in 10 m, Normal: false");
        test::Check(c, NoiseAttractsEnemy(1.0f, 10.0f, NS::Voice, *t.expedition), "Stimme 1.0 in 10 m, Expedition: true");

        // Aus Übergabe 3, mit Quelle (vorher ohne Quelle)
        test::Check(c, NoiseAttractsEnemy(1.0f, 30.0f, NS::Hammer, *t.expedition), "Hammer 1.0 in 30 m, Expedition: true");
        test::Check(c, !NoiseAttractsEnemy(0.5f, 30.0f, NS::Shot, *t.expedition),
                    "Schuss 0.5 in 30 m, Expedition: false (Hörweite 20 m)");

        // Alle Quellen auf allen Stufen, nah und laut
        struct Case
        {
            const DifficultyRow* level;
            NS source;
            bool expected;
            const char* name;
        };
        const std::vector<Case> cases{
            {t.beginner, NS::DrillPiton, true, "Einsteiger Bohrhaken"}, {t.beginner, NS::Shot, true, "Einsteiger Schuss"},
            {t.beginner, NS::Hammer, false, "Einsteiger Hammer"},       {t.beginner, NS::Voice, false, "Einsteiger Stimme"},
            {t.normal, NS::DrillPiton, true, "Normal Bohrhaken"},       {t.normal, NS::Shot, true, "Normal Schuss"},
            {t.normal, NS::Hammer, false, "Normal Hammer"},             {t.normal, NS::Voice, false, "Normal Stimme"},
            {t.expedition, NS::DrillPiton, true, "Expedition Bohrhaken"}, {t.expedition, NS::Shot, true, "Expedition Schuss"},
            {t.expedition, NS::Hammer, true, "Expedition Hammer"},     {t.expedition, NS::Voice, true, "Expedition Stimme"},
        };
        std::string wrong;
        for (const Case& k : cases)
        {
            if (NoiseAttractsEnemy(1.0f, 1.0f, k.source, *k.level) != k.expected)
            {
                wrong += std::string(k.name) + "; ";
            }
        }
        test::Check(c, wrong.empty(), "Bohrhaken und Schuss locken überall, Hammer und Stimme nur auf Expedition", wrong);

        // Zusätzlich
        test::Check(c, NoiseAttractsEnemy(0.5f, 19.9f, NS::Shot, *t.normal) && !NoiseAttractsEnemy(0.5f, 20.0f, NS::Shot, *t.normal),
                    "Grenze: 19.9 m gehört, genau 20 m nicht");
        test::Check(c, !NoiseAttractsEnemy(0.0f, 0.0f, NS::Shot, *t.expedition), "Lautstärke 0: nie gehört");
        test::Check(c, !NoiseAttractsEnemy(5.0f, 45.0f, NS::Shot, *t.expedition) &&
                           NoiseAttractsEnemy(5.0f, 39.0f, NS::Shot, *t.expedition),
                    "Lautstärke über 1 wird auf 1 begrenzt (höchstens 40 m)");
        test::Check(c, !NoiseAttractsEnemy(1.0f, std::numeric_limits<float>::quiet_NaN(), NS::Shot, *t.expedition),
                    "Abstand NaN: nicht gehört");
        test::Check(c, !NoiseAttractsEnemy(1.0f, 1.0f, static_cast<NS>(99), *t.expedition), "Unbekannte Quelle: false");
    }

    void TestRowForPlayers(test::Counter& c, const Tables& t)
    {
        // Aus der Übergabe-Tabelle
        test::Check(c, RowForPlayers(t.players, 7).players == 4, "RowForPlayers(rows, 7): Zeile für 4 Spieler");
        test::Check(c, RowForPlayers(t.players, 0).players == 1, "RowForPlayers(rows, 0): Zeile für 1 Spieler");

        // Zusätzlich
        test::Check(c, RowForPlayers(t.players, 3).players == 3, "RowForPlayers(rows, 3): Zeile für 3 Spieler");
        test::Check(c, &RowForPlayers(t.players, 4) == &RowForPlayers(t.players, 99),
                    "Liefert eine Referenz auf die Zeile in der Liste");
        std::vector<PlayerCountRow> reversed(t.players.rbegin(), t.players.rend());
        test::Check(c, RowForPlayers(reversed, 2).players == 2, "Andere Reihenfolge in der CSV: sucht über die Spalte Spieler");
        const std::vector<PlayerCountRow> empty;
        const PlayerCountRow& fallback = RowForPlayers(empty, 2);
        test::Check(c, fallback.enemyHealth == kNeutralFactor && fallback.enemyDamage == kNeutralFactor &&
                           fallback.enemyCount == kNeutralFactor,
                    "Leere Liste: neutrale Zeile mit 1.0, kein Absturz");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    Tables t;
    int badDifficulty = 0;
    int badPlayers = 0;
    t.difficulties = test::LoadDifficulties(dir, badDifficulty);
    t.players = test::LoadPlayerCounts(dir, badPlayers);
    int badStamina = 0;
    t.stamina = test::LoadStamina(dir, badStamina);
    t.beginner = test::FindDifficulty(t.difficulties, "Einsteiger");
    t.normal = test::FindDifficulty(t.difficulties, "Normal");
    t.expedition = test::FindDifficulty(t.difficulties, "Expedition");

    std::cout << "== Schwierigkeit: CSV-Dateien ==\n";
    test::Check(counter, t.difficulties.size() == 3 && badDifficulty == 0,
                "DT_Schwierigkeit.csv gelesen (3 Stufen)",
                dir + ": " + std::to_string(t.difficulties.size()) + " Zeilen, " + std::to_string(badDifficulty) +
                    " fehlerhaft");
    test::Check(counter, t.players.size() == 4 && badPlayers == 0, "DT_Spielerzahl.csv gelesen (1 bis 4 Spieler)",
                std::to_string(t.players.size()) + " Zeilen, " + std::to_string(badPlayers) + " fehlerhaft");
    test::Check(counter, !t.stamina.empty() && badStamina == 0, "DT_Ausdauer.csv gelesen",
                std::to_string(t.stamina.size()) + " Zeilen, " + std::to_string(badStamina) + " fehlerhaft");
    const bool complete = t.beginner && t.normal && t.expedition && t.players.size() == 4;
    test::Check(counter, complete, "Einsteiger, Normal und Expedition gefunden");
    if (!complete)
    {
        return test::Finish(counter, "DifficultyLogic");
    }

    TestCsv(counter, t);
    std::cout << "\n== Schwierigkeit: Ausdauer ==\n";
    TestStamina(counter, t);
    std::cout << "\n== Schwierigkeit: Sturm ==\n";
    TestStorm(counter, t);
    std::cout << "\n== Schwierigkeit: Gegner ==\n";
    TestEnemies(counter, t);
    std::cout << "\n== Schwierigkeit: Lager-Kiste ==\n";
    TestCrate(counter, t);
    std::cout << "\n== Schwierigkeit: Lärm ==\n";
    TestNoise(counter, t);
    std::cout << "\n== Spielerzahl ==\n";
    TestRowForPlayers(counter, t);
    return test::Finish(counter, "DifficultyLogic");
}
