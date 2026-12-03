# Rückmeldung an Gian: Seil (Phase 3) und Haken (Phase 4)

## 1. Dateien und Branch

**Branch:** `claude/hopeful-clarke-pvqbc2`, abgezweigt von `ccr-6b5cba73-4t0icb` (Stand `5906f0c`).
Alles liegt unter `Kollege/Seil_Haken/`. Ein Commit pro Teil: Seil, Haken, Werte (optional), dann diese Rückmeldung.

| Datei | Inhalt |
|---|---|
| `RopeLogic.h` / `.cpp` | Aufgabe A: `ComputeRopeCorrection`, `StaminaAfterCling`, `CanKeepClinging` |
| `PitonLogic.h` / `.cpp` | Aufgabe B: `NewPiton`, `ApplyFall`, `PitonBroke`, `PitonWarning`, `CanPlacePiton`, `CanRemovePiton` |
| `CsvRows.h` / `.cpp` | Aufgabe C: `SplitCsvLine`, `ParseStaminaRow`, `ParseWeaponRow` |
| `Tests/*.cpp`, `Tests/TestUtil.h` | Tests ohne fremde Bibliothek |
| `run_tests.sh`, `README.md` | Bauen und Testen (g++, clang++, Visual Studio) |

Die Schnittstellen sind wie in der Übergabe. Einzige Änderung: Die Standardwerte in den Funktionsköpfen
sind Konstanten statt Zahlen (`kDefaultRopeStiffness = 0.5f`, `kClingCostPerSec = 16.7f`).

## 2. Tests

**Alle 80 Tests bestehen**, mit g++ 13.3 und clang++ 18.1, ohne Warnungen (`-Wall -Wextra -pedantic`,
zusätzlich geprüft mit `-Wconversion -Wshadow` sowie AddressSanitizer und UBSan).

| Teil | Tests | davon aus der Übergabe-Tabelle |
|---|---|---|
| Seil | 22 | alle 9 |
| Haken | 28 | alle 13 |
| Werte (CSV) | 30 | (keine Tabelle) |

Nicht getestet: Visual Studio (MSVC), weil hier nicht vorhanden. Die Befehle dafür stehen im README.

## 3. Annahmen, bitte prüfen

**Seil**
1. **Einheiten:** Die Rechnung läuft in Metern, Unreal rechnet in Zentimetern. Entweder durch 100 teilen
   oder `maxLength = 1000.0f` übergeben. Beides ist getestet.
2. **Nur B wird korrigiert.** Ob B gebremst wird oder A mitgezogen wird, entscheidest du beim Aufruf.
   Für gegenseitiges Ziehen: B bekommt die halbe Korrektur, A die halbe Korrektur aus
   `ComputeRopeCorrection(posB, posA)`. Getestet: Die beiden Korrekturen sind genau entgegengesetzt.
3. **Abstand = gerade Linie im Raum** (auch die Höhe zählt). Ab der Zwischensicherung (4.2) läuft das Seil
   über den Haken. Dann sollte man nur vom letzten Haken bis B messen, mit der restlichen Seillänge als `maxLength`.
4. **`stiffness` gilt pro Aufruf.** Wird die Funktion jeden Tick aufgerufen, zieht das Seil bei hoher
   Bildrate schneller nach als bei tiefer. Falls das stört, kann man `stiffness` aus `dt` berechnen,
   z.B. `1 - pow(1 - s, dt * 60)`. Habe ich nicht eingebaut, weil die Schnittstelle festgelegt war.
5. **Festkrallen:** Mit 100 Ausdauer hält man 5.99 s. Negative `dt` oder Kosten zählen als 0, Festkrallen
   erhöht die Ausdauer also nie. Schwierigkeit (Expedition mal 1.3) geht über den Parameter `clingCostPerSec`.

**Haken**

6. **Haltbarkeit gleich verteilt:** 0 bis 1/3 ergibt 1 Sturz, 1/3 bis 2/3 ergibt 2, 2/3 bis 1 ergibt 3.
   Werte ausserhalb 0..1 und NaN werden begrenzt.
7. **Neuer Haken mit nur 1 Sturz:** `bent = false`, aber `PitonWarning = true` (laut Tabelle warnt jeder Haken
   mit `fallsLeft = 1`). Ein schlechter Haken warnt also schon beim Setzen. Im Spiel passt dazu z.B. ein
   dumpfer Klang beim Einschlagen (4.1: „der Klang wird heller, wenn er fest sitzt“).
8. Ein verbogener Haken bleibt verbogen. Ein gerissener Haken warnt nicht mehr (dann gilt `PitonBroke`),
   weitere Stürze lassen `fallsLeft` bei 0.
9. **Solo-Test:** Ohne Seil ist man selbst der Letzte, also `CanRemovePiton(true)` übergeben.

**Werte (CSV)**

10. Spalten werden über den Namen in der ersten Zeile gefunden, die Reihenfolge ist egal. Zahlen immer mit Punkt.
    In Unreal übernimmt das der DataTable-Import, der Code hier ist nur für Tests ausserhalb der Engine.
    Ein Test prüft, dass `Festkrallen` in `DT_Ausdauer.csv` gleich `kClingCostPerSec` ist. Ändert sich einer
    der beiden Werte, schlägt der Test an.

## 4. Offene Fragen

1. **`CanPlacePiton(8, true) = false` („Vorrat voll“):** Wenn `pitonsHeld` die Haken im Inventar sind, ist das
   verkehrt herum: Zum Setzen braucht man mindestens 1 Haken, und ein voller Vorrat müsste eher das
   Ausschlagen (Mitnehmen) verhindern. Ich habe es wie in der Tabelle gebaut. Ist `pitonsHeld` als
   „schon gesetzte Haken“ gemeint? Wenn nicht, schlage ich vor: Setzen bei `pitonsHeld > 0`, Ausschlagen
   nur bei `pitonsHeld < kMaxPitonsPerPerson`. Im Moment gibt auch `CanPlacePiton(0, true)` true zurück.
2. **Fängt der Haken den Sturz noch auf, bei dem `fallsLeft` auf 0 geht?** `fallsLeft` heisst „wie viele Stürze
   der Haken noch hält“, also müsste er diesen Sturz noch halten und danach weg sein. „Bei 0 reisst er“ kann
   aber auch heissen, dass er während dieses Sturzes reisst und man bis zum nächsten Haken fällt.
   Die Logik ist für beides gleich, nur die Reaktion im Spiel unterscheidet sich.
3. **Brüchiger Fels, Bohrhaken, Eisschraube:** Die Schnittstelle kennt nur `onRockOrCrack`. Soll brüchiger Fels
   schlechtere Haken geben (z.B. immer nur 1 Sturz)? Im Moment ist das nicht abgebildet.
4. **Namensraum:** `Vec3` und `Piton` liegen global. In Unreal würde ich sie in einen Namensraum legen
   (z.B. `Seilschaft::`), damit es keine Namenskonflikte gibt. Nicht gemacht, weil die Schnittstelle festgelegt war.
