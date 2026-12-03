# Rückmeldung an Gian: Übergabe 2 (Waffen, Inventar, Textliste)

## 0. Vorab: Branch und Merge

- **Der Merge aus Übergabe 1 ist noch nicht passiert.** `origin/ccr-6b5cba73-4t0icb` steht auf `d38c5c7`
  (nur die neue Übergabe-Datei), `Kollege/Seil_Haken/` fehlt dort. Aufgabe A braucht aber `CsvRows.h` von dort.
  Ich habe darum deinen Hauptbranch in meinen Branch gemergt (`6a2e66b`) und dort weitergearbeitet.
  Wenn du meinen Branch mergst, kommen Übergabe 1 und 2 zusammen.
- **Branch:** `claude/hopeful-clarke-pvqbc2`, nicht `kollege/aufgaben-2`. Aus dieser Sitzung kann ich nur auf
  diesen Branch pushen. Auf den Hauptbranch ist nichts gepusht.

## 1. Dateien und Commits

| Aufgabe | Commit | Dateien |
|---|---|---|
| A Waffen | `7bcab49` | `Kollege/Aufgaben_2/Waffen/WeaponLogic.h/.cpp`, `Waffen/Tests/WeaponLogicTest.cpp`, `Tests/WeaponTable.h`, `run_tests.sh`, `README.md` |
| B Inventar | `716551d` | `Kollege/Aufgaben_2/Inventar/InventoryLogic.h/.cpp`, `Inventar/Tests/InventoryLogicTest.cpp` |
| C Textliste | `076df8c` | `Vorbereitung/Texte/Strings_DE.csv`, `Kollege/Aufgaben_2/Texte/Tests/StringsCheck.cpp` |

Ausserhalb von `Kollege/Aufgaben_2/` und `Vorbereitung/Texte/` habe ich nichts geändert.
`CsvRows.h`/`.cpp` und `TestUtil.h` aus `Kollege/Seil_Haken/` werden nur mitbenutzt.

## 2. Tests

Alle Tests bestehen, mit g++ 13.3 und clang++ 18.1, ohne Warnungen (`-Wall -Wextra -pedantic`, zusätzlich
`-Wconversion -Wshadow` sowie AddressSanitizer und UBSan). Ausgabe von `Kollege/Aufgaben_2/run_tests.sh`:

```
WeaponLogic: 32 bestanden, 0 fehlgeschlagen
InventoryLogic: 27 bestanden, 0 fehlgeschlagen
Strings_DE: 9 bestanden, 0 fehlgeschlagen
Alle Tests bestanden.
```

- **Waffen:** alle 14 Fälle aus der Tabelle, dazu Randfälle. Pistole, Revolver und Gewehre kommen direkt aus
  `DT_Waffen.csv`, es ist also keine Zahl doppelt im Code. Ein Test prüft die CSV selbst: zweihändig genau dann,
  wenn `NurGesichertBenutzbar = true`.
- **Inventar:** alle 11 testbaren Fälle aus der Tabelle (Portaledge wie gewünscht weggelassen), dazu ein Test
  mit echten Waffen: Sturmgewehr und Gratwächter wiegen zusammen 10.3 kg (Faktor 1.092) und belegen 4 Plätze.
- **Textliste:** `StringsCheck` prüft Kopfzeile, 8 Spalten pro Zeile (fängt auch Umbrüche in Zellen ab),
  eindeutige Keys, `Deutsch` nie leer, `Englisch` überall leer, keine `[ ] * ( )` in `Deutsch`.
  Zusätzlich habe ich jedes „…“-Zitat aus `Story_Texte.md` mit der Liste abgeglichen (siehe 4).
- Die 80 Tests aus Übergabe 1 laufen nach dem Merge weiterhin.
- Nicht getestet: Visual Studio (MSVC), weil hier nicht vorhanden. Befehle im README.

## 3. Annahmen, bitte prüfen

