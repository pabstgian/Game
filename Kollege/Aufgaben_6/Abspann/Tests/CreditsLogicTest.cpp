// CreditsLogicTest.cpp
// Tests für CreditsLogic (Übergabe 6, Teil G, plus Randfälle).
// Die Text-Keys ABSPANN_01 und ABSPANN_TITEL werden in Strings_DE.csv gesucht. Fehlt die Datei, schlägt ein Check
// fehl. ABSPANN_TITEL darf noch fehlen (legt Gian später an), dann gibt es nur einen Hinweis.
// Aufruf: credits_test [Ordner Texte]
//         (Standard: ../../Vorbereitung/Texte, relativ zu Kollege/Aufgaben_6)
#include "../CreditsLogic.h"
#include "../../../Seil_Haken/Tests/TestUtil.h"
#include "../../Tests/Tables.h"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* kDefaultTextsDir = "../../Vorbereitung/Texte";
    constexpr int kAutoPhotosPerClimb = 24;   // kMaxAutoPhotos aus Aufgaben_5/Fotos/PhotoLogic.h (nicht eingebunden)
    constexpr float kTickS = 0.5f;            // Schritt beim Abspielen im Test
    const float kNaN = std::numeric_limits<float>::quiet_NaN();
    const float kInf = std::numeric_limits<float>::infinity();

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    // count Fotos mit Zeit startS, startS + stepS, ..., id = prefix + Nummer
    std::vector<CreditsPhoto> MakePhotos(int count, float startS, float stepS, const std::string& prefix, bool own)
    {
        std::vector<CreditsPhoto> photos;
        for (int i = 0; i < count; ++i)
        {
            photos.push_back(CreditsPhoto{startS + stepS * static_cast<float>(i), own, prefix + std::to_string(i)});
        }
        return photos;
    }

    std::vector<std::string> PhotoKeys(const std::vector<CreditsStep>& steps)
    {
        std::vector<std::string> keys;
        for (const CreditsStep& step : steps)
        {
            if (step.type == kCreditsStepPhoto)
            {
                keys.push_back(step.key);
            }
        }
        return keys;
    }

    std::size_t PhotoCount(const std::vector<CreditsStep>& steps)
    {
        return PhotoKeys(steps).size();
    }

    std::string Describe(const std::vector<std::string>& keys)
    {
        std::string out;
        for (const std::string& key : keys)
        {
            out += key + " ";
        }
        return out;
    }

    std::string DescribeTypes(const std::vector<CreditsStep>& steps)
    {
        std::string out;
        for (const CreditsStep& step : steps)
        {
            out += step.type + " ";
        }
        return out;
    }

    // Zoom, Title, nur Fotos, Radio
    bool OrderOk(const std::vector<CreditsStep>& steps)
    {
        if (steps.size() < 3 || steps.front().type != kCreditsStepZoom || steps[1].type != kCreditsStepTitle ||
            steps.back().type != kCreditsStepRadio)
        {
            return false;
        }
        return std::all_of(steps.begin() + 2, steps.end() - 1,
                           [](const CreditsStep& step) { return step.type == kCreditsStepPhoto; });
    }

    // Zeiten der Foto-Schritte über die id (ids müssen in beiden Listen eindeutig sein)
    std::vector<float> PhotoTimes(const std::vector<CreditsStep>& steps, const std::vector<CreditsPhoto>& autoPhotos,
                                  const std::vector<CreditsPhoto>& ownPhotos)
    {
        std::map<std::string, float> timeById;
        for (const CreditsPhoto& p : autoPhotos)
        {
            timeById[p.id] = p.time;
        }
        for (const CreditsPhoto& p : ownPhotos)
        {
            timeById[p.id] = p.time;
        }
        std::vector<float> times;
        for (const std::string& key : PhotoKeys(steps))
        {
            times.push_back(timeById[key]);
        }
        return times;
    }

    bool PhotosSortedByTime(const std::vector<CreditsStep>& steps, const std::vector<CreditsPhoto>& autoPhotos,
                            const std::vector<CreditsPhoto>& ownPhotos)
    {
        const std::vector<float> times = PhotoTimes(steps, autoPhotos, ownPhotos);
        return std::is_sorted(times.begin(), times.end());
    }

    float ExpectedDuration(std::size_t photos)
    {
        return kCreditsZoomDurationS + kCreditsTitleDurationS + kCreditsPhotoDurationS * static_cast<float>(photos) +
               kCreditsRadioDurationS;
    }

    // ---- Text-Keys ---------------------------------------------------------

    void TestKeys(test::Counter& c, const std::string& textsDir)
    {
        std::vector<std::string> errors;
        const std::vector<std::string> keys = test::LoadStringKeys(textsDir, errors);
        test::Check(c, !keys.empty() && errors.empty(), "Strings_DE.csv gelesen, keine Fehler",
                    textsDir + ": " + std::to_string(keys.size()) + " Keys, " + std::to_string(errors.size()) +
                        " Fehler" + (errors.empty() ? std::string() : " (" + errors.front() + ")"));
        test::Check(c, test::Contains(keys, kCreditsRadioKey), "ABSPANN_01 steht in Strings_DE.csv (Übergabe)");
        test::Check(c, std::string(kCreditsRadioKey) == "ABSPANN_01" && std::string(kCreditsTitleKey) == "ABSPANN_TITEL",
                    "Text-Keys: Titel ABSPANN_TITEL, Funk ABSPANN_01 (Übergabe)");
        if (test::Contains(keys, kCreditsTitleKey))
        {
            std::cout << "         Hinweis: ABSPANN_TITEL steht schon in Strings_DE.csv.\n";
        }
        else
        {
            std::cout << "         Hinweis: ABSPANN_TITEL fehlt noch in Strings_DE.csv (legt Gian später an, kein "
                         "Fehler).\n";
        }
    }

    // ---- Testfälle aus der Übergabe ----------------------------------------

    void TestHandover(test::Counter& c)
    {
        {
            const std::vector<CreditsPhoto> autos = MakePhotos(kAutoPhotosPerClimb, 0.0f, 60.0f, "A", false);
            const std::vector<CreditsPhoto> owns = MakePhotos(10, 30.0f, 100.0f, "E", true);
            const std::vector<CreditsStep> steps = BuildCredits(autos, owns);
            test::Check(c, PhotoCount(steps) == 34 && steps.size() == 37,
                        "24 automatische und 10 eigene Fotos: 34 Foto-Schritte (Übergabe)",
                        std::to_string(PhotoCount(steps)) + " Fotos, " + std::to_string(steps.size()) + " Schritte");
            test::Check(c, test::Near(TotalDuration(steps), 137.0f),
                        "24 + 10 Fotos: Gesamtdauer 20 + 5 + 34 × 3 + 10 = 137 s (Übergabe)",
                        ToString(TotalDuration(steps)));
            test::Check(c, PhotosSortedByTime(steps, autos, owns), "24 + 10 Fotos: nach Zeit sortiert (Übergabe)");
        }
        {
            const std::vector<CreditsPhoto> owns = MakePhotos(40, 0.0f, 10.0f, "E", true);
            const std::vector<std::string> keys = PhotoKeys(BuildCredits({}, owns));
            bool latest = keys.size() == 30;
            for (std::size_t i = 0; latest && i < keys.size(); ++i)
            {
                latest = keys[i] == "E" + std::to_string(i + 10);
            }
            test::Check(c, latest, "40 eigene Fotos: nur die letzten 30 (E10 bis E39) (Übergabe)", Describe(keys));
        }
        {
            // Eingabe nicht nach Zeit sortiert: Foto i hat die Zeit 10 s × ((7 × i) mod 40), id = E + Zeit-Nummer
            std::vector<CreditsPhoto> owns;
            constexpr int kOwnCount = 40;
            constexpr int kShuffleFactor = 7;   // teilerfremd zu 40: jede Zeit kommt genau einmal vor
            for (int i = 0; i < kOwnCount; ++i)
            {
                const int slot = (kShuffleFactor * i) % kOwnCount;
                owns.push_back(CreditsPhoto{10.0f * static_cast<float>(slot), true, "E" + std::to_string(slot)});
            }
            const std::vector<std::string> keys = PhotoKeys(BuildCredits({}, owns));
            bool latest = keys.size() == 30;
            for (std::size_t i = 0; latest && i < keys.size(); ++i)
            {
                latest = keys[i] == "E" + std::to_string(i + 10);
            }
            test::Check(c, latest,
                        "40 eigene Fotos, Eingabe nicht nach Zeit sortiert: die 30 spätesten, nach Zeit (Übergabe)",
                        Describe(keys));
        }
        {
            const std::vector<CreditsPhoto> autos = {{10.0f, false, "A1"}, {20.0f, false, "A2"}, {40.0f, false, "A3"}};
            const std::vector<CreditsPhoto> owns = {{30.0f, true, "E2"}, {5.0f, true, "E0"}, {15.0f, true, "E1"}};
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            const std::vector<std::string> expected = {"E0", "A1", "E1", "A2", "E2", "A3"};
            test::Check(c, keys == expected, "Fotos nach Zeit sortiert, eigene und automatische gemischt (Übergabe)",
                        Describe(keys));
        }
        {
            const std::vector<CreditsStep> steps = BuildCredits({}, {});
            test::Check(c, steps.size() == 3 && steps[0].type == kCreditsStepZoom && steps[1].type == kCreditsStepTitle &&
                               steps[2].type == kCreditsStepRadio,
                        "Ohne Fotos: Zoom, Titel, Funk (Übergabe)", DescribeTypes(steps));
            test::Check(c, test::Near(TotalDuration(steps), 35.0f), "Ohne Fotos: 35 s (Übergabe)",
                        ToString(TotalDuration(steps)));
        }
        {
            const bool always = OrderOk(BuildCredits({}, {})) &&
                                OrderOk(BuildCredits(MakePhotos(24, 0.0f, 1.0f, "A", false), {})) &&
                                OrderOk(BuildCredits({}, MakePhotos(40, 0.0f, 1.0f, "E", true))) &&
                                OrderOk(BuildCredits(MakePhotos(3, -5.0f, 1.0f, "A", false),
                                                     MakePhotos(3, -1e6f, 1e6f, "E", true)));
            test::Check(c, always,
                        "Reihenfolge immer Zoom, Titel, Fotos, Funk (ohne, nur automatische, nur eigene, gemischt) "
                        "(Übergabe)");
        }
    }

    // ---- Die Schritte im Einzelnen -----------------------------------------

    void TestSteps(test::Counter& c)
    {
        const std::vector<CreditsStep> steps =
            BuildCredits({{1.0f, false, "auto.png"}}, {{2.0f, true, "eigen.png"}});
        if (steps.size() != 5)
        {
            test::Check(c, false, "Ein automatisches und ein eigenes Foto: 5 Schritte", DescribeTypes(steps));
            return;
        }
        test::Check(c, steps[0].type == "Zoom" && steps[0].duration == 20.0f && steps[0].key.empty() && !steps[0].own,
                    "Zoom: 20 s, key leer");
        test::Check(c, steps[1].type == "Title" && steps[1].duration == 5.0f && steps[1].key == "ABSPANN_TITEL" &&
                           !steps[1].own,
                    "Titel: 5 s, key ABSPANN_TITEL");
        test::Check(c, steps[2].type == "Photo" && steps[2].duration == 3.0f && steps[2].key == "auto.png" &&
                           !steps[2].own,
                    "Automatisches Foto: Photo, 3 s, key = id, own = false");
        test::Check(c, steps[3].type == "Photo" && steps[3].duration == 3.0f && steps[3].key == "eigen.png" &&
                           steps[3].own,
                    "Eigenes Foto: Photo, 3 s, key = id, own = true");
        test::Check(c, steps[4].type == "Radio" && steps[4].duration == 10.0f && steps[4].key == "ABSPANN_01" &&
                           !steps[4].own,
                    "Funk: 10 s, key ABSPANN_01");

        // Das Feld own der Eingabe zählt nicht, nur die Liste
        {
            const std::vector<CreditsStep> swapped =
                BuildCredits({{1.0f, true, "falsch_eigen"}}, {{2.0f, false, "falsch_auto"}});
            test::Check(c, swapped.size() == 5 && !swapped[2].own && swapped[3].own,
                        "own der Eingabe falsch: massgeblich ist die Liste (aus autoPhotos own = false, aus ownPhotos "
                        "own = true)");
        }
        {
            const std::vector<CreditsPhoto> autosFlaggedOwn = MakePhotos(35, 0.0f, 1.0f, "A", true);
            const std::vector<CreditsPhoto> ownsFlaggedAuto = MakePhotos(35, 0.0f, 1.0f, "E", false);
            test::Check(c, PhotoCount(BuildCredits(autosFlaggedOwn, {})) == 35 &&
                               PhotoCount(BuildCredits({}, ownsFlaggedAuto)) == 30,
                        "Begrenzung auf 30 nach Liste: 35 in autoPhotos (own = true) bleiben, 35 in ownPhotos "
                        "(own = false) werden 30");
        }
    }

    // ---- Gleichstand und Grenzen -------------------------------------------

    void TestTiesAndLimits(test::Counter& c)
    {
        {
            const std::vector<CreditsPhoto> autos = {{10.0f, false, "A1"}, {10.0f, false, "A2"}};
            const std::vector<CreditsPhoto> owns = {{10.0f, true, "E1"}, {10.0f, true, "E2"}};
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            const std::vector<std::string> expected = {"A1", "A2", "E1", "E2"};
            test::Check(c, keys == expected, "Gleiche Zeit: zuerst automatische, dann eigene, je in Eingabereihenfolge",
                        Describe(keys));
        }
        {
            // Gleichstand mit vielen Fotos: std::sort sortiert kurze Listen oft per Insertion-Sort und ist dann
            // zufällig stabil. Erst bei vielen Fotos fällt auf, wenn die Reihenfolge bei gleicher Zeit nicht hält.
            // 40 automatische und 30 eigene (alle bleiben), Foto i hat die Zeit 100 s × (i mod 3), Eingabe also nicht
            // nach Zeit sortiert. Erwartet je Zeit: alle automatischen, dann alle eigenen, je in Eingabereihenfolge.
            constexpr int kTieAutos = 40;
            constexpr int kTieOwns = 30;
            constexpr int kTieTimes = 3;
            std::vector<CreditsPhoto> autos;
            for (int i = 0; i < kTieAutos; ++i)
            {
                const float timeS = 100.0f * static_cast<float>(i % kTieTimes);
                autos.push_back(CreditsPhoto{timeS, false, "A" + std::to_string(i)});
            }
            std::vector<CreditsPhoto> owns;
            for (int i = 0; i < kTieOwns; ++i)
            {
                const float timeS = 100.0f * static_cast<float>(i % kTieTimes);
                owns.push_back(CreditsPhoto{timeS, true, "E" + std::to_string(i)});
            }
            std::vector<std::string> expected;
            for (int t = 0; t < kTieTimes; ++t)
            {
                for (int i = t; i < kTieAutos; i += kTieTimes)
                {
                    expected.push_back("A" + std::to_string(i));
                }
                for (int i = t; i < kTieOwns; i += kTieTimes)
                {
                    expected.push_back("E" + std::to_string(i));
                }
            }
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            test::Check(c, keys == expected,
                        "Gleiche Zeit bei vielen Fotos (40 automatische, 30 eigene auf 3 Zeiten): je Zeit erst alle "
                        "automatischen, dann alle eigenen, je in Eingabereihenfolge",
                        Describe(keys));
        }
        {
            const std::vector<CreditsPhoto> autos = {{5.0f, false, "B"}, {5.0f, false, "A"}, {1.0f, false, "C"}};
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, {}));
            const std::vector<std::string> expected = {"C", "B", "A"};
            test::Check(c, keys == expected, "Gleiche Zeit in einer Liste: Eingabereihenfolge bleibt (nicht nach id)",
                        Describe(keys));
        }
        {
            const std::vector<CreditsPhoto> autos = {{-0.0f, false, "A_minus0"}, {0.0f, false, "A_plus0"}};
            const std::vector<CreditsPhoto> owns = {{0.0f, true, "E_plus0"}, {-0.0f, true, "E_minus0"}};
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            const std::vector<std::string> expected = {"A_minus0", "A_plus0", "E_plus0", "E_minus0"};
            test::Check(c, keys == expected, "0.0 und -0.0 sind gleich: Gleichstand-Regel gilt", Describe(keys));
        }
        {
            const std::vector<CreditsPhoto> owns = MakePhotos(30, 0.0f, 1.0f, "E", true);
            const std::vector<std::string> keys = PhotoKeys(BuildCredits({}, owns));
            test::Check(c, keys.size() == 30 && keys.front() == "E0" && keys.back() == "E29",
                        "Genau 30 eigene Fotos: alle bleiben", Describe(keys));
        }
        {
            const std::vector<CreditsPhoto> owns = MakePhotos(31, 0.0f, 1.0f, "E", true);
            const std::vector<std::string> keys = PhotoKeys(BuildCredits({}, owns));
            test::Check(c, keys.size() == 30 && keys.front() == "E1" && keys.back() == "E30",
                        "31 eigene Fotos: das früheste (E0) fällt weg", Describe(keys));
        }
        {
            // Zwei Fotos zur gleichen frühesten Zeit, eines muss weg: das weiter hinten in der Liste gilt als später
            std::vector<CreditsPhoto> owns = {{0.0f, true, "zuerst"}, {0.0f, true, "danach"}};
            const std::vector<CreditsPhoto> rest = MakePhotos(29, 1.0f, 1.0f, "E", true);
            owns.insert(owns.end(), rest.begin(), rest.end());
            const std::vector<std::string> keys = PhotoKeys(BuildCredits({}, owns));
            test::Check(c, keys.size() == 30 && keys.front() == "danach" && !test::Contains(keys, "zuerst"),
                        "31 eigene, zwei zur frühesten Zeit: das weiter vorne in der Liste fällt weg", Describe(keys));
        }
        {
            const std::vector<CreditsStep> steps = BuildCredits(MakePhotos(40, 0.0f, 1.0f, "A", false), {});
            test::Check(c, PhotoCount(steps) == 40 && test::Near(TotalDuration(steps), 155.0f),
                        "40 automatische Fotos: alle bleiben (keine Begrenzung hier), 155 s",
                        std::to_string(PhotoCount(steps)) + " Fotos, " + ToString(TotalDuration(steps)) + " s");
        }
        {
            const std::vector<CreditsPhoto> autos = MakePhotos(kAutoPhotosPerClimb, 0.0f, 60.0f, "A", false);
            const std::vector<CreditsPhoto> owns = MakePhotos(30, 15.0f, 45.0f, "E", true);
            const std::vector<CreditsStep> steps = BuildCredits(autos, owns);
            test::Check(c, PhotoCount(steps) == 54 && test::Near(TotalDuration(steps), 197.0f),
                        "24 automatische und 30 eigene Fotos (das Maximum): 54 Fotos, 197 s (gut 3 Minuten)",
                        std::to_string(PhotoCount(steps)) + " Fotos, " + ToString(TotalDuration(steps)) + " s");
        }
        {
            const std::vector<CreditsPhoto> autos = MakePhotos(kAutoPhotosPerClimb, 0.0f, 60.0f, "A", false);
            const std::vector<CreditsPhoto> owns = MakePhotos(40, 0.0f, 30.0f, "E", true);
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            bool allAutos = true;
            for (const CreditsPhoto& p : autos)
            {
                allAutos = allAutos && test::Contains(keys, p.id);
            }
            test::Check(c, keys.size() == 54 && allAutos && !test::Contains(keys, "E9") && test::Contains(keys, "E10"),
                        "24 automatische und 40 eigene: alle 24 automatischen bleiben, von den eigenen die letzten 30",
                        Describe(keys));
        }
    }

    // ---- NaN und unendliche Zeiten -----------------------------------------

    void TestBrokenTimes(test::Counter& c)
    {
        {
            const std::vector<CreditsPhoto> autos = {{kNaN, false, "A_nan"}, {5.0f, false, "A5"}, {kInf, false, "A_inf"}};
            const std::vector<CreditsPhoto> owns = {{-kInf, true, "E_minf"}, {3.0f, true, "E3"}, {kNaN, true, "E_nan"}};
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            const std::vector<std::string> expected = {"E3", "A5"};
            test::Check(c, keys == expected, "NaN- und unendliche Zeiten fallen weg (beide Listen)", Describe(keys));
        }
        {
            std::vector<CreditsPhoto> owns = MakePhotos(30, 0.0f, 1.0f, "E", true);
            for (int i = 0; i < 5; ++i)
            {
                owns.insert(owns.begin(), CreditsPhoto{i % 2 == 0 ? kNaN : kInf, true, "kaputt" + std::to_string(i)});
            }
            const std::vector<std::string> keys = PhotoKeys(BuildCredits({}, owns));
            test::Check(c, keys.size() == 30 && keys.front() == "E0" && keys.back() == "E29",
                        "30 eigene plus 5 mit NaN/unendlich: die kaputten zählen nicht zu den 30, alle 30 guten bleiben",
                        Describe(keys));
        }
        {
            const std::vector<CreditsStep> steps =
                BuildCredits({{kNaN, false, "A"}}, {{kInf, true, "E1"}, {-kInf, true, "E2"}});
            test::Check(c, steps.size() == 3 && OrderOk(steps) && test::Near(TotalDuration(steps), 35.0f),
                        "Nur kaputte Zeiten: wie ohne Fotos (Zoom, Titel, Funk, 35 s)", DescribeTypes(steps));
        }
        {
            const std::vector<CreditsPhoto> autos = {{0.0f, false, "A0"}};
            const std::vector<CreditsPhoto> owns = {{-10.0f, true, "E_neg"}, {1e9f, true, "E_gross"}};
            const std::vector<std::string> keys = PhotoKeys(BuildCredits(autos, owns));
            const std::vector<std::string> expected = {"E_neg", "A0", "E_gross"};
            test::Check(c, keys == expected, "Negative und sehr grosse Zeiten sind normale Zeiten", Describe(keys));
        }
    }

    // ---- ids ---------------------------------------------------------------

    void TestIds(test::Counter& c)
    {
        const std::vector<CreditsStep> steps =
            BuildCredits({{7.0f, false, "Foto_3"}}, {{7.0f, true, "Foto_3"}, {8.0f, true, ""}});
        test::Check(c, steps.size() == 6 && steps[2].key == "Foto_3" && !steps[2].own && steps[3].key == "Foto_3" &&
                           steps[3].own,
                    "Gleiche id in beiden Listen: beide bleiben, own unterscheidet sie", DescribeTypes(steps));
        test::Check(c, steps.size() == 6 && steps[4].type == kCreditsStepPhoto && steps[4].key.empty() && steps[4].own,
                    "Leere id: Foto-Schritt bleibt, key leer");
    }

    // ---- TotalDuration -----------------------------------------------------

    void TestTotalDuration(test::Counter& c)
    {
        test::Check(c, TotalDuration({}) == 0.0f, "TotalDuration: leere Liste 0 s");
        const std::vector<CreditsStep> broken = {{"Zoom", kNaN, ""},   {"Title", -5.0f, ""}, {"Photo", 10.0f, "a"},
                                                 {"Photo", kInf, "b"}, {"Photo", -kInf, "c"}, {"Radio", 3.0f, ""}};
        test::Check(c, test::Near(TotalDuration(broken), 13.0f),
                    "TotalDuration mit kaputten Dauern (NaN, -5, +unendlich, -unendlich zählen 0): 10 + 3 = 13 s",
                    ToString(TotalDuration(broken)));
        test::Check(c, TotalDuration({{"Photo", -0.0f, ""}, {"Photo", 0.0f, ""}}) == 0.0f,
                    "TotalDuration: Dauern 0 und -0: 0 s");
        bool formula = true;
        std::string detail;
        for (int own = 0; own <= 45 && formula; ++own)
        {
            const std::vector<CreditsStep> steps =
                BuildCredits(MakePhotos(kAutoPhotosPerClimb, 0.0f, 60.0f, "A", false),
                             MakePhotos(own, 1.0f, 50.0f, "E", true));
            const std::size_t photos =
                static_cast<std::size_t>(kAutoPhotosPerClimb + std::min(own, kMaxOwnCreditsPhotos));
            formula = PhotoCount(steps) == photos && test::Near(TotalDuration(steps), ExpectedDuration(photos));
            detail = std::to_string(own) + " eigene: " + ToString(TotalDuration(steps)) + " s";
        }
        test::Check(c, formula, "24 automatische und 0 bis 45 eigene: immer 20 + 5 + Fotos × 3 + 10 s", detail);
    }

    // ---- CreditsStepAt -----------------------------------------------------

    void TestStepAt(test::Counter& c)
    {
        const std::vector<CreditsStep> none = BuildCredits({}, {});
        test::Check(c, CreditsStepAt(none, 0.0f) == 0 && CreditsStepAt(none, 19.99f) == 0,
                    "Ohne Fotos: 0 bis unter 20 s Zoom");
        test::Check(c, CreditsStepAt(none, 20.0f) == 1 && CreditsStepAt(none, 24.99f) == 1,
                    "Ohne Fotos: genau 20 s Titel (Start inklusiv), 24.99 s noch Titel");
        test::Check(c, CreditsStepAt(none, 25.0f) == 2 && CreditsStepAt(none, 34.99f) == 2,
                    "Ohne Fotos: 25 bis unter 35 s Funk");
        test::Check(c, CreditsStepAt(none, 35.0f) == kNoCreditsStep && CreditsStepAt(none, 1000.0f) == kNoCreditsStep,
                    "Ohne Fotos: ab genau 35 s vorbei (-1)");
        test::Check(c, CreditsStepAt(none, -3.0f) == 0 && CreditsStepAt(none, -kInf) == 0,
                    "Negative Zeit und -unendlich zählen als 0: Zoom");
        test::Check(c, CreditsStepAt(none, kNaN) == kNoCreditsStep && CreditsStepAt(none, kInf) == kNoCreditsStep &&
                           CreditsStepAt({}, 0.0f) == kNoCreditsStep,
                    "NaN, +unendlich und leere Liste: -1");
        // Dauern 20, 0, NaN, +unendlich, -unendlich, -5, 5: alle dazwischen zählen 0, Schritt 6 läuft von 20 bis 25 s
        const std::vector<CreditsStep> gaps = {{"Zoom", 20.0f, ""}, {"X", 0.0f, ""},   {"Y", kNaN, ""}, {"W", kInf, ""},
                                               {"V", -kInf, ""},    {"U", -5.0f, ""}, {"Z", 5.0f, ""}};
        test::Check(c, CreditsStepAt(gaps, 0.0f) == 0 && CreditsStepAt(gaps, 19.99f) == 0 &&
                           CreditsStepAt(gaps, 20.0f) == 6 && CreditsStepAt(gaps, 24.99f) == 6,
                    "Schritte mit Dauer 0, NaN, +unendlich, -unendlich oder negativ werden übersprungen");
        test::Check(c, CreditsStepAt(gaps, 25.0f) == kNoCreditsStep && test::Near(TotalDuration(gaps), 25.0f),
                    "Schritt mit Dauer +unendlich hält den Abspann nicht an: ab 25 s vorbei (-1), TotalDuration 25 s",
                    "TotalDuration " + ToString(TotalDuration(gaps)) + " s, bei 25 s Schritt " +
                        std::to_string(CreditsStepAt(gaps, 25.0f)));

        const std::vector<CreditsStep> steps = BuildCredits(MakePhotos(kAutoPhotosPerClimb, 0.0f, 60.0f, "A", false),
                                                            MakePhotos(10, 30.0f, 100.0f, "E", true));
        test::Check(c, CreditsStepAt(steps, 25.0f) == 2 && CreditsStepAt(steps, 126.99f) == 35 &&
                           CreditsStepAt(steps, 127.0f) == 36 && CreditsStepAt(steps, 136.99f) == 36 &&
                           CreditsStepAt(steps, 137.0f) == kNoCreditsStep,
                    "24 + 10 Fotos: erstes Foto ab 25 s, letztes bis unter 127 s, Funk bis unter 137 s, dann -1");
    }

    // ---- Ganze Abläufe -----------------------------------------------------

    void TestWholeRun(test::Counter& c)
    {
        // Ein ganzer Aufstieg: 24 automatische Fotos, 45 eigene in wilder Reihenfolge, 3 davon kaputt (NaN)
        const std::vector<CreditsPhoto> autos = MakePhotos(kAutoPhotosPerClimb, 120.0f, 300.0f, "Auto_", false);
        std::vector<CreditsPhoto> owns;
        constexpr int kOwnTaken = 45;
        constexpr int kShuffleFactor = 17;   // teilerfremd zu 45
        for (int i = 0; i < kOwnTaken; ++i)
        {
            const int slot = (kShuffleFactor * i) % kOwnTaken;
            owns.push_back(CreditsPhoto{150.0f * static_cast<float>(slot) + 7.0f, true, "Eigen_" + std::to_string(slot)});
        }
        owns.push_back(CreditsPhoto{kNaN, true, "Eigen_kaputt1"});
        owns.insert(owns.begin(), CreditsPhoto{kNaN, true, "Eigen_kaputt2"});
        owns.insert(owns.begin() + 20, CreditsPhoto{kNaN, true, "Eigen_kaputt3"});

        const std::vector<CreditsStep> steps = BuildCredits(autos, owns);
        const std::vector<std::string> keys = PhotoKeys(steps);
        bool ownOk = true;
        for (int slot = 0; slot < kOwnTaken; ++slot)
        {
            const bool expected = slot >= kOwnTaken - kMaxOwnCreditsPhotos;
            ownOk = ownOk && test::Contains(keys, "Eigen_" + std::to_string(slot)) == expected;
        }
        test::Check(c, OrderOk(steps) && keys.size() == 54 && ownOk && !test::Contains(keys, "Eigen_kaputt1") &&
                           PhotosSortedByTime(steps, autos, owns),
                    "Ganzer Aufstieg: 24 automatische + die spätesten 30 von 45 eigenen, ohne kaputte, nach Zeit",
                    Describe(keys));

        // Abspielen in Schritten von 0.5 s: jeder Schritt kommt genau einmal, der Reihe nach, so lange wie seine Dauer
        const float total = TotalDuration(steps);
        std::vector<int> shown;
        std::vector<int> ticks(steps.size(), 0);
        const int tickCount = static_cast<int>(total / kTickS) + 2;
        for (int tick = 0; tick < tickCount; ++tick)
        {
            const int index = CreditsStepAt(steps, kTickS * static_cast<float>(tick));
            if (index == kNoCreditsStep)
            {
                continue;
            }
            if (shown.empty() || shown.back() != index)
            {
                shown.push_back(index);
            }
            ++ticks[static_cast<std::size_t>(index)];
        }
        bool inOrder = shown.size() == steps.size();
        for (std::size_t i = 0; inOrder && i < shown.size(); ++i)
        {
            inOrder = shown[i] == static_cast<int>(i) &&
                      test::Near(kTickS * static_cast<float>(ticks[i]), steps[i].duration);
        }
        test::Check(c, inOrder && test::Near(total, 197.0f),
                    "Ganzer Abspann abgespielt (alle 0.5 s): jeder Schritt einmal, der Reihe nach, mit seiner Dauer, "
                    "197 s",
                    std::to_string(shown.size()) + " von " + std::to_string(steps.size()) + " Schritten, " +
                        ToString(total) + " s");
    }
}

int main(int argc, char** argv)
{
    const std::string textsDir = argc > 1 ? argv[1] : kDefaultTextsDir;
    test::Counter counter;

    std::cout << "== Abspann: Text-Keys (Strings_DE.csv) ==\n";
    TestKeys(counter, textsDir);
    std::cout << "\n== Abspann: Testfälle aus der Übergabe ==\n";
    TestHandover(counter);
    std::cout << "\n== Abspann: Schritte im Einzelnen ==\n";
    TestSteps(counter);
    std::cout << "\n== Abspann: Gleichstand und Grenzen ==\n";
    TestTiesAndLimits(counter);
    std::cout << "\n== Abspann: NaN und unendliche Zeiten ==\n";
    TestBrokenTimes(counter);
    std::cout << "\n== Abspann: ids ==\n";
    TestIds(counter);
    std::cout << "\n== Abspann: TotalDuration ==\n";
    TestTotalDuration(counter);
    std::cout << "\n== Abspann: CreditsStepAt ==\n";
    TestStepAt(counter);
    std::cout << "\n== Abspann: Ganze Abläufe ==\n";
    TestWholeRun(counter);
    return test::Finish(counter, "CreditsLogic");
}
