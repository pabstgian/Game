# Übergabe 5: Haken, Sturz, Fixseil, Respawn, Leine, Gegner, Endkampf, Funk-Regie, Fotos

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_5.md`. Gleicher Aufbau wie `Kollege/Aufgaben_4/`.

Teil A (Haken-Korrekturen) steckt in den bestehenden Dateien von `Kollege/Seil_Haken/` (`PitonLogic`).

| Datei | Inhalt | Schritt |
|---|---|---|
| `Sturz/FallLogic.h` / `.cpp` | Fallhöhe mit Zwischensicherung, Sturz-Stärke, Aufprall-Schaden, Notfallschirm | 4.2, 6.4, 8.1 |
| `Sturz/Tests/FallLogicTest.cpp` | Tests, zusammen mit `ApplyFall` (Haken) und der Seil-Abnutzung | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Rückmeldung an Gian: Commits, Tests, angepasste alte Tests, Annahmen, offene Fragen | |

Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

**Sturz:** `FallDistance` → `ClassifyFall`. Hält das Seil, gibt `CaughtFallDamage` den Schaden (hart: 5). Nur bei
`IsHardFall` wird der Haken belastet (`PitonHoldsFall`, dann `ApplyFall`) und das Seil nutzt sich ab
(`WearAfterUse` mit der Zeile `Seil`). Hält das Seil nicht, gibt `ImpactDamage(freierFall, schirmOffen)` den
Schaden. Ob der Schirm offen ist, entscheidet das Spiel: Schirm im Inventar, Spieler löst aus und
`ParachuteCanOpen(freierFall)`.

## Tests starten

Linux, macOS oder Windows mit MSYS2 / Git Bash, im Ordner `Kollege/Aufgaben_5`:

```bash
./run_tests.sh
```

Mit clang statt g++:

```bash
CXX=clang++ ./run_tests.sh
```

Windows mit Visual Studio (in der „Developer Command Prompt“, im Ordner `Kollege/Aufgaben_5`):

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 Sturz\FallLogic.cpp Sturz\Tests\FallLogicTest.cpp ..\Seil_Haken\PitonLogic.cpp ..\Aufgaben_4\Abnutzung\WearLogic.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\fall_test.exe /Fobuild\
build\fall_test.exe ..\..\Vorbereitung\Werte
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument. Ohne Argument suchen sie
`../../Vorbereitung/Werte`, also passend, wenn man sie aus `Kollege/Aufgaben_5` startet.
