# Rückmeldung an Gian: Übergabe 3 (Schwierigkeit, Funk, Kälte, Textliste für Unreal)

## 0. Vorab: Branch

- **Branch:** `claude/hopeful-clarke-pvqbc2`, nicht `kollege/...`. Aus dieser Sitzung kann ich nur auf diesen
  Branch pushen. Auf den Hauptbranch ist nichts gepusht.
- Der Branch enthält deinen Hauptbranch `ccr-6b5cba73-4t0icb` bis `0c436e4` (Übergabe 3) vollständig.
  Darauf liegen nur die 4 Commits unten (plus diese Rückmeldung). Ein Merge geht ohne Konflikte (Fast-Forward).

## 1. Dateien und Commits

| Aufgabe | Commit | Dateien |
|---|---|---|
| A Schwierigkeit und Spielerzahl | `19309e1` | `Vorbereitung/Werte/DT_Schwierigkeit.csv`, `DT_Spielerzahl.csv`, `Werte/README.md` (2 Zeilen), `Kollege/Seil_Haken/CsvRows.h/.cpp` (neue Structs und Parser), `Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h/.cpp`, `Schwierigkeit/Tests/DifficultyLogicTest.cpp`, `Tests/ValueTables.h`, `run_tests.sh`, `README.md`, `.gitignore` |
| B Funk | `6e0d59a` | `Kollege/Aufgaben_3/Funk/VoiceLogic.h/.cpp`, `Funk/Tests/VoiceLogicTest.cpp` |
| C Kälte | `09f34c5` | `Kollege/Aufgaben_3/Kaelte/ColdLogic.h/.cpp`, `Kaelte/Tests/ColdLogicTest.cpp` |
| D Textliste für Unreal | `78ad478` | `Vorbereitung/Texte/Strings_DE_Unreal.csv`, `Kollege/Aufgaben_3/Texte/UnrealStrings.h/.cpp`, `Texte/MakeUnrealStrings.cpp`, `Texte/make_unreal_strings.sh`, `Texte/Tests/UnrealStringsTest.cpp`, `Kollege/Seil_Haken/CsvRows.h/.cpp` (`FormatCsvLine`) |

`run_tests.sh` und `README.md` in `Kollege/Aufgaben_3/` wachsen mit jedem Commit mit.
`Strings_DE.csv` ist unverändert. `TestUtil.h` ist unverändert. In `CsvRows` ist nur Neues dazugekommen,
die 80 Tests aus Übergabe 1 und die 76 aus Übergabe 2 laufen weiterhin.

## 2. Tests

Alle Tests bestehen, mit g++ 13.3 und clang++ 18.1, ohne Warnungen (`-Wall -Wextra -pedantic`, zusätzlich
`-Wconversion -Wshadow` sowie AddressSanitizer und UBSan mit g++). Ausgabe von `Kollege/Aufgaben_3/run_tests.sh`:

```
---- difficulty_test ----
DifficultyLogic: 47 bestanden, 0 fehlgeschlagen
---- voice_test ----
VoiceLogic: 22 bestanden, 0 fehlgeschlagen
---- cold_test ----
ColdLogic: 40 bestanden, 0 fehlgeschlagen
---- unreal_strings_test ----
UnrealStrings: 30 bestanden, 0 fehlgeschlagen
---- make_unreal_strings (nur bauen) ----
Alle Tests bestanden.
```

- **A Schwierigkeit:** alle 14 Fälle aus der Tabelle. Die Faktoren kommen aus den echten CSV-Dateien, nicht aus
  dem Testcode. Ein Test prüft die Prompt-Werte in `DT_Schwierigkeit.csv` (Einsteiger 0.75, Expedition 1.3 und 0.8,
  Lärm nur auf Expedition), einer prüft „1 Spieler zählt wie 2“ in `DT_Spielerzahl.csv`.
  Dazu Rundungsfälle (10 × 1.15 = 12, 10 × 0.7 = 7, siehe Annahme 2), 0 und negative Grundwerte, NaN.
