# Übergabe 2: Waffen, Inventar, Textliste

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_2.md`. Gleicher Aufbau wie `Kollege/Seil_Haken/`.

| Datei | Inhalt | Schritt |
|---|---|---|
| `Waffen/WeaponLogic.h` / `.cpp` | Atem anhalten, Schiessen, Nachladen, Ladehemmung | 5.1, 5.2, 8.12 |
| `Waffen/Tests/WeaponLogicTest.cpp` | Tests zu den Waffen, mit den echten Werten aus `DT_Waffen.csv` | |
| `Inventar/InventoryLogic.h` / `.cpp` | Gesamtgewicht, Ausdauer-Faktor, Plätze | 6.3 |
| `Inventar/Tests/InventoryLogicTest.cpp` | Tests zum Inventar, teils mit echten Waffen aus `DT_Waffen.csv` | |
| `Tests/WeaponTable.h` | Test-Hilfe: liest `DT_Waffen.csv` | |
| `run_tests.sh` | Baut und startet alle Tests | |

Verwendet aus Übergabe 1: `Kollege/Seil_Haken/CsvRows.h` (`WeaponRow`, `ParseWeaponRow`) und
`Kollege/Seil_Haken/Tests/TestUtil.h`. Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.
Werte, die in den CSV-Dateien stehen, werden nicht wiederholt, sondern dort gelesen.

## Tests starten

Linux, macOS oder Windows mit MSYS2 / Git Bash, im Ordner `Kollege/Aufgaben_2`:

```bash
./run_tests.sh
```

Mit clang statt g++:

```bash
CXX=clang++ ./run_tests.sh
```

Windows mit Visual Studio (in der „Developer Command Prompt“, im Ordner `Kollege/Aufgaben_2`):

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 Waffen\WeaponLogic.cpp Waffen\Tests\WeaponLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\weapon_test.exe /Fobuild\
build\weapon_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Inventar\InventoryLogic.cpp Inventar\Tests\InventoryLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\inventory_test.exe /Fobuild\
build\inventory_test.exe ..\..\Vorbereitung\Werte
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument. Ohne Argument suchen sie
`../../Vorbereitung/Werte`, also passend, wenn man sie aus `Kollege/Aufgaben_2` startet.