**Waffen**
1. `WeaponSpec` ist ein zweiter Name für `WeaponRow` aus `CsvRows.h` (`using WeaponSpec = WeaponRow;`).
2. **Nur gesichert schiessen**, wenn `hands >= 2` **oder** `NurGesichertBenutzbar = true`. Heute ist beides
   bei denselben Waffen gesetzt, das Ergebnis ist also gleich wie mit der Regel aus der Übergabe. So zählt aber
   auch die CSV-Spalte, falls sie später einmal abweicht.
3. **Pistole lädt auch hängend nach.** Das passt überall zusammen: Prompt 5.2 („langsames Nachladen an der
   Wand“), CSV `NachladenNurGesichert = false` und Beschreibung „lässt sich an der Wand nachladen“.
   Das „langsam“ bildet die Logik nicht ab, siehe offene Frage 1.
4. **Revolver** lädt nur gesichert nach (Prompt 8.2 und CSV stimmen überein).
5. Ausdauer genau gleich den Schusskosten reicht zum Schiessen (`>=`). Das Scharfschützengewehr kostet laut
   CSV 0 pro Schuss und geht darum auch mit 0 Ausdauer.
6. Das Messer (Magazin 0) ist Nahkampf und nicht Teil von `CanFire`. Dort ist es immer `false`.

**Inventar**

7. Der Aufschlag ist linear: 10 kg ergibt 1.08, 20 kg ergibt 1.48.
8. Das Messer braucht keinen Platz, sein Gewicht (0.3 kg) zählt aber mit.
9. `maxSlots` wird nicht auf 4 bis 5 begrenzt, damit ein grösserer Rucksack später möglich bleibt.
   Negative Werte liefern `false` bzw. zählen als 0.

**Textliste**

10. **Eine Zeile pro Äusserung**, so wie in `Story_Texte.md` nummeriert (ein Funkspruch, eine Tagebuchseite,
    eine Voiceline), nicht pro einzelnem Satz. „Eine Zeile pro Satz“ habe ich als „kein Umbruch, jede Äusserung
    in eine eigene Zeile“ gelesen. Bricht Elias mitten im Funkspruch durch, bleibt es eine Zeile, und `Regie`
    sagt, ab welchem Wort. Siehe offene Frage 3.
11. **Wort kippt in der Mitte** (z.B. „wa– *[kippt]* –arm“): In `Deutsch` steht das ganze Wort („warm“), in `Regie`
    die Aufteilung („Elias „wa–“, Stimme „–arm““). Das betrifft 7 Zeilen.
12. **Sprecher:** Funksprüche, die kippen, haben `Elias` (jeder Funkspruch beginnt als Elias), `Stimmung` = `kippt`.
    Die „weiteren möglichen Drohungen“ aus Höhe 4 haben `Stimme`. Die falschen Funkstimmen haben `Team`, weil die
    Mitspieler sie einsprechen. **Neu:** `Basis Nord` für die fremde Stimme im Abspann.
13. **Stimmung:** neben deinen Werten (ruhig, verzweifelt, kippt, fremd, Gänsehaut) und `warm` aus dem Beispiel
    habe ich drei weitere gebraucht: `müde` (Notizen später, Intro), `unsicher` (erste Aussetzer ab Höhe 2),
    `aufgeregt` (Team im Intro, falsche Funkstimmen).
14. **Hoehe** nur, wo `Story_Texte.md` sie nennt (1 bis 5, Lager, Zufall, Gipfel). Leer bei Intro, Tagebuch,
    Notizen und Abspann (22 Zeilen). Die Fundorte aus Abschnitt 4b habe ich nicht in Stufen umgerechnet,
    weil die Funk-Höhen 1 bis 5 nicht an die Abschnitte im `Berg_Plan.md` gebunden sind.
