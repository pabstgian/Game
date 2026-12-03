# Rückmeldung an Gian: Übergabe 4 (Korrekturen, Abnutzung, Herstellen, Weitergeben)

## 0. Vorab: Branch

- **Branch:** `claude/hopeful-clarke-pvqbc2`, wie bisher. Aus dieser Sitzung kann ich nur auf diesen Branch
  pushen. Auf den Hauptbranch ist nichts gepusht.
- `origin/ccr-6b5cba73-4t0icb` (bis `1ec5f5e`, Übergabe 4) ist gemergt (Fast-Forward). Darauf liegen nur die
  4 Commits unten plus diese Rückmeldung. Ein Merge geht ohne Konflikte.

## 1. Dateien und Commits

| Aufgabe | Commit | Dateien |
|---|---|---|
| A Korrekturen | `7f40f33` | `Vorbereitung/Werte/DT_Schwierigkeit.csv`, `DT_Ausdauer.csv`, `Werte/README.md`, `Kollege/Seil_Haken/CsvRows.h/.cpp`, `Seil_Haken/Tests/CsvRowsTest.cpp`, `Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h/.cpp` und Test, `Aufgaben_3/Kaelte/ColdLogic.h/.cpp` und Test, `Aufgaben_3/Tests/ValueTables.h`, `Aufgaben_3/README.md` |
| B Abnutzung | `9d6d85d` | `Vorbereitung/Werte/DT_Abnutzung.csv`, `CsvRows.h/.cpp` (`WearRow`), `Kollege/Aufgaben_4/Abnutzung/WearLogic.h/.cpp` und Test, `Aufgaben_4/Tests/Tables.h`, `run_tests.sh`, `README.md`, `.gitignore` |
| C Herstellen | `9e59bf5` | `Vorbereitung/Werte/DT_Rezepte.csv`, `CsvRows.h/.cpp` (`RecipeRow`), `Kollege/Aufgaben_4/Herstellen/CraftingLogic.h/.cpp` und Test |
| D Weitergeben | `e74baaa` | `Kollege/Aufgaben_4/Weitergeben/TransferLogic.h/.cpp` und Test |

Jeder Commit baut für sich und alle Tests bestehen darin (B habe ich extra ohne die Rezept-Teile geprüft).

## 2. Tests

Alle Tests bestehen, mit g++ 13.3 und clang++ 18.1, ohne Warnungen (`-Wall -Wextra -pedantic`, zusätzlich
`-Wconversion -Wshadow` sowie AddressSanitizer und UBSan mit g++). Ausgabe von `Kollege/Aufgaben_4/run_tests.sh`:

```
---- wear_test ----
WearLogic: 35 bestanden, 0 fehlgeschlagen
---- crafting_test ----
CraftingLogic: 28 bestanden, 0 fehlgeschlagen
---- transfer_test ----
TransferLogic: 22 bestanden, 0 fehlgeschlagen
Alle Tests bestanden.
```

Alle Ordner zusammen: **417 Tests** (vorher 295).

| Ordner | Tests |
|---|---|
| `Seil_Haken` | 81 (RopeLogic 22, PitonLogic 28, CsvRows 31) |
| `Aufgaben_2` | 76 (WeaponLogic 40, InventoryLogic 27, Strings_DE 9) |
| `Aufgaben_3` | 175 (DifficultyLogic 57, VoiceLogic 22, ColdLogic 66, UnrealStrings 30) |
| `Aufgaben_4` | 85 (WearLogic 35, CraftingLogic 28, TransferLogic 22) |

- **A:** alle Kontrollwerte aus der Übergabe (Lärm, Kälte, Stufen), dazu die Kontrolle aus A6 (Erfrierung
  zwischen 99 und 100 s, mit Jacke zwischen 165 und 166 s), Sonne am Gipfel, Sonne mit Biwakschachtel,
  Grenzen der Stufen, Sturmdauer pro Stufe, Tee-Zeile.
