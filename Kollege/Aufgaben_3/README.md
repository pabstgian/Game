# Übergabe 3: Schwierigkeit, Funk, Kälte, Textliste für Unreal

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_3.md`. Gleicher Aufbau wie `Kollege/Seil_Haken/` und `Kollege/Aufgaben_2/`.

| Datei | Inhalt | Schritt |
|---|---|---|
| `Schwierigkeit/DifficultyLogic.h` / `.cpp` | Ausdauer, Gegner, Lager-Kiste und Lärm nach Stufe und Spielerzahl | 9.1, 15.2 |
| `Schwierigkeit/Tests/DifficultyLogicTest.cpp` | Tests mit den echten Werten aus `DT_Schwierigkeit.csv` und `DT_Spielerzahl.csv` | |
| `Funk/VoiceLogic.h` / `.cpp` | Lautstärke direkt und über Funk, Rauschen, Reichweite | 14.4 |
| `Funk/Tests/VoiceLogicTest.cpp` | Tests zum Funk, Expedition-Reichweite aus `DT_Schwierigkeit.csv` | |
| `Kaelte/ColdLogic.h` / `.cpp` | Kälte-Wert, Körperwärme, Wärmen, Tee, steife Finger und Erfrierung | 10.4 |
| `Kaelte/Tests/ColdLogicTest.cpp` | Tests zur Kälte, Faktoren `Auskuehlen` aus `DT_Schwierigkeit.csv` | |
| `Tests/ValueTables.h` | Test-Hilfe: liest die Werte-Tabellen | |
| `run_tests.sh` | Baut und startet alle Tests | |

Neue Werte-Tabellen: `Vorbereitung/Werte/DT_Schwierigkeit.csv` und `DT_Spielerzahl.csv`.
Die Structs `DifficultyRow` und `PlayerCountRow` und ihre Parser stehen in `Kollege/Seil_Haken/CsvRows.h`,
neben `WeaponRow`. Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

## Tests starten

Linux, macOS oder Windows mit MSYS2 / Git Bash, im Ordner `Kollege/Aufgaben_3`:

```bash
./run_tests.sh
```

Mit clang statt g++:

```bash
CXX=clang++ ./run_tests.sh
```

Windows mit Visual Studio (in der „Developer Command Prompt“, im Ordner `Kollege/Aufgaben_3`):

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 Schwierigkeit\DifficultyLogic.cpp Schwierigkeit\Tests\DifficultyLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\difficulty_test.exe /Fobuild\
build\difficulty_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Funk\VoiceLogic.cpp Funk\Tests\VoiceLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\voice_test.exe /Fobuild\
build\voice_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Kaelte\ColdLogic.cpp Kaelte\Tests\ColdLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\cold_test.exe /Fobuild\
build\cold_test.exe ..\..\Vorbereitung\Werte
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument. Ohne Argument suchen sie
`../../Vorbereitung/Werte`, also passend, wenn man sie aus `Kollege/Aufgaben_3` startet.