- **B Funk:** alle 11 Fälle aus der Tabelle. Die Expedition-Reichweite (0.7) kommt aus der CSV.
  Dazu: genau 60 % noch ohne Rauschen, Rauschen höchstens 1.0, Sturm ohne Funk gibt kein Rauschen, NaN, negative Werte.
- **C Kälte:** alle 18 Fälle aus der Tabelle, `Auskuehlen` für Normal und Expedition aus der CSV.
  Dazu: Biwakschachtel, Feuer in der Biwakschachtel, 100 kleine Schritte = ein grosser Schritt, Grenzen 40 / 25 / 15
  genau, Wind über 1, über dem Gipfel, negative Zeit, Handschuhe ändern das Auskühlen nicht.
- **D Textliste:** Vergleich der beiden echten Dateien: gleich viele Zeilen (97 / 97), dieselben 96 Keys in derselben
  Reihenfolge, `SourceString` genau gleich `Deutsch`, Kopfzeile genau `Key,SourceString`, je 2 Spalten, und die Datei
  ist byte-genau das, was das Programm heute erzeugen würde (also aktuell). Dazu Tests mit kleinen Beispielen:
  Komma und Anführungszeichen im Text, BOM, Windows-Zeilenende, Leerzeilen, andere Spaltenreihenfolge, und jede
  Fehlermeldung (Key doppelt oder leer, Deutsch leer, Umbruch in einer Zelle, Backslash, Spalte fehlt).
  Gegenprobe gemacht: Eine Zeile aus `Strings_DE_Unreal.csv` gelöscht, der Test schlägt an.
- Nicht getestet: Visual Studio (MSVC) und der echte Import in Unreal, beides hier nicht vorhanden. Befehle im README.

## 3. Annahmen, bitte prüfen

**A Schwierigkeit und Spielerzahl**

1. **Gegner-Anzahl wird kaufmännisch gerundet:** x.5 geht nach oben (4 × 1.15 = 4.6 → 5, 10 × 1.15 = 11.5 → 12,
   2 × 1.3 = 2.6 → 3, 1 × 1.3 → 1). Mindestens 1, wenn vorher mindestens 1. 0 bleibt 0, negative Werte geben 0.
2. **Rechentoleranz:** `float` rechnet 10 × 1.15 als 11.4999…, das würde zu 11 statt 12. Ich rechne darum mit
   `double` und einer kleinen Toleranz (`kRoundingTolerance = 1e-4`). Dasselbe bei der Lager-Kiste:
   10 × 0.7 ergibt 7 und nicht 6.
3. **Lager-Kiste wird abgerundet** (wie in der Übergabe): 8 Haken auf Expedition → 6, 5 → 3, 1 → 1.
4. **Erholung:** In `DT_Ausdauer.csv` steht Erholung als negativer Verbrauch (z.B. `Erholung_Vorsprung` = −10).
   Wer diese Zeilen durch `ScaledStaminaCost` schickt, bekommt auf Expedition eine *schnellere* Erholung (−13).
   Für diese Zeilen also `ScaledStaminaRecovery` (−10 × 0.8 = −8) nehmen. Steht so im Header.
5. **`Spieler` ist die erste Spalte** von `DT_Spielerzahl.csv`, sie wird in Unreal zum Row Name („1“ bis „4“).
   `RowForPlayers` sucht über diese Spalte, nicht über die Position. Fehlt eine Zeile, kommt eine neutrale Zeile
   (alles 1.0) zurück statt eines Absturzes.
6. **Lärm:** genau auf der Hörgrenze (z.B. Lärm 0.5 in genau 20 m) hört der Gegner nichts (`<`, wie „näher als“).
   `loudness01` wird auf 0..1 begrenzt.
7. **„Schlauere Gegner“** (Prompt, „Weitere Entscheidungen“, Schwierigkeitsstufen) hat keine Spalte bekommen, weil die Übergabe keine nennt. Das ist KI-Verhalten
   und gehört wohl zu dir in Unreal.

