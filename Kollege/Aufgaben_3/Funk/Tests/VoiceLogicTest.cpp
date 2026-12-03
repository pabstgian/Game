// VoiceLogicTest.cpp
// Tests für VoiceLogic (Übergabe 3, Abschnitt 4, plus einige Randfälle).
// Der Reichweiten-Faktor für Expedition kommt aus DT_Schwierigkeit.csv.
// Aufruf: voice_test [Ordner mit den CSV-Dateien]   (Standard: ../../Vorbereitung/Werte)
#include "../VoiceLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/ValueTables.h"

#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultValuesDir = "../../Vorbereitung/Werte";

    // Testwerte: Reichweiten-Faktor auf Normal
    constexpr float kNormalRange = 1.0f;

    std::string ToString(const VoiceResult& r)
    {
        std::ostringstream out;
        out << "direct " << r.directVolume << ", radio " << r.radioVolume << ", noise " << r.radioNoise;
        return out.str();
    }

    // Beide haben Funk, Taste gehalten, kein Sturm
    VoiceResult Radio(float distance, float rangeMultiplier = kNormalRange, bool storm = false)
    {
        return EvaluateVoice(distance, true, true, true, storm, rangeMultiplier);
    }

    // Niemand hat Funk
    VoiceResult NoRadio(float distance)
    {
        return EvaluateVoice(distance, false, false, false, false, kNormalRange);
    }

    void TestDirect(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        {
            const VoiceResult r = NoRadio(3.0f);
            test::Check(c, r.directVolume == 1.0f && r.radioVolume == 0.0f, "3 m, kein Funk: direct 1.0, radio 0",
                        ToString(r));
        }
        {
            const VoiceResult r = NoRadio(17.5f);
            test::Check(c, test::Near(r.directVolume, 0.5f), "17.5 m, kein Funk: direct 0.5", ToString(r));
        }
        {
            const VoiceResult r = NoRadio(30.0f);
            test::Check(c, r.directVolume == 0.0f, "30 m: direct 0", ToString(r));
        }

        // Zusätzlich
        test::Check(c, NoRadio(5.0f).directVolume == 1.0f, "5 m: noch volle Lautstärke");
        test::Check(c, NoRadio(0.0f).directVolume == 1.0f && NoRadio(-2.0f).directVolume == 1.0f,
                    "0 m und negative Entfernung: volle Lautstärke");
        test::Check(c, NoRadio(500.0f).directVolume == 0.0f, "500 m: direkt nichts");
        const VoiceResult nanResult = NoRadio(std::numeric_limits<float>::quiet_NaN());
        test::Check(c, nanResult.directVolume == 0.0f && nanResult.radioVolume == 0.0f, "NaN als Entfernung: Stille");
    }

    void TestRadio(test::Counter& c, float expeditionRange)
    {
        // Aus der Übergabe-Tabelle
        {
            const VoiceResult r = Radio(100.0f);
            test::Check(c, r.directVolume == 0.0f && r.radioVolume == 1.0f && r.radioNoise == 0.0f,
                        "100 m, beide Funk, Taste gehalten: direct 0, radio 1.0, noise 0", ToString(r));
        }
        {
            const VoiceResult a = EvaluateVoice(100.0f, true, false, true, false, kNormalRange);
            const VoiceResult b = EvaluateVoice(100.0f, false, true, true, false, kNormalRange);
            test::Check(c, a.radioVolume == 0.0f && b.radioVolume == 0.0f, "100 m, nur einer hat Funk: radio 0",
                        ToString(a) + " / " + ToString(b));
        }
        {
            const VoiceResult r = EvaluateVoice(100.0f, true, true, false, false, kNormalRange);
            test::Check(c, r.radioVolume == 0.0f, "100 m, beide Funk, Taste nicht gehalten: radio 0", ToString(r));
        }
        {
            const VoiceResult r = Radio(640.0f);
            test::Check(c, test::Near(r.radioNoise, 0.5f), "640 m (80 % von 800), beide Funk, Taste: noise 0.5",
                        ToString(r));
        }
        {
            const VoiceResult r = Radio(640.0f, kNormalRange, true);
            test::Check(c, test::Near(r.radioNoise, 0.8f), "640 m mit Sturm: noise 0.8", ToString(r));
        }
        {
            const VoiceResult r = Radio(800.0f);
            test::Check(c, r.radioVolume == 0.0f, "800 m: radio 0 (Ende der Reichweite)", ToString(r));
        }
        {
            const VoiceResult r = Radio(600.0f, expeditionRange);
            test::Check(c, r.radioVolume == 0.0f, "600 m, Expedition (Reichweite 560 m): radio 0",
                        ToString(r) + ", Faktor aus CSV " + std::to_string(expeditionRange));
        }
        {
            const VoiceResult r = Radio(10.0f);
            test::Check(c, r.directVolume > 0.0f && r.radioVolume > 0.0f, "10 m, beide Funk, Taste: direct > 0 und radio > 0",
                        ToString(r));
        }

        // Zusätzlich
        {
            const VoiceResult r = Radio(480.0f);
            test::Check(c, r.radioNoise == 0.0f, "480 m (genau 60 %): noch kein Rauschen", ToString(r));
        }
        {
            const VoiceResult r = Radio(799.0f, kNormalRange, true);
            test::Check(c, r.radioVolume == 1.0f && r.radioNoise == 1.0f, "799 m mit Sturm: Rauschen höchstens 1.0",
                        ToString(r));
        }
        {
            const VoiceResult r = Radio(100.0f, kNormalRange, true);
            test::Check(c, test::Near(r.radioNoise, kStormNoiseBonus), "100 m mit Sturm: Rauschen 0.3", ToString(r));
        }
        {
            const VoiceResult r = Radio(550.0f, expeditionRange);
            test::Check(c, r.radioVolume == 1.0f && r.radioNoise > 0.9f,
                        "550 m, Expedition: noch Funk, aber fast nur Rauschen", ToString(r));
        }
        {
            const VoiceResult r = EvaluateVoice(900.0f, true, true, false, true, kNormalRange);
            test::Check(c, r.radioNoise == 0.0f, "Ohne Funk ist auch das Rauschen 0, selbst im Sturm", ToString(r));
        }
        test::Check(c, Radio(10.0f, -1.0f).radioVolume == 0.0f, "Negativer Reichweiten-Faktor: kein Funk");
    }
}

int main(int argc, char** argv)
{
    const std::string dir = argc > 1 ? argv[1] : kDefaultValuesDir;
    test::Counter counter;

    int bad = 0;
    const std::vector<DifficultyRow> difficulties = test::LoadDifficulties(dir, bad);
    const DifficultyRow* expedition = test::FindDifficulty(difficulties, "Expedition");
    std::cout << "== Funk: DT_Schwierigkeit.csv ==\n";
    test::Check(counter, expedition != nullptr && bad == 0, "Expedition in DT_Schwierigkeit.csv gefunden", dir);
    if (!expedition)
    {
        return test::Finish(counter, "VoiceLogic");
    }

    std::cout << "\n== Funk: direkt ==\n";
    TestDirect(counter);
    std::cout << "\n== Funk: Walkie-Talkie ==\n";
    TestRadio(counter, expedition->radioRange);
    return test::Finish(counter, "VoiceLogic");
}
