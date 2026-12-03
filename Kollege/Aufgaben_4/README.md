# Übergabe 4: Korrekturen, Abnutzung, Herstellen, Weitergeben

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_4.md`. Gleicher Aufbau wie `Kollege/Aufgaben_3/`.

Die Korrekturen aus Aufgabe A stecken in den bestehenden Dateien von `Kollege/Aufgaben_3/`
(Schwierigkeit, Kälte) und `Vorbereitung/Werte/`.

| Datei | Inhalt | Schritt |
|---|---|---|
| `Abnutzung/WearLogic.h` / `.cpp` | Abnutzung, Rutsch- und Reiss-Chance, Kapp-Zeit, Reparatur, kaputte Funde, `Roll` | 8.12 |
| `Abnutzung/Tests/WearLogicTest.cpp` | Tests mit den Werten aus `DT_Abnutzung.csv`, Waffe über `IsJammed` | |
| `Tests/Tables.h` | Test-Hilfe: liest die neuen Werte-Tabellen | |
| `run_tests.sh` | Baut und startet alle Tests | |

Neue Werte-Tabelle: `Vorbereitung/Werte/DT_Abnutzung.csv`. Die Structs und Parser (`WearRow`, `ParseWearRow`)
stehen in `Kollege/Seil_Haken/CsvRows.h`. Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

**Waffe:** Ob sie klemmt, sagt weiterhin `IsJammed` aus `Kollege/Aufgaben_2/Waffen/WeaponLogic.h`. Aus
`DT_Abnutzung.csv` kommt die Abnutzung pro Schuss und der Startwert für kaputte Funde. Ein Test prüft, dass
`WirkungAb` der Waffe gleich `kJamThreshold` (0.8) ist.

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
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument. Ohne Argument suchen sie
`../../Vorbereitung/Werte`, also passend, wenn man sie aus `Kollege/Aufgaben_4` startet.