**B Funk**

8. Innerhalb der Reichweite ist `radioVolume` immer 1.0. Leiser wird der Funk nicht, nur das Rauschen nimmt zu.
9. Genau am Ende der Reichweite (800 m) gibt es keinen Funk mehr. Genau bei 60 % gibt es noch kein Rauschen.
10. Ohne Funkverbindung ist auch `radioNoise` 0 (auch im Sturm), damit niemand Rauschen ohne Funk abspielt.

**C Kälte**

11. Umgesetzt genau wie in der Übergabe beschrieben. Die Zahlen sind Startwerte als `constexpr` oben in
    `ColdLogic.h`. Der Schwierigkeits-Faktor kommt als Parameter (`Auskuehlen` aus der CSV).
12. **Wärmequelle statt Auskühlen:** Lagerfeuer und Biwakschachtel zusammen ergeben +10/s (das Feuer zählt),
    nicht +15/s. Jacke und Schwierigkeit spielen beim Wärmen keine Rolle.
13. **Handschuhe ändern das Auskühlen nicht**, nur die Schwelle für steife Finger (25 statt 40) und das Zielen (× 1.1).
14. **Zwischen 40 und 60 gibt es keine Wirkung** (die Tabelle nennt „ab 60“ und „unter 40“). Siehe Frage 5.
15. **Ohne Wärmequelle erholt man sich nie:** Bei Kälte 0 bleibt die Körperwärme gleich. Siehe Frage 3.
16. **Tee** wärmt nur. Die „etwas Ausdauer“ aus Schritt 8.8 und die Zahl der Portionen sind nicht Teil der
    Kälte-Logik (Portionen gehören ins Inventar).
17. Ungültige Werte: Wärme ausserhalb 0..100 wird begrenzt, negative Zeit und negative Faktoren zählen als 0,
    NaN als Höhe gibt keine Höhen-Kälte.

**Was das Kälte-Modell im Spiel bedeutet** (ausgerechnet mit den Startwerten, Start bei 100):

| Ort | Kälte pro s | Steife Finger (< 40) | Erfrierung (< 15) |
|---|---|---|---|
| 2000 m, Nacht | 0.3 | nach 200 s | nach 283 s (4.7 min) |
| 2000 m, Nacht, nass, Schatten (untere Wand ist „feucht“) | 0.8 | nach 75 s | nach 106 s |
| 2950 m Gletscherterrasse, Tag, Sonne | 0 | nie | nie |
| 2950 m, Tag, Schatten | 0.44 | nach 135 s | nach 192 s |
| 4350 m Gipfel, Tag, kein Wind | 1.0 | nach 60 s | nach 85 s |
| 4000 m Sturmzone: Sturm, Nacht, voller Wind | 2.01 | nach 30 s | nach 42 s |
| gleich, mit Jacke | 1.21 | nach 50 s | nach 71 s |
| gleich, Expedition, ohne Jacke | 2.61 | nach 23 s | nach 33 s |

Eine Thermoskanne (3 Portionen à 30) reicht in der Sturmzone ohne Jacke für etwa 45 s.

**D Textliste für Unreal**

18. **UTF-8 mit BOM:** `Strings_DE_Unreal.csv` beginnt mit einem BOM, damit Unreal und Excel die Umlaute sicher als
    UTF-8 lesen. Zeilenende `\n`. Wenn Unreal die Datei ohne BOM will: `kWriteUtf8Bom = false` in
    `UnrealStrings.h`, dann `make_unreal_strings.sh` neu laufen lassen.
19. Felder kommen nur in Anführungszeichen, wenn nötig (Komma oder `"` im Text), genau wie in `Strings_DE.csv`.
20. **Backslash ist verboten** in Key und Deutsch. Ich vermute, dass Unreal beim Import `\n` usw. als Steuerzeichen
    liest. Sicher weiss ich es nicht, heute kommt kein Backslash vor. Das Programm meldet ihn als Fehler.
