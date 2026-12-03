# Seil und Haken: reine C++-Logik

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_Phase3_4.md`.

| Datei | Inhalt | Schritt |
|---|---|---|
| `RopeLogic.h` / `.cpp` | Abstandsregel (Korrektur) und Festkrallen | 3.2, 3.3 |
| `PitonLogic.h` / `.cpp` | Haken: Vorrat, Haltbarkeit, Warnung, Ausschlagen | 4.1, 4.4 |
| `CsvRows.h` / `.cpp` | CSV-Zeile aus `Vorbereitung/Werte/` in Struct wandeln (optional) | Werte |
| `Tests/RopeLogicTest.cpp` | Tests zum Seil | |
| `Tests/PitonLogicTest.cpp` | Tests zu den Haken | |
| `Tests/CsvRowsTest.cpp` | Tests zum Einlesen, liest die echten CSV-Dateien | |
| `Tests/TestUtil.h` | Kleine Test-Hilfe (zählt bestanden/fehlgeschlagen) | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Annahmen und offene Fragen an Gian | |

Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

## Tests starten

Linux, macOS oder Windows mit MSYS2 / Git Bash:

```bash
./run_tests.sh
```

Mit clang statt g++:

```bash
CXX=clang++ ./run_tests.sh
```

Von Hand (ein Test):

```bash
g++ -std=c++17 -Wall -Wextra -pedantic RopeLogic.cpp Tests/RopeLogicTest.cpp -o build/rope_test
./build/rope_test
```

Windows mit Visual Studio (in der „Developer Command Prompt“, im Ordner `Kollege/Seil_Haken`):

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 RopeLogic.cpp Tests\RopeLogicTest.cpp /Febuild\rope_test.exe /Fobuild\
build\rope_test.exe
cl /std:c++17 /EHsc /W4 /utf-8 PitonLogic.cpp Tests\PitonLogicTest.cpp /Febuild\piton_test.exe /Fobuild\
build\piton_test.exe
cl /std:c++17 /EHsc /W4 /utf-8 CsvRows.cpp Tests\CsvRowsTest.cpp /Febuild\csv_test.exe /Fobuild\
build\csv_test.exe ..\..\Vorbereitung\Werte
```

Jeder Test gibt `[OK]` oder `[FEHLER]` pro Fall aus und endet mit Exit-Code 0, wenn alles bestanden ist.
Der CSV-Test bekommt den Ordner mit den CSV-Dateien als Argument. Ohne Argument sucht er
`../../Vorbereitung/Werte`, also passend, wenn man ihn aus `Kollege/Seil_Haken` startet.
Die Build-Ausgaben landen in `build/` (wird von Git ignoriert).

## Hinweise für die Anbindung in Unreal

- **Einheiten:** Die Logik rechnet in Metern. Unreal rechnet in Zentimetern. Entweder `FVector` durch 100 teilen
  oder `maxLength` in Zentimetern übergeben (`1000.0f`). Die Rechnung funktioniert in jeder Einheit.
- **`ComputeRopeCorrection` korrigiert nur B.** Wer gezogen wird, entscheidet der Aufrufer. Für „beide ziehen
  sich gegenseitig“ kann man B die halbe Korrektur geben und A die halbe Korrektur aus
  `ComputeRopeCorrection(posB, posA, ...)`.
- **Haken-Zufall:** `NewPiton` bekommt eine Zufallszahl von 0 bis 1 übergeben, z.B. aus `FMath::FRand()`
  oder einem `FRandomStream` auf dem Server.
- **Ausschlagen allein:** Im Solo-Test gibt es kein Seil. Dann sollte man `CanRemovePiton(true)` übergeben,
  denn man ist selbst der Letzte.
- **Setzen und Ausschlagen (seit Übergabe 5):** Setzen braucht mindestens 1 Haken im Vorrat
  (`CanPlacePiton(pitonsHeld, onRockOrCrack)`). Ausschlagen geht nur mit
  `CanRemovePiton(isLastInRope) && CanTakePiton(pitonsHeld)`, also nicht mit vollem Vorrat (8).
- **Sturz in den Haken:** zuerst `PitonHoldsFall(haken)` mit dem Haken **vor** dem Sturz fragen, dann
  `ApplyFall`. Der Sturz, der den Haken auf 0 bringt, wird noch gefangen. Danach ist der Haken weg.
- **Brüchiger Fels:** `NewPiton(zufall, true)` gibt immer einen Haken mit 1 Sturz. Ohne zweiten Wert wie bisher.
