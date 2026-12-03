// PhotoLogicTest.cpp
// Tests für PhotoLogic (Übergabe 5, Teil H, plus Randfälle).
// Aufruf: photo_test   (braucht keine CSV-Dateien)
#include "../PhotoLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"

#include <algorithm>
#include <limits>
#include <map>
#include <string>
#include <vector>

namespace
{
    const float kNaN = std::numeric_limits<float>::quiet_NaN();

    bool SortedByTime(const std::vector<PhotoEvent>& photos)
    {
        return std::is_sorted(photos.begin(), photos.end(),
                              [](const PhotoEvent& a, const PhotoEvent& b) { return a.time < b.time; });
    }

    std::string Describe(const std::vector<PhotoEvent>& photos)
    {
        std::string out;
        for (const PhotoEvent& p : photos)
        {
            out += p.type + "@" + std::to_string(static_cast<int>(p.time)) + "(" + std::to_string(p.score) + ") ";
        }
        return out;
    }

    int MaxPerType(const std::vector<PhotoEvent>& photos)
    {
        std::map<std::string, int> count;
        int most = 0;
        for (const PhotoEvent& p : photos)
        {
            most = std::max(most, ++count[p.type]);
        }
        return most;
    }

    // Alle 9 Typen der Reihe nach, 60 s Abstand: kein Foto ist zu nah am anderen
    std::vector<PhotoEvent> ThirtyEvents()
    {
        std::vector<PhotoEvent> events;
        constexpr int kEvents = 30;
        constexpr int kTypes = static_cast<int>(sizeof(kPhotoScores) / sizeof(kPhotoScores[0]));
        for (int i = 0; i < kEvents; ++i)
        {
            events.push_back(MakePhotoEvent(kPhotoScores[i % kTypes].type, 60.0f * static_cast<float>(i)));
        }
        return events;
    }

    void TestScores(test::Counter& c)
    {
        test::Check(c, PhotoScore(kPhotoRopeCut) == 100 && PhotoScore(kPhotoSummit) == 100, "Seil gekappt, Gipfel: 100");
        test::Check(c, PhotoScore(kPhotoLastSecondRescue) == 95 && PhotoScore(kPhotoCloudBreak) == 85 &&
                           PhotoScore(kPhotoDiverGrab) == 80,
                    "Rettung 95, Wolkendurchbruch 85, Sturzflieger packt 80");
        test::Check(c, PhotoScore(kPhotoSunrise) == 70 && PhotoScore(kPhotoItemLost) == 60 &&
                           PhotoScore(kPhotoCrawlerPush) == 50 && PhotoScore(kPhotoCampReached) == 40,
                    "Sonnenaufgang 70, Item fällt 60, Felskrabbler 50, Lager 40");
        test::Check(c, PhotoScore("Unbekannt") == 0, "Unbekannter Typ: 0");
        const PhotoEvent e = MakePhotoEvent(kPhotoSunrise, 12.0f);
        test::Check(c, e.type == kPhotoSunrise && e.time == 12.0f && e.score == 70, "MakePhotoEvent setzt die Punkte");
        test::Check(c, IsLastSecondRescue(9.9f) && !IsLastSecondRescue(10.0f) && !IsLastSecondRescue(kNaN),
                    "Rettung in letzter Sekunde: unter 10 Ausdauer");
    }

