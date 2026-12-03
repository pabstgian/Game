// RopeLogicTest.cpp
// Tests für RopeLogic (Übergabe, Abschnitt 4, plus einige Randfälle).
#include "../RopeLogic.h"
#include "TestUtil.h"

#include <cmath>
#include <sstream>
#include <string>

namespace
{
    // Testwerte (keine Spielwerte)
    constexpr float kFrameTime60Fps = 1.0f / 60.0f;
    constexpr float kCentimetersPerMeter = 100.0f;
    constexpr float kExpeditionCostFactor = 1.3f; // README: Expedition = Verbrauch mal 1.3

    float Distance(Vec3 a, Vec3 b)
    {
        const float dx = b.x - a.x;
        const float dy = b.y - a.y;
        const float dz = b.z - a.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    Vec3 Add(Vec3 a, Vec3 b) { return Vec3{a.x + b.x, a.y + b.y, a.z + b.z}; }

    float Dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

    Vec3 Sub(Vec3 a, Vec3 b) { return Vec3{a.x - b.x, a.y - b.y, a.z - b.z}; }

    bool IsZero(Vec3 v)
    {
        return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
    }

    bool IsFinite(Vec3 v)
    {
        return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
    }

    std::string ToString(Vec3 v)
    {
        std::ostringstream out;
        out << "(" << v.x << ", " << v.y << ", " << v.z << ")";
        return out.str();
    }

    std::string ToString(float f)
    {
        std::ostringstream out;
        out << f;
        return out.str();
    }

    // Ausdauer über eine Zeitspanne in festen Schritten abbauen
    float ClingFor(float stamina, float seconds, float step)
    {
        const int steps = static_cast<int>(std::lround(seconds / step));
        for (int i = 0; i < steps; ++i)
        {
            stamina = StaminaAfterCling(stamina, step);
        }
        return stamina;
    }

    void TestRopeCorrection(test::Counter& c)
    {
        const Vec3 a{0.0f, 0.0f, 0.0f};

        // Aus der Übergabe-Tabelle
        {
            const Vec3 corr = ComputeRopeCorrection(a, Vec3{9.0f, 0.0f, 0.0f});
            test::Check(c, IsZero(corr), "A und B 9 m auseinander: Korrektur = (0,0,0)", ToString(corr));
        }
        {
            const Vec3 corr = ComputeRopeCorrection(a, Vec3{0.0f, 0.0f, 10.0f});
            test::Check(c, IsZero(corr), "A und B 10 m auseinander: Korrektur = (0,0,0)", ToString(corr));
        }
        {
            // 12 m schräg im Raum: (4, 8, 8) hat die Länge 12
            const Vec3 b{4.0f, 8.0f, 8.0f};
            const Vec3 corr = ComputeRopeCorrection(a, b, kMaxRopeLength, 1.0f);
            const float after = Distance(a, Add(b, corr));
            test::Check(c, test::Near(after, 10.0f),
                        "A und B 12 m auseinander, stiffness 1.0: danach genau 10 m",
                        "Abstand danach " + ToString(after));
        }
        {
            const Vec3 posA{1.0f, 2.0f, 3.0f};
            const Vec3 b{1.0f, 2.0f, 15.0f}; // 12 m senkrecht über/unter A
            const Vec3 corr = ComputeRopeCorrection(posA, b, kMaxRopeLength, 0.5f);
            const float after = Distance(posA, Add(b, corr));
            const bool between = after > 10.0f && after < 12.0f;
            const bool towardsA = Dot(corr, Sub(posA, b)) > 0.0f;
            test::Check(c, between && towardsA,
                        "A und B 12 m auseinander, stiffness 0.5: zwischen 10 und 12 m, zeigt zu A",
                        "Abstand danach " + ToString(after) + ", Korrektur " + ToString(corr));
            test::Check(c, test::Near(after, 11.0f),
                        "stiffness 0.5 korrigiert genau die Hälfte (12 m -> 11 m)",
                        "Abstand danach " + ToString(after));
        }
        {
            const Vec3 corr = ComputeRopeCorrection(a, a);
            test::Check(c, IsZero(corr) && IsFinite(corr),
                        "Gleiche Position: Korrektur = (0,0,0), keine Division durch 0", ToString(corr));
        }

        // Zusätzliche Randfälle
        {
            const Vec3 corr = ComputeRopeCorrection(a, a, 0.0f, 1.0f);
            test::Check(c, IsZero(corr) && IsFinite(corr),
                        "Gleiche Position mit maxLength 0: kein NaN", ToString(corr));
        }
        {
            const Vec3 corr = ComputeRopeCorrection(a, Vec3{12.0f, 0.0f, 0.0f}, kMaxRopeLength, 0.0f);
            test::Check(c, IsZero(corr), "stiffness 0: keine Korrektur", ToString(corr));
        }
        {
            const Vec3 b{12.0f, 0.0f, 0.0f};
            const Vec3 corr = ComputeRopeCorrection(a, b, kMaxRopeLength, 5.0f);
            const float after = Distance(a, Add(b, corr));
            test::Check(c, test::Near(after, 10.0f),
                        "stiffness über 1 wird begrenzt: kein Überschiessen unter 10 m",
                        "Abstand danach " + ToString(after));
        }
        {
            const Vec3 b{0.0f, 12.0f, 0.0f};
            const Vec3 corr = ComputeRopeCorrection(a, b, kMaxRopeLength, -1.0f);
            test::Check(c, IsZero(corr), "negative stiffness zählt als 0", ToString(corr));
        }
        {
            // Unreal-Einheiten: Zentimeter, maxLength = 1000 cm
            const Vec3 b{0.0f, 0.0f, 12.0f * kCentimetersPerMeter};
            const float maxCm = kMaxRopeLength * kCentimetersPerMeter;
            const Vec3 corr = ComputeRopeCorrection(a, b, maxCm, 1.0f);
            const float after = Distance(a, Add(b, corr));
            test::Check(c, test::Near(after, maxCm, 0.01f),
                        "Zentimeter (Unreal): 1200 cm -> 1000 cm mit maxLength 1000",
                        "Abstand danach " + ToString(after));
        }
        {
            // A und B vertauscht: Korrektur hat die gleiche Länge, zeigt zur anderen Seite
            const Vec3 p{3.0f, -4.0f, 12.0f};
            const Vec3 q{-3.0f, 4.0f, 0.0f};
            const Vec3 forB = ComputeRopeCorrection(p, q, kMaxRopeLength, 1.0f);
            const Vec3 forA = ComputeRopeCorrection(q, p, kMaxRopeLength, 1.0f);
            const Vec3 sum = Add(forA, forB);
            test::Check(c, test::Near(sum.x, 0.0f) && test::Near(sum.y, 0.0f) && test::Near(sum.z, 0.0f),
                        "Vertauscht: Korrektur für A ist das Gegenteil der Korrektur für B",
                        ToString(forA) + " / " + ToString(forB));
        }
    }

    void TestCling(test::Counter& c)
    {
        // Aus der Übergabe-Tabelle
        {
            const float s = StaminaAfterCling(100.0f, 1.0f);
            test::Check(c, test::Near(s, 83.3f), "Festkrallen, Start 100, dt = 1.0: 83.3", ToString(s));
        }
        {
            const float oneStep = StaminaAfterCling(100.0f, 6.0f);
            const float perFrame = ClingFor(100.0f, 6.0f, kFrameTime60Fps);
            test::Check(c, test::Near(oneStep, 0.0f) && test::Near(perFrame, 0.0f),
                        "Festkrallen, Start 100, 6 Sekunden: ca. 0",
                        "in einem Schritt " + ToString(oneStep) + ", mit 60 FPS " + ToString(perFrame));
        }
        {
            const float s = StaminaAfterCling(5.0f, 1.0f);
            test::Check(c, s == 0.0f, "Festkrallen, Start 5, dt = 1.0: 0 (nie negativ)", ToString(s));
        }
        test::Check(c, !CanKeepClinging(0.0f), "CanKeepClinging(0.0) = false");

        // Zusätzlich: es sind wirklich etwa 6 Sekunden, nicht deutlich weniger
        {
            const float s = ClingFor(100.0f, 5.9f, kFrameTime60Fps);
            test::Check(c, s > 0.0f && CanKeepClinging(s),
                        "Nach 5.9 s Festkrallen ist noch Ausdauer übrig", ToString(s));
        }
        {
            const float s = StaminaAfterCling(50.0f, -1.0f);
            test::Check(c, s == 50.0f, "Negatives dt ändert nichts", ToString(s));
        }
        {
            const float s = StaminaAfterCling(50.0f, 1.0f, -10.0f);
            test::Check(c, s == 50.0f, "Negative Kosten erhöhen die Ausdauer nicht", ToString(s));
        }
        {
            // Eigene Kosten, z.B. Schwierigkeit Expedition (Verbrauch mal 1.3)
            const float cost = kClingCostPerSec * kExpeditionCostFactor;
            const float s = StaminaAfterCling(100.0f, 1.0f, cost);
            test::Check(c, test::Near(s, 100.0f - cost), "Eigene Kosten pro Sekunde werden verwendet", ToString(s));
        }
        test::Check(c, CanKeepClinging(0.1f), "CanKeepClinging(0.1) = true");
        test::Check(c, !CanKeepClinging(-1.0f), "CanKeepClinging(-1.0) = false");
    }
}

int main()
{
    test::Counter counter;
    std::cout << "== Seil: Abstandsregel (3.2) ==\n";
    TestRopeCorrection(counter);
    std::cout << "\n== Seil: Festkrallen (3.3) ==\n";
    TestCling(counter);
    return test::Finish(counter, "RopeLogic");
}
