# Übergabe 2: Waffen, Inventar, Textliste

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_2.md`. Gleicher Aufbau wie `Kollege/Seil_Haken/`.

| Datei | Inhalt | Schritt |
|---|---|---|
| `Waffen/WeaponLogic.h` / `.cpp` | Atem anhalten, Schiessen, Nachladen, Ladehemmung | 5.1, 5.2, 8.12 |
| `Waffen/Tests/WeaponLogicTest.cpp` | Tests zu den Waffen, mit den echten Werten aus `DT_Waffen.csv` | |
| `Inventar/InventoryLogic.h` / `.cpp` | Gesamtgewicht, Ausdauer-Faktor, Plätze | 6.3 |
| `Inventar/Tests/InventoryLogicTest.cpp` | Tests zum Inventar, teils mit echten Waffen aus `DT_Waffen.csv` | |
| `Texte/Tests/StringsCheck.cpp` | Prüft `Vorbereitung/Texte/Strings_DE.csv` (Spalten, Keys, Deutsch, Englisch) | 14.3, 15.6 |
| `Tests/WeaponTable.h` | Test-Hilfe: liest `DT_Waffen.csv` | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Tests, Annahmen und offene Fragen an Gian | |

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
cl /std:c++17 /EHsc /W4 /utf-8 Texte\Tests\StringsCheck.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\strings_check.exe /Fobuild\
build\strings_check.exe ..\..\Vorbereitung\Texte\Strings_DE.csv
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument. Ohne Argument suchen sie
`../../Vorbereitung/Werte`, also passend, wenn man sie aus `Kollege/Aufgaben_2` startet.
`strings_check` bekommt den Pfad zu `Strings_DE.csv`. Nach jedem Nachtrag neuer Sätze wieder laufen lassen.

## Textliste `Vorbereitung/Texte/Strings_DE.csv`

- Eine Zeile pro Äusserung, so wie sie in `Story_Texte.md` nummeriert ist (ein Funkspruch, eine Tagebuchseite,
  eine Voiceline). Bricht Elias mitten im Funkspruch durch, bleibt es eine Zeile, und `Regie` sagt, ab welchem Wort.
- `Deutsch` enthält keine Regieanweisungen. Kippt ein Wort in der Mitte (z.B. „wa– *[kippt]* –arm“), steht
  in `Deutsch` das ganze Wort („warm“) und in `Regie` die Aufteilung („Elias „wa–“, Stimme „–arm““).
- `Hoehe` ist nur gefüllt, wenn `Story_Texte.md` die Stufe nennt. Bei Intro, Tagebuch, Notizen und Abspann ist sie leer.
- Komma als Trenner, Felder mit Komma stehen in `"..."`, UTF-8 ohne BOM, ein Zeilenende pro Zeile.
