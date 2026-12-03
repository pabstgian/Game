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
| `Texte/UnrealStrings.h` / `.cpp` | Wandelt `Strings_DE.csv` in `Strings_DE_Unreal.csv` (Key,SourceString) | 6 (Übergabe) |
| `Texte/MakeUnrealStrings.cpp` | Programm, das `Strings_DE_Unreal.csv` schreibt | |
| `Texte/make_unreal_strings.sh` | Baut das Programm und erzeugt die Datei neu | |
| `Texte/Tests/UnrealStringsTest.cpp` | Tests zur Umwandlung und zu `FormatCsvLine`, Vergleich der beiden echten Dateien | |
| `Tests/ValueTables.h` | Test-Hilfe: liest die Werte-Tabellen | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Rückmeldung an Gian: Commits, Tests, Annahmen, offene Fragen | |

**Seit Übergabe 4** (Gians Antworten auf die offenen Fragen): Lärm in zwei Stufen mit `NoiseSource`,
`ScaledStormDuration`, Kälte unter den Wolken schwächer, Sturm enthält den Wind, halbes Grund-Auskühlen,
Sonne wärmt, Jacken-Faktor statt Ja/Nein, Kälte-Stufe 0 bis 3. Was sich dabei an den Tests geändert hat:
`Kollege/Aufgaben_4/Rueckmeldung.md`.

Neue Werte-Tabellen: `Vorbereitung/Werte/DT_Schwierigkeit.csv` und `DT_Spielerzahl.csv`. Neue Textliste für Unreal: `Vorbereitung/Texte/Strings_DE_Unreal.csv`.
Die Structs `DifficultyRow` und `PlayerCountRow` und ihre Parser stehen in `Kollege/Seil_Haken/CsvRows.h`,
neben `WeaponRow`, dazu neu `FormatCsvLine` (Gegenstück zu `SplitCsvLine`).
Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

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
cl /std:c++17 /EHsc /W4 /utf-8 Texte\UnrealStrings.cpp Texte\Tests\UnrealStringsTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\unreal_strings_test.exe /Fobuild\
build\unreal_strings_test.exe ..\..\Vorbereitung\Texte
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument. Ohne Argument suchen sie
`../../Vorbereitung/Werte` (Textliste: `../../Vorbereitung/Texte`), also passend, wenn man sie aus
`Kollege/Aufgaben_3` startet.

## Textliste für Unreal neu erzeugen

Nach jeder Änderung an `Vorbereitung/Texte/Strings_DE.csv`, im Ordner `Kollege/Aufgaben_3`:

```bash
./Texte/make_unreal_strings.sh
./run_tests.sh
```

Windows mit Visual Studio:

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 Texte\MakeUnrealStrings.cpp Texte\UnrealStrings.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\make_unreal_strings.exe /Fobuild\
build\make_unreal_strings.exe ..\..\Vorbereitung\Texte\Strings_DE.csv ..\..\Vorbereitung\Texte\Strings_DE_Unreal.csv
```

Das Programm prüft zuerst `Strings_DE.csv` (Key leer oder doppelt, Deutsch leer, Zeilenumbruch in einer Zelle,
Backslash). Bei einem Fehler schreibt es nichts und nennt die Zeile. `Strings_DE.csv` selbst wird nie verändert.
`Strings_DE_Unreal.csv` hat genau die Spalten `Key,SourceString`, ist UTF-8 mit BOM und hat `\n` als Zeilenende.
`run_tests.sh` meldet einen Fehler, wenn die Datei nicht mehr zu `Strings_DE.csv` passt.