    void TestSelection(test::Counter& c)
    {
        // Aus der Übergabe
        {
            const std::vector<PhotoEvent> events = ThirtyEvents();
            const std::vector<PhotoEvent> photos = SelectPhotos(events);
            test::Check(c, photos.size() == 24, "30 Ereignisse: höchstens 24", std::to_string(photos.size()));
            int lowestKept = 1000;
            for (const PhotoEvent& p : photos)
            {
                lowestKept = std::min(lowestKept, p.score);
            }
            // 9 Typen × 3 = 27 möglich, die 3 schlechtesten (Lager, 40) fallen weg
            test::Check(c, lowestKept >= 50 && MaxPerType(photos) <= 4, "Die mit den meisten Punkten bleiben (Lager fällt weg)",
                        Describe(photos));
        }
        {
            std::vector<PhotoEvent> events;
            for (int i = 0; i < 5; ++i)
            {
                events.push_back(MakePhotoEvent(kPhotoCampReached, 1000.0f * static_cast<float>(i)));
            }
            const std::vector<PhotoEvent> photos = SelectPhotos(events);
            test::Check(c, photos.size() == 4, "5 Lager-Fotos: höchstens 4 (jedes Lager einmal)", Describe(photos));
            test::Check(c, photos.size() == 4 && photos[0].time == 0.0f && photos[3].time == 3000.0f,
                        "Gleiche Punkte: die früheren bleiben");
        }
        {
            const std::vector<PhotoEvent> photos =
                SelectPhotos({MakePhotoEvent(kPhotoSunrise, 100.0f), MakePhotoEvent(kPhotoDiverGrab, 110.0f)});
            test::Check(c, photos.size() == 1 && photos[0].type == kPhotoDiverGrab,
                        "Zwei Fotos im Abstand von 10 s (70 und 80): nur das bessere", Describe(photos));
        }
        {
            const std::vector<PhotoEvent> photos =
                SelectPhotos({MakePhotoEvent(kPhotoRopeCut, 100.0f), MakePhotoEvent(kPhotoLastSecondRescue, 110.0f)});
            test::Check(c, photos.size() == 2, "Zwei Fotos im Abstand von 10 s (100 und 95): beide, weil 90 oder mehr",
                        Describe(photos));
        }
        {
            const std::vector<PhotoEvent> photos =
                SelectPhotos({MakePhotoEvent(kPhotoSummit, 500.0f), MakePhotoEvent(kPhotoSunrise, 50.0f),
                              MakePhotoEvent(kPhotoCampReached, 300.0f), MakePhotoEvent(kPhotoDiverGrab, 10.0f)});
            test::Check(c, photos.size() == 4 && SortedByTime(photos), "Das Ergebnis ist nach Zeit sortiert", Describe(photos));
        }

        // Zusätzlich
        {
            const std::vector<PhotoEvent> photos =
                SelectPhotos({MakePhotoEvent(kPhotoSummit, 100.0f), MakePhotoEvent(kPhotoCloudBreak, 120.0f)});
            test::Check(c, photos.size() == 1 && photos[0].type == kPhotoSummit,
                        "85 Punkte 20 s nach einem 100er: fällt weg (Abstand gilt zu allen gewählten)", Describe(photos));
        }
        {
            const std::vector<PhotoEvent> photos =
                SelectPhotos({MakePhotoEvent(kPhotoSunrise, 100.0f), MakePhotoEvent(kPhotoCampReached, 130.0f)});
            test::Check(c, photos.size() == 2, "Genau 30 s Abstand: beide", Describe(photos));
        }
        {
            // B fällt wegen A weg, C ist 25 s nach B, aber 45 s nach A: C bleibt
            const std::vector<PhotoEvent> photos =
                SelectPhotos({MakePhotoEvent(kPhotoDiverGrab, 0.0f), MakePhotoEvent(kPhotoSunrise, 20.0f),
                              MakePhotoEvent(kPhotoItemLost, 45.0f)});
            test::Check(c, photos.size() == 2 && photos[1].type == kPhotoItemLost,
                        "Ein weggefallenes Foto blockiert keine anderen", Describe(photos));
        }
        {
            std::vector<PhotoEvent> rescues;
            for (int i = 0; i < 5; ++i)
            {
                rescues.push_back(MakePhotoEvent(kPhotoLastSecondRescue, static_cast<float>(i)));
            }
            test::Check(c, SelectPhotos(rescues).size() == 3, "Auch 90er: höchstens 3 vom gleichen Typ");
        }
        test::Check(c, SelectPhotos(ThirtyEvents(), 5).size() == 5, "maxCount 5: 5 Fotos");
        test::Check(c, SelectPhotos(ThirtyEvents(), 0).empty() && SelectPhotos(ThirtyEvents(), -3).empty(), "maxCount 0 oder negativ: leer");
        test::Check(c, SelectPhotos({}).empty(), "Keine Ereignisse: leer");
        {
            const std::vector<PhotoEvent> photos = SelectPhotos(
                {MakePhotoEvent(kPhotoSummit, kNaN), MakePhotoEvent(kPhotoSunrise, std::numeric_limits<float>::infinity()),
                 MakePhotoEvent(kPhotoCampReached, 5.0f)});
            test::Check(c, photos.size() == 1 && photos[0].type == kPhotoCampReached, "NaN und unendliche Zeit fallen weg",
                        Describe(photos));
        }
        {
            PhotoEvent custom{"Eigenes", 10.0f, 99};
            const std::vector<PhotoEvent> photos = SelectPhotos({custom, MakePhotoEvent(kPhotoSunrise, 15.0f)});
            test::Check(c, photos.size() == 1 && photos[0].type == "Eigenes", "Punkte aus dem Ereignis zählen, nicht aus der Tabelle");
        }
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Fotos: Punkte (8.10) ==\n";
    TestScores(counter);
    std::cout << "\n== Fotos: Auswahl für den Abspann (8.10) ==\n";
    TestSelection(counter);
    return test::Finish(counter, "PhotoLogic");
}