15. **Tagebuch:** Das Datum steht in `Deutsch` („3. August 1986. Wetter gut, …“), weil es vorgelesen wird.
16. `[NEST]` steht in `Regie` als „NEST: der Tipp führt ins Nest“.

## 4. Textliste: Anzahl und Quellen

**84 Zeilen** (85 mit Kopfzeile).

| Quelle | Zeilen |
|---|---|
| 2. Intro | 4 |
| 3. Funksprüche Höhe 1 / 2 / 3 / 4 / 5 | 7 / 5 / 4 / 8 / 4 (Höhe 4 mit Variante und 3 Drohungen) |
| 3. Funksprüche in den Lagern | 4 |
| 3. Funksprüche zufällig (unten / Mitte / oben) | 2 / 1 / 2 |
| 4. Tagebuch Kälin | 10 |
| 5. Notizen Elias | 7 |
| 6. Gipfel: Ankunft | 5 |
| 6. Böse Stimme pro Stufe | 9 |
| 6. Voicelines (Elias kommt zu sich) | 5 |
| 6. Falsche Funkstimmen | 5 |
| 6. Flucht und Abspann | 2 |

Alle Quellen aus der Übergabe habe ich gefunden. Jedes „…“-Zitat aus den Abschnitten 2 bis 6 ist in der Liste.
Ausgenommen sind die 7 Stellen aus Annahme 11 und der Zettel aus dem Intro.

**Nicht als Zeile aufgenommen, weil kein gesprochener Text** (siehe offene Frage 4):
- Zufall unten: *(nur Atmen)*
- Zufall Mitte: *(Lachen, das als Elias beginnt und mitten drin tiefer wird)*
- Singen über Funk (Intro und Höhe 5, Nr. 3; steht bei `FUNK_H5_03` in `Regie`), Singen nachts am Grat

**Sichtbare Texte im Bild, nicht aufgenommen** (siehe offene Frage 5):
- Zettel im Intro: „ELIAS AMREIN – vermisst seit 14. Juli“
- Kragen von Beat Imhof: „B. Imhof“

## 5. Offene Fragen

1. **Pistole „langsames Nachladen an der Wand“:** Soll Nachladen hängend länger dauern als gesichert? Die CSV
   hat nur eine `Nachladezeit` (Pistole 1.8 s, die kürzeste aller Schusswaffen). Dann bräuchte es einen Faktor
   für hängendes Nachladen. Ich habe nichts erfunden.
2. **Sturmgewehr und Scharfschützengewehr:** In der CSV steht `NachladenNurGesichert = false`. Man kann sie also
   hängend nachladen, aber nicht abfeuern. Ist das so gewollt?
3. **Textliste pro Äusserung oder pro Satz?** Wenn du wirklich jeden Satz einzeln willst (z.B. für kürzere
   Untertitel), teile ich die Zeilen auf.
4. **Geräusche ohne Text** (Atmen, Lachen, Singen): Sollen sie eigene Zeilen für die Aufnahme-Liste bekommen?
   Dann bräuchte `Deutsch` einen Untertitel wie „[Atmen]“, was der Regel „keine Regie in Deutsch“ widerspricht.
5. **Sichtbare Texte** (Zettel, Kragen, später die Wegweiser aus `Berg_Plan.md`): Auch in die Textliste,
   damit sie für Englisch nicht vergessen gehen?
6. **Inventar 4 oder 5 Plätze:** Wann hat man welche Zahl? Mit 4 Plätzen füllen Sturmgewehr und
   Scharfschützengewehr zusammen schon das ganze Inventar, für Energieriegel, Kreide oder Verband bleibt dann nichts.

**Hinweis für den Import in Unreal:** Der String-Table-Import erwartet die Spalten `Key` und `SourceString`.
Vor dem Import also `Deutsch` in `SourceString` umbenennen oder eine Kopie mit dieser Spalte anlegen.
Die übrigen Spalten sollten als Metadaten durchgehen, das bitte beim ersten Import prüfen.
