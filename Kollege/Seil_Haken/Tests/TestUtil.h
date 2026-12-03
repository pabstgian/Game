// TestUtil.h
// Sehr kleine Test-Hilfe ohne fremde Bibliothek. Jeder Test zählt in einen
// eigenen Zähler (keine globalen Variablen).
#pragma once

#include <cmath>
#include <iostream>
#include <string>

namespace test
{
    // Toleranz für Vergleiche von Kommazahlen
    constexpr float kFloatTolerance = 1e-4f;

    struct Counter
    {
        int passed = 0;
        int failed = 0;
    };

    inline bool Near(float a, float b, float tolerance = kFloatTolerance)
    {
        return std::fabs(a - b) <= tolerance;
    }

    inline void Check(Counter& counter, bool ok, const std::string& name,
                      const std::string& detail = "")
    {
        if (ok)
        {
            ++counter.passed;
            std::cout << "[OK]     " << name << "\n";
        }
        else
        {
            ++counter.failed;
            std::cout << "[FEHLER] " << name;
            if (!detail.empty())
            {
                std::cout << "  (" << detail << ")";
            }
            std::cout << "\n";
        }
    }

    // Gibt die Zusammenfassung aus und liefert den Exit-Code (0 = alles bestanden).
    inline int Finish(const Counter& counter, const std::string& suite)
    {
        std::cout << "\n" << suite << ": " << counter.passed << " bestanden, "
                  << counter.failed << " fehlgeschlagen\n\n";
        return counter.failed == 0 ? 0 : 1;
    }
}