21. Bei einem Fehler in `Strings_DE.csv` schreibt das Programm nichts (die alte Datei bleibt) und nennt die Zeile.
    Nach einer Änderung an `Strings_DE.csv` meldet `run_tests.sh` einen Fehler, bis man die Datei neu erzeugt.

## 4. Offene Fragen

1. **Bohrhaken auf Normal:** Der Prompt sagt unter „Systeme (Kurzfassung)“: „kompakter Fels braucht Bohrhaken
   (laut, lockt Gegner)“, und Schritt 9.1: „Wahrnehmung (Sicht, Lärm z.B. vom Bohrhaken)“, beides ohne
   Einschränkung auf eine Stufe. Laut Übergabe und CSV lockt Lärm aber nur auf Expedition (`LaermLocktGegner`),
   und `NoiseAttractsEnemy` gibt auf Normal immer `false`. Gibt es eine Grund-Wahrnehmung von Lärm auf allen
   Stufen (z.B. Bohrhaken, Schüsse), und Expedition fügt nur Hammerschläge und Voice-Chat dazu? Dann bräuchte
   es zwei Werte statt eines Schalters.
2. **„Stürme öfter und länger“** (Prompt, „Weitere Entscheidungen“, Schwierigkeitsstufen): `SturmHaeufigkeit`
   deckt „öfter“ ab. Für „länger“ gibt es keine Spalte. Soll ich `SturmDauer` ergänzen?
3. **Sonne wärmt nicht:** Der Prompt zählt die Sonne zu „Wärmen“. Im Modell senkt sie nur die Kälte um 0.3,
   wärmt aber nie. Wer z.B. ausgekühlt auf der Gletscherterrasse in der Sonne steht (Kälte 0), bleibt auf
   derselben Körperwärme, bis zu einem Feuer, einer Biwakschachtel oder Tee. Soll man sich bei Kälte 0
   (oder in der Sonne) langsam erholen, z.B. +1/s?
4. **Kälte unter den Wolken:** Laut `Berg_Plan.md` spielt Kälte unter den Wolken „kaum eine Rolle“. Nacht (+0.3),
   Schatten und Nässe gelten im Modell aber in jeder Höhe. Nachts an der feuchten unteren Wand gibt es nach
   106 s Erfrierungen (Tabelle oben). Sollen Nacht, Schatten und Nässe erst ab der Wolkendecke zählen, oder mit der
   Höhe wachsen?
5. **Wirkung zwischen 40 und 60:** Die Tabelle nennt „ab 60: nichts“ und „unter 40: steife Finger“. Für 40 bis 60
   gibt es heute keine Wirkung. War dort etwas geplant (z.B. Zittern als Bild-Effekt, das du in Unreal machst)?
   Dann könnte `ColdEffects` eine Stufe (0 bis 3) mitliefern, an der du die Effekte festmachst.
6. **Sturmzone sehr schnell:** Sturm (+0.6) und voller Wind (+0.3) zählen beide. Mit Nacht gibt das auf 4000 m
   ohne Jacke Erfrierung nach 42 s. Gewollt? Sonst Sturm und Wind nicht addieren (Sturm schliesst Wind ein).
7. **Wärmere Jacke:** Der Prompt nennt unter „Herstellen im Lager“: „Flieger-Federn → wärmere Jacke“. Heute ist die Jacke ein Ja/Nein mit
   Faktor 0.6. Soll `ColdInputs` statt `bool jacket` einen Faktor bekommen (z.B. 1.0 / 0.6 / 0.45)?
8. **Tee gibt etwas Ausdauer** (Schritt 8.8): Wie viel? Gehört das in `DT_Ausdauer.csv`?
9. **Unreal-Import:** Ich konnte nicht prüfen, ob dein Unreal den BOM und die Anführungszeichen so frisst.
   Bitte einmal `Strings_DE_Unreal.csv` in eine String Table importieren und kurz melden, ob die Umlaute,
   „…“ und die Texte mit Komma richtig ankommen.