- **B:** alle 11 Fälle aus der Tabelle mit den Werten aus `DT_Abnutzung.csv`. Dazu: „Fertig wenn“ aus dem Prompt
  (stumpfes Steigeisen rutscht, nach dem Schleifen im Lager nicht mehr), Waffe klemmt nach 401 Schuss und nach 399
  noch nicht, Grenzen, NaN. Ein Test prüft, dass `WirkungAb` der Waffe gleich `kJamThreshold` (0.8) ist.
- **C:** alle 8 Fälle aus der Tabelle mit den Rezepten aus `DT_Rezepte.csv`. Dazu: zwei fehlende Zutaten im Text,
  ausserhalb des Lagers, mehr als genug, andere Items bleiben, vorhandene Haken zählen dazu, CSV-Prüfungen.
- **D:** alle 9 Fälle aus der Tabelle. Dazu: knapp über 10 m, alle Faktoren zusammen, Chance fällt mit der
  Entfernung, Zusammenspiel mit `Roll`.
- Nicht getestet: Visual Studio (MSVC), hier nicht vorhanden. Befehle im README.

## 3. Aufgabe A: nachgerechnet und angepasste Tests

**Deine Kontrollwerte rechne ich genau gleich:**

| Test | Genau | Deine Angabe |
|---|---|---|
| 2000 m, Nacht | 0.075 | 0.075 |
| 2650 m, Nacht | 0.081081 + 0.1875 = 0.268581 | 0.27 |
| 3000 m, Nacht | 0.270270 + 0.3 = 0.570270 | 0.57 |
| 4350 m, Sturm, voller Wind | 1.6 | 1.6 |
| 4350 m, Sturm, 10 s: ohne / normale Jacke / Federjacke | 92 / 95.2 / 96.4 | gleich |
| Sonne, Kälte 0, Start 50, 5 s / mit Lagerfeuer 2 s | 60 / 70 | gleich |
| Stufen 70 / 50 / 30 mit Handschuhen / 30 / 10 mit Handschuhen | 0 / 1 / 1 / 2 / 3 | gleich |
| A6: 4000 m, Sturm, Nacht, Normal: Kälte 1.7108, Auskühlen 0.855/s | Erfrierung nach 99.4 s | etwa 99 s |
| gleich, normale Jacke (0.513/s) | 165.6 s | etwa 166 s |

Zum Vergleich: mit Federjacke 220.8 s, auf Expedition ohne Jacke 76.4 s.

**Alte Tests, die ich ändern musste:**

| Test | Vorher | Jetzt | Warum |
|---|---|---|---|
| CsvRows: Zeilen in `DT_Ausdauer.csv` | 14 | 15 | neue Zeile Tee (A8) |
| Schwierigkeit: CSV, Expedition „Lärm lockt Gegner“ | `LaermLocktGegner` | `LaermHammerStimme` | Spalte ersetzt (A1) |
| Schwierigkeit: CSV, „Normal überall 1.0 und kein Lärm-Locken“ | ohne Lärm | „Normal überall 1.0“ | Bohrhaken und Schüsse locken jetzt auch auf Normal (A1) |
| Schwierigkeit: Lärm 1.0 in 30 m, Expedition | ohne Quelle | Hammer | Funktion braucht die Quelle (A1) |
| Schwierigkeit: Lärm 0.5 in 30 m, Expedition | ohne Quelle | Schuss | dasselbe |
| Schwierigkeit: Lärm 1.0 in 10 m, Normal → false | ohne Quelle | ersetzt durch deinen Fall Hammer | dasselbe |
| Schwierigkeit: „Einsteiger: Lärm lockt nie“ | true | ersetzt durch Test aller 4 Quellen × 3 Stufen | stimmt nicht mehr (A1) |
| Schwierigkeit: Grenze 20 m, Lautstärke 0, über 1, NaN | ohne Quelle | mit Quelle Schuss | Funktion braucht die Quelle |
| Kälte: 2000 m, Nacht | 0.3 | 0.075 | unter den Wolken 25 % (A4) |
| Kälte: 4350 m, Sturm, 10 s, ohne / mit Jacke | 84 / 90.4 | 92 / 95.2 | halbes Grund-Auskühlen (A6) |
| Kälte: gleich, Expedition | 79.2 | 89.6 | dasselbe |
| Kälte: 100 Schritte zu 0.1 s | 84 | 92 | dasselbe |
| Kälte: Gipfel, Nacht, voller Wind, Sturm, Schatten, nass | 2.7 | 2.4 | Sturm enthält den Wind (A6) |
| Kälte: „Kälte 0: Wärme bleibt gleich“ | allgemein | „Kälte 0 ohne Sonne“ | Sonne wärmt jetzt (A3) |
| Kälte: alle Fälle mit Jacke | `jacket = true` | `jacketFactor = kDownJacket` | Faktor statt Ja/Nein (A7) |

