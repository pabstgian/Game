# Übergabe 4: Korrekturen, Abnutzung, Herstellen, Weitergeben

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_4.md`. Gleicher Aufbau wie `Kollege/Aufgaben_3/`.

Die Korrekturen aus Aufgabe A stecken in den bestehenden Dateien von `Kollege/Aufgaben_3/`
(Schwierigkeit, Kälte) und `Vorbereitung/Werte/`.

| Datei | Inhalt | Schritt |
|---|---|---|
| `Abnutzung/WearLogic.h` / `.cpp` | Abnutzung, Rutsch- und Reiss-Chance, Kapp-Zeit, Reparatur, kaputte Funde, `Roll` | 8.12 |
| `Abnutzung/Tests/WearLogicTest.cpp` | Tests mit den Werten aus `DT_Abnutzung.csv`, Waffe über `IsJammed` | |
| `Herstellen/CraftingLogic.h` / `.cpp` | Rezept-Status für das Menü, Herstellen im Lager | 8.13 |
| `Herstellen/Tests/CraftingLogicTest.cpp` | Tests mit den Rezepten aus `DT_Rezepte.csv` | |
| `Weitergeben/TransferLogic.h` / `.cpp` | Am Seil weitergeben, Zuwerfen mit Fang-Chance | 8.11 |
| `Weitergeben/Tests/TransferLogicTest.cpp` | Tests zum Weitergeben, zusammen mit `Roll` | |
| `Tests/Tables.h` | Test-Hilfe: liest die neuen Werte-Tabellen | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Rückmeldung an Gian: Commits, Tests, angepasste alte Tests, Annahmen, offene Fragen | |

Neue Werte-Tabellen: `Vorbereitung/Werte/DT_Abnutzung.csv` und `DT_Rezepte.csv`. Die Structs und Parser
(`WearRow`, `ParseWearRow`, `RecipeRow`, `ParseRecipeRow`)
stehen in `Kollege/Seil_Haken/CsvRows.h`. Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

**Waffe:** Ob sie klemmt, sagt weiterhin `IsJammed` aus `Kollege/Aufgaben_2/Waffen/WeaponLogic.h`. Aus
`DT_Abnutzung.csv` kommt die Abnutzung pro Schuss und der Startwert für kaputte Funde. Ein Test prüft, dass
`WirkungAb` der Waffe gleich `kJamThreshold` (0.8) ist.

**Herstell-Menü:** `AllRecipeStatus` liefert die Liste in CSV-Reihenfolge. Pro Zeile: `result`, `ingredients`
(`have` / `need`, `enough = false` → Zutat rot, `FormatIngredient` gibt „Flieger-Federn 3/4“), `canCraft`
(`false` → Zeile grau) und `reason`. Der Knopf „Herstellen“ ruft `Craft` auf. Ausserhalb des Lagers steht
überall „Nur im Lager“. `Craft` prüft keinen Platz und kein Gewicht im Rucksack.

**Zuwerfen:** Ob gefangen wird, entscheidet `Roll(CatchChance(...), random01)` aus `Abnutzung/WearLogic.h`,
mit `random01` von aussen (in Unreal z.B. `FMath::FRand()`).

## Tests starten

Linux, macOS oder Windows mit MSYS2 / Git Bash, im Ordner `Kollege/Aufgaben_4`:

```bash
./run_tests.sh
```

Mit clang statt g++:

```bash
CXX=clang++ ./run_tests.sh
```

Windows mit Visual Studio (in der „Developer Command Prompt“, im Ordner `Kollege/Aufgaben_4`):

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 Abnutzung\WearLogic.cpp Abnutzung\Tests\WearLogicTest.cpp ..\Seil_Haken\CsvRows.cpp ..\Aufgaben_2\Waffen\WeaponLogic.cpp /Febuild\wear_test.exe /Fobuild\
build\wear_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Herstellen\CraftingLogic.cpp Herstellen\Tests\CraftingLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\crafting_test.exe /Fobuild\
build\crafting_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Weitergeben\TransferLogic.cpp Weitergeben\Tests\TransferLogicTest.cpp Abnutzung\WearLogic.cpp /Febuild\transfer_test.exe /Fobuild\
build\transfer_test.exe
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument (`transfer_test` braucht keinen). Ohne Argument suchen sie
`../../Vorbereitung/Werte`, also passend, wenn man sie aus `Kollege/Aufgaben_4` startet.