Alle übrigen alten Tests laufen unverändert.

## 4. Annahmen, bitte prüfen

**A Korrekturen**

1. **Sonne wärmt nur bei Kälte genau 0** (nach Abzug der Sonne). Am Gipfel in der Sonne (Kälte 0.7) kühlt man
   weiter aus, nur langsamer.
2. **Wärmequellen:** Lagerfeuer vor Biwakschachtel vor Sonne. Feuer und Biwakschachtel wärmen wie bisher bei
   jeder Kälte, die Sonne nur bei Kälte 0.
3. **Unter den Wolken** werden nur Nacht, Schatten und Nässe abgeschwächt. Die Sonne zieht überall die vollen 0.3 ab,
   Wind und Sturm zählen überall voll (wie in A4 beschrieben). Die Übergangszone nutzt die Wolkendecke aus
   `Berg_Plan.md` (2500 bis 2800 m).
4. **`ColdInputs` hat jetzt Standardwerte** (ohne Jacke, Tag, windstill). Sonst wäre bei `ColdInputs{}` der
   Jacken-Faktor 0, also gar kein Auskühlen. Ein negativer Jacken-Faktor zählt als 0, wie die anderen Faktoren.
5. **`GetColdEffects` begrenzt die Wärme auf 0..100**, NaN zählt als 0 (Stufe 3), wie schon in `WarmthAfter`.
   Für gültige Werte ändert sich nichts.
6. **Tee-Text ohne Umlaut:** „Gibt einmalig 15 Ausdauer zurueck“ statt „zurück“. Alle CSV-Dateien in
   `Vorbereitung/Werte/` sind reines ASCII (z.B. „Waehrend“, „Rueckstoss“). Dasselbe in `DT_Rezepte.csv`:
   „Waermer“, „haelt“, „laenger“. Wenn Unreal Umlaute sicher verträgt, ändere ich das gern.
7. **Spalten-Reihenfolge:** `SturmDauer` steht nach `SturmHaeufigkeit`, die zwei Lärm-Spalten am Ende. Für den
   Parser und den Unreal-Import ist die Reihenfolge egal.
8. Eine unbekannte `NoiseSource` (ungültiger Wert) lockt nie.

**B Abnutzung**

9. **Waffe:** Ich nehme `IsJammed(wear, Waffe.WirkungAb)` aus `WeaponLogic`, nichts Neues. `WirkungMax` der
   Waffe (1.0) wird darum nicht verwendet. Siehe Frage 1.
10. **Was das im Spiel heisst** (mit den Startwerten, ab neu):
    - Steigeisen: nach 250 Tritten auf Eis beginnt das Rutschen, nach 500 Tritten sind es 15 %.
    - Messer: nach 100 Schnitten 3-mal so langsam.
    - Seil: nach 12 harten Stürzen beginnt die Reiss-Chance, nach 20 harten Stürzen sind es 50 %.
    - Waffe: klemmt nach etwa 400 Schuss.
11. **`KnifeCutTimeFactor` ist ein Faktor.** Eine Grund-Kapp-Zeit gibt es im Code noch nicht, die setzt du in Unreal.
12. **Was ein „harter Sturz“ ist**, entscheidest du in Unreal. Die Logik zählt nur, wie viele es waren.
13. `Repair` ausserhalb des Lagers begrenzt ungültige Werte auf 0..1, sonst bleibt alles gleich.
14. `Roll` verlangt `random01 < chance`. `random01` sollte also von 0 bis unter 1 gehen (wie `FMath::FRand()`).
    Chance 0 trifft nie.

**C Herstellen**

15. **Reihenfolge der Gründe:** Ausserhalb des Lagers steht immer „Nur im Lager“, auch wenn Zutaten fehlen.
    Die fehlenden Zutaten sind trotzdem in `ingredients` markiert (`enough = false`).
16. **Zwei fehlende Zutaten:** „Es fehlen 4 Flieger-Federn und 1 Daunenjacke“. „Es fehlen 1 …“ genau wie in der
    Übergabe, auch bei 1.
17. **Zusätzlich `FormatIngredient`:** liefert „Flieger-Federn 3/4“, damit du im Menü nichts zusammensetzen musst.
18. Items, die beim Herstellen auf 0 fallen, werden aus `inventory` entfernt. `CountOf` gibt für fehlende Items 0.
19. **`Craft` prüft keinen Platz und kein Gewicht.** Siehe Frage 4.
20. Falls ein Rezept einmal zweimal dieselbe Zutat hätte, prüft `Craft` den Gesamtbedarf. Heute kommt das nicht
    vor, ein CSV-Test prüft es.

**D Weitergeben**

21. `senderSecured` heisst „gesichert **oder** auf einem Vorsprung“. Das setzt das Spiel zusammen.
22. Genau 10 m: Chance 0.30. Erst darüber 0 (das Item fällt).
23. Nach unten und auf gleicher Höhe werfen: Faktor 1.0. Nur „Fänger höher als Werfer“ gibt × 0.8.
24. Am Seil gibt es keine Höchstdistanz in der Logik. Das Seil selbst begrenzt den Abstand.
25. Ob der **Werfer** hängt, spielt keine Rolle (steht nicht in der Übergabe). Siehe Frage 5.

## 5. Offene Fragen

1. **Waffe klemmt immer oder manchmal?** `DT_Abnutzung.csv` hat für die Waffe `WirkungMax = 1.0`, als ob es wie bei
   den anderen eine Chance wäre (0 % bei 0.8, 100 % bei 1.0, pro Schuss). `IsJammed` klemmt ab 0.8 aber immer.
   Der Prompt sagt „Ladehemmungen“, das klingt eher nach „manchmal“. Soll ich `WeaponJamChance` ergänzen
   (gleiches Muster wie `RopeBreakChance`), oder bleibt `IsJammed` und `WirkungMax` fällt weg?
2. **Tee auf Expedition:** Als Erholung gerechnet (`ScaledStaminaRecovery`) gibt Tee auf Expedition nur 12 statt 15.
   Soll das so sein, oder gibt ein Item immer gleich viel?
3. **Wirkung der hergestellten Sachen:** Für die Federjacke ist es klar (`kFeatherJacket = 0.45`).
   Für die anderen drei gibt es noch keine Zahlen:
   - „Bessere Steigeisen“ (weniger Rutschen? langsamere Abnutzung? eigene Zeile in `DT_Abnutzung.csv`?)
   - Seilschutz
   - Steinschlagschutz

   Soll ich dafür Spalten oder eine Tabelle vorbereiten?
4. **Platz und Gewicht beim Herstellen:** Wohin kommt das Ergebnis, in den Rucksack (4 bis 5 Plätze) oder in die
   Lager-Kiste? Gewicht und Plätze der Kreaturen-Teile sind noch nirgends festgelegt (Übergabe, „Bekannte Lücken“).
   Eine Tabelle `DT_Items.csv` mit Gewicht und Plätzen pro Item würde Inventar und Herstellen verbinden.
5. **Werfen aus dem Hängen:** Darf man hängend (eine Hand frei) werfen? Und wird ein Wurf aus dem Hängen
   ungenauer?
6. **Row Name mit Leerzeichen:** „Bessere Steigeisen“ ist ein Row Name mit Leerzeichen. Ich bin nicht sicher,
   ob Unreal das beim DataTable-Import so übernimmt. Falls nicht: `Name` auf `BessereSteigeisen` ändern,
   `Ergebnis` kann bleiben.
