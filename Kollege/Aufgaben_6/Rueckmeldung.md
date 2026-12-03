# Rückmeldung an Gian: Übergabe 6

## 0. Vorab: Branch

- **Branch:** `claude/hopeful-clarke-pvqbc2`, wie bisher. Auf den Hauptbranch ist nichts gepusht.
- `origin/ccr-6b5cba73-4t0icb` ist gemergt, zuerst vor der Arbeit (`b8c0b9c`, mit der Übergabe 6), am Schluss
  nochmals (`70b35f3`, bis `6741661`). Beide Merges gingen ohne Konflikte.
- **Alle Teile A bis G sind fertig.** Danach habe ich jeden Teil von einem unabhängigen Prüfer durchsehen lassen und
  die Befunde in einem eigenen Commit pro Teil korrigiert (Tabelle unten).
- **Nicht angefasst:** `Kollege/Aufgaben_5/`, `Kollege/Claude_1/` (gibt es im Repo noch nicht),
  `Vorbereitung/Texte/Strings_DE.csv`. Nichts aus Übergabe 6 bindet etwas aus `Aufgaben_5` ein.
- **Keine bestehende Schnittstelle gebrochen:** nichts umbenannt, nichts verschoben, kein Namensraum. In
  `Kollege/Seil_Haken/CsvRows.h/.cpp` sind `FindRow`, `CrateRow`, `ParseFindRow`, `ParseCrateRow` und die neuen
  Spaltennamen nur **dazugekommen**. Wo ich von deinen Vorschlägen abweiche, steht es unter 3 (Annahmen 9, 11, 19,
  25, 34, 36 und 46): meist neue Parameter mit Standardwert, dazu `PutIntoCrate` mit `bool` und `LandGlider` mit
  Pflichtparameter.

## 1. Dateien und Commits

| Teil | Commit | Dateien |
|---|---|---|
| A Tageszeit | `b67d602` | `Aufgaben_6/Tageszeit/DayTimeLogic.h/.cpp` und Test, `Aufgaben_6/run_tests.sh`, `.gitignore` |
| B Naturgefahren | `9c63bfd` | `Aufgaben_6/Naturgefahren/NaturalHazardLogic.h/.cpp` und Test |
| C Funde | `e48846f` | `Vorbereitung/Werte/DT_Funde.csv` (neu), `Werte/README.md`, `Kollege/Seil_Haken/CsvRows.h/.cpp` (`FindRow`), `Aufgaben_6/Funde/FindLogic.h/.cpp` und Test, `Aufgaben_6/Tests/Tables.h` |
| D Lager | `8fdcb09` | `Vorbereitung/Werte/DT_Lagerkiste.csv` (neu), `Werte/README.md`, `CsvRows.h/.cpp` (`CrateRow`), `Aufgaben_6/Lager/CampLogic.h/.cpp` und Test, `Tests/Tables.h` |
| E Gleitschirm | `492df69` | `Aufgaben_6/Gleitschirm/GliderLogic.h/.cpp` und Test |
| F Seil-Reihenfolge | `497e39b` | `Aufgaben_6/Seilreihenfolge/RopeOrderLogic.h/.cpp` und Test |
| G Abspann | `7c0f71d` | `Aufgaben_6/Abspann/CreditsLogic.h/.cpp` und Test, `Aufgaben_6/README.md` |
| (README) | `643fe3d` | `Aufgaben_6/README.md`: `LandGlider` mit Abnutzung aufrufen |
| A nach Prüfung | `60896e5` | `DayTimeLogic.h` (Doku zur Uhr in Unreal), 3 neue Tests |
| B nach Prüfung | `7543c7c` | `NaturalHazardLogic.h/.cpp`: Schutz-Faktor als Parameter, `kClingCostPerSec` aus `RopeLogic.h`, neue Tests |
| C nach Prüfung | `47ed076` | `FindLogic.h` (Beute nur verteilen, wenn `MarkFindOpened` true liefert), 2 neue Tests |
| D nach Prüfung | `379183c` | `CampLogic.h` (Doku: Rast, Haken-Grenze, Wärme), Includes im Test |
| E nach Prüfung | `1c9c4ca` | `GliderLogic.h/.cpp`: Wind und Höhe unendlich, Abnutzung NaN, `LandGlider` mit Abnutzung, neue Tests |
| F nach Prüfung | `b45fdf7` | `RopeOrderLogic.h` (fester Wert -1), Test mit 40 gleich hohen Spielern |
| G nach Prüfung | `d5b6b37` | `CreditsLogic.h` (Doku), Tests für Gleichstand und unendliche Zeiten |
| (README) | `53118bc` | `Aufgaben_6/README.md`: Einbau-Hinweise nach der Prüfung |
| (Rückmeldung) | (dieser) | `Aufgaben_6/Rueckmeldung.md` |

Jeder Commit baut für sich, und in jedem bestehen alle Tests aller Ordner. Das habe ich in einem eigenen
Arbeitsordner Commit für Commit geprüft.

## 2. Tests

Alle Tests bestehen mit g++ 13.3 und clang++ 18.1, ohne Warnungen (`-Wall -Wextra -pedantic`). Zusätzlich habe ich
mit `-Wconversion -Wshadow -Werror` gebaut und unter g++ mit AddressSanitizer und UBSan laufen lassen. Ausgabe von
`Kollege/Aufgaben_6/run_tests.sh`:

```
---- daytime_test ----
DayTimeLogic: 68 bestanden, 0 fehlgeschlagen
---- natural_hazard_test ----
NaturalHazardLogic: 67 bestanden, 0 fehlgeschlagen
---- find_test ----
FindLogic: 54 bestanden, 0 fehlgeschlagen
---- camp_test ----
CampLogic: 66 bestanden, 0 fehlgeschlagen
---- glider_test ----
GliderLogic: 64 bestanden, 0 fehlgeschlagen
---- rope_order_test ----
RopeOrderLogic: 50 bestanden, 0 fehlgeschlagen
---- credits_test ----
         Hinweis: ABSPANN_TITEL fehlt noch in Strings_DE.csv (legt Gian später an, kein Fehler).
CreditsLogic: 50 bestanden, 0 fehlgeschlagen
Alle Tests bestanden.
```

Alle Ordner zusammen: **1216 Tests** (vorher 797).

| Ordner | Tests |
|---|---|
| `Seil_Haken` | 98 (unverändert) |
| `Aufgaben_2` | 76 (unverändert) |
| `Aufgaben_3` | 175 (unverändert) |
| `Aufgaben_4` | 104 (unverändert) |
| `Aufgaben_5` | 344 (unverändert) |
| `Aufgaben_6` | 419 (siehe oben) |

**Alle Testfälle aus deiner Übergabe sind drin** und mit „(Übergabe)“ markiert (69 Checks). Dazu kommen Grenzen,
NaN, unendlich, negative Werte und ganze Abläufe. Die Tests lesen die echten Tabellen:

- **B:** Faktor `BruechigerFels` aus `DT_Schwierigkeit.csv` (Expedition 4.5 %), Schutz-Faktor 0.5 von
  `Steinschlagschutz` aus `DT_Items.csv`, `Festkrallen` 16.7 aus `DT_Ausdauer.csv`, echte Haken mit `NewPiton`,
  `PitonHoldsFall` und `ApplyFall`.
- **C:** alle 10 Zeilen von `DT_Funde.csv`. Alle Inhalte stehen in `DT_Items.csv` oder `DT_Waffen.csv`. Alle TextKeys
  stehen in `Strings_DE.csv`. Kaputt-Abnutzung aus `DT_Abnutzung.csv` (Steigeisen 0.9). Riskant sind genau F03, F04,
  F07 und F10. Der Parser wird auch mit fehlender Spalte und falscher Feldzahl geprüft.
- **D:** alle Zeilen von `DT_Lagerkiste.csv` auf allen drei Stufen von `DT_Schwierigkeit.csv`. Alle Kisten-Inhalte
  sind Item-Namen aus `DT_Items.csv`.
- **G:** `ABSPANN_01` steht in `Strings_DE.csv`. Für `ABSPANN_TITEL` gibt der Test nur einen Hinweis aus (Frage 54).
- **Zusammen gebaut:** Alle 28 Header aller Ordner bauen zusammen in einer Datei, und alle Logik-Dateien lassen sich
  zusammen linken (g++ und clang). Es gibt also keine doppelten Namen über die Ordner hinweg (siehe aber Frage 55).
- **Nicht getestet:** Visual Studio (MSVC) ist hier nicht vorhanden. Die Befehle stehen im README.

## 3. Annahmen, bitte prüfen

**A Tageszeit**

1. **Kaputte Uhrzeit:** NaN und ±unendlich gelten überall als 00:00, also Sonne −10°, Nacht, nicht sichtbar. Jede
   Funktion, die eine Uhrzeit nimmt, normiert sie zuerst (`NormalizeHours`: 25 → 1, −1 → 23).
2. **Dauern werden nicht normiert:** `AdvanceTime` mit negativen, 0, NaN oder unendlichen Sekunden lässt die Uhr
   stehen. Sie läuft nie rückwärts.
3. **Sonnenhöhe:** Ich rechne `40 × sin(π × (7 − |t − 13|) / 14)`. Das ist mathematisch deine Formel, aber so ist die
   Sonne um 06:00 und 20:00 genau 0° und der Bogen genau symmetrisch um 13:00. `SunVisible` verlangt mehr als 0°:
   Um genau 06:00 und 20:00 ist die Sonne nicht sichtbar, um 06:01 (0.15°) schon.
4. **Rasten:** `CanSkipToMorning(atCamp, alive)` prüft keine Uhrzeit. Fehlt für einen Lebenden der Eintrag, gilt er
   als nicht im Lager. Lebt niemand: kein Rasten. Wer um genau 06:00 rastet, überspringt 24 h.
5. **Uhr in Unreal:** Bitte die Uhr nicht in jedem Bild mit `AdvanceTime(t, DeltaTime)` weiterrechnen, sonst
   summiert sich die Rundung (über einen Spieltag bei 240 Bildern pro Sekunde etwa 11 Spielminuten). Besser: Uhr
   stellen (Start, Rast, Gipfel), die Sekunden seitdem als `double` zählen (z.B. `GetWorld()->GetTimeSeconds()`
   minus Zeitpunkt des Stellens) und jedes Bild `AdvanceTime(gestellteUhrzeit, sekundenSeitdem)` rechnen. Dann
   ist die Uhr über einen Tag weniger als 0.001 Spielminuten daneben. Dass `GetTimeSeconds()` in UE5 `double` ist und in
   der Pause stehen bleibt, habe ich angenommen.
6. **Dazu gebaut:** `NormalizeHours`, `HoursUntilMorning` und `SkipEndsNextDay` (für einen Tageszähler) und
   `GameHoursToRealSeconds`.
7. **Kälte:** Für `ColdInputs` schlage ich vor: `night = PhaseAt(t) == DayPhase::Night` und
   `inSun = SunVisible(t, sturm) && !schatten`. Das steht nur als Vorschlag im Header (Frage 21).

**B Naturgefahren**

8. **Würfeln:** `zufall < Chance`, wie `Roll`. Chance 0 trifft nie, Chance 1 immer, auch bei `zufall` 1.0 oder NaN.
   Eine Eisschraube in festem Eis hält also immer.
9. **Steinschlag-Schutz aus der Tabelle:** `RockfallDamage(schutz, deckung, faktor = 0.5)` hat einen dritten
   Parameter mit Standardwert. Dort bitte `Wert` der Zeile `Steinschlagschutz` aus `DT_Items.csv` übergeben, damit
   eine Änderung in der CSV wirkt. Der Faktor wird auf 0 bis 1 begrenzt, NaN zählt als 0.5.
10. **Lawine:** wird einmal für die ganzen 4 s entschieden. Festkrallen kostet 16.7 × 4 = 66.8 Ausdauer, mit
    0.001 Toleranz (66.7995 hält, 66.79 nicht). Wer mitgerissen wird, hat danach 0 Ausdauer. Wie lange er sich
    vorher noch hält, sagt `AvalancheClingSeconds` (für die Animation). Die 16.7 kommen aus `kClingCostPerSec` in
    `Seil_Haken/RopeLogic.h`, damit Festkrallen und Lawine dieselbe Zahl haben. Der Header bindet dafür
    `RopeLogic.h` ein, `RopeLogic.cpp` muss nicht mitgebaut werden.
11. **Schwierigkeit beim Festkrallen:** nicht angewendet. Der Parameter `clingCostPerSec` lässt sie aber zu, z.B.
    `ScaledStaminaCost(kClingCostPerSec, d)` (Frage 23).
12. **Gesichert** heisst: eingehängt an einem Haken, für den `PitonHoldsFall` gilt. `AvalanchePiton` ist ein
    `ApplyFall`. Wie beim normalen Sturz fängt auch der letzte Sturz noch: Ein Haken mit 1 Rest-Sturz hält die
    Lawine und ist danach gerissen. Auf brüchigem Fels kostet so jede Lawine einen Haken.
13. **Deckung bei der Lawine:** Dafür gibt es keinen eigenen Parameter. In Deckung übergibt das Spiel
    `secured = true` und ruft kein `AvalanchePiton` auf (Frage 24).
14. **Eisschraube:** Die Chance (50 % bzw. 100 %) gilt zusätzlich zur Haltbarkeit des Hakens (`PitonHoldsFall`).
15. **Nicht skaliert:** Der Steinschlag-Schaden ist auf allen Stufen und bei jeder Spielerzahl gleich. Die Chance
    beim brüchigen Fels wird bei 1 begrenzt (ab Faktor 34).
16. **Wie oft gewürfelt wird:** Beben einmal pro Spieler und Beben (nicht pro Sekunde). Brüchiger Fels einmal pro
    Griff in einer Zone mit brüchigem Fels.
17. **15 m mitgerissen** sind freier Fall: Schaden mit `ImpactDamage` aus Übergabe 5, ohne Schirm (15 − 4) × 5 = 55.
    Notfallschirm oder Gleitschirm können aufgehen. Hängt der Spieler am Seil eines Kameraden, gilt stattdessen
    die Sturz-Logik am Seil. Beim Abrutschen im Beben gibt die Logik keine Fallhöhe vor.

**C Funde**

18. **Leerer Name:** ein Fund ohne Namen ist ungültig. Er gibt nichts und lässt sich nicht merken. Sonst könnte man
    ihn beliebig oft plündern.
19. **Kaputt:** Jedes Item mit einer Zeile in `DT_Abnutzung.csv` bekommt `KaputterFundStart` (Steigeisen 0.9) und
    `broken = true`. Items ohne Zeile (Altmetall, Funkgerät, Daunenjacke) sind normal. Waffen nehmen ihre eigene
    Zeile, sonst die Zeile `Waffe`. Dafür gibt es den Parameter `weaponNames` (Standard: leer).
20. **Namen** werden genau verglichen (Gross-/Kleinschreibung, Leerzeichen). Steht dasselbe Item in zwei Spalten,
    kommen zwei Einträge zurück, nicht zusammengezählt.
21. **Einmal pro Team:** `OpenFind` ändert die Liste nicht. Pro Team gibt es **eine** Liste auf dem Server. Die Beute
    bitte nur verteilen, wenn `MarkFindOpened` true liefert. Dann bekommt das Team sie genau einmal, auch wenn zwei
    Spieler gleichzeitig öffnen (getestet).
22. **Text-Key:** kommt beim ersten Öffnen immer mit, auch wenn er leer ist (F03, F07, F10). Beim zweiten Mal ist er
    leer.
23. **Höhen:** Der Test prüft, dass alle Funde zwischen 1600 und 4350 m liegen und nach oben sortiert sind.

**D Lager**

24. **Spielerzahl:** Die Kiste wird nicht an die Spielerzahl angepasst, wie in der Übergabe (noch nicht entschieden,
    Frage 35).
25. **`PutIntoCrate` gibt `bool` zurück** statt `void` wie in deinem Vorschlag. So weiss der Aufrufer, ob es geklappt
    hat. Aufrufe ohne Auswertung bleiben gültig.
26. **Haken-Grenze beim Nehmen:** Wer danach mehr als 8 Haken hätte (`kMaxPitonsPerPerson`), kann nicht nehmen:
    6 + 2 geht, 6 + 3 nicht. Die Übergabe nennt dort keine Grenze, `DT_Items.csv` sagt aber „höchstens 8 pro
    Person“. Die Kiste selbst hat keine Obergrenze.
27. **Rast:** Die Schachtel erst nach der ganzen Rast (30 s ohne Abbruch) mit `MarkShelterUsed` eintragen und dann
    `RestInShelter` anwenden. Eine abgebrochene Rast verbraucht die Schachtel nicht. Das Set leert das Spiel nur bei
    einem neuen Lauf, nicht beim Respawn. Eine leere Id ist nie erlaubt.
28. **`RestInShelter`:** Ausdauer immer 100, Wärme +50 (höchstens 100). Wärme negativ oder NaN zählt als 0. Die
    Schwierigkeit spielt keine Rolle.
29. **Kaputte Werte:** Negative Anzahlen zählen als 0. Ein Schwierigkeitsfaktor NaN, 0 oder negativ zählt wie in
    `DifficultyLogic` als 0, dann greift „mindestens 1“. Faktoren über 100 und Anzahlen über 9999 werden begrenzt.
30. **Plätze und Gewicht:** `MaxTakeFromCrate` und `TakeFromCrate` beachten nur Kiste und Haken-Grenze. Plätze und
    Gewicht prüft `InventoryLogic` (`Aufgaben_2`).
31. **Thermoskanne** im Lager auffüllen: nicht hier, das macht der GitHub-Auftrag.

**E Gleitschirm**

32. **Wind** ist der Anteil entlang der Flugrichtung (Skalarprodukt in Unreal). Wind quer zur Flugrichtung zählt nicht.
33. **Kaputte Werte:** Wind NaN zählt als kein Wind. ±unendlich folgt der Formel: Gegenwind −unendlich gibt 0 m/s,
    Rückenwind +unendlich gibt unendlich. Den Wind muss also das Spiel begrenzen. `GlideTime(+unendlich)` ist
    unendlich (kein Boden gefunden). Die Strecke ist nie NaN: Tempo 0 oder Zeit 0 gibt immer 0 m.
34. **`CanOpenGlider(fall, luft, zusammengelegt = true, abnutzung = neu)`:** Die beiden neuen Parameter haben
    Standardwerte. Grenzen inklusiv: genau 6 m Fall und genau 20 m Luft reichen. +unendlich Luft zählt als genug,
    NaN als zu wenig.
35. **Abnutzung NaN** zählt wie in `WearLogic` als neu. Kaputt ist der Schirm ab Abnutzung 1.0.
36. **`LandGlider(fläche, abnutzung)`:** Die Abnutzung ist ein Pflichtparameter, ohne Standardwert. Die Funktion ist
    neu, und mit Standardwert wäre ein abgenutzter Schirm nach der Landung still wieder neu. Ein unbekannter
    Flächen-Wert zählt als Wand.
37. **Nach jeder Landung** ist der Schirm nicht mehr zusammengelegt. Zusammenlegen nur im Lager (60 s). Ein kaputter
    Schirm lässt sich zusammenlegen, öffnet aber trotzdem nicht.
38. **„Landung an der Wand“** (Prompt 8.14) habe ich als Landung auf einem Vorsprung in der Wand gelesen. Trifft man
    die Wand selbst: 20 Schaden, Abnutzung 1.0.

**F Seil-Reihenfolge**

39. **Wer zählt:** Ein Spieler zählt, wenn er in beiden Listen steht, lebt und eine endliche Höhe hat. NaN und
    unendlich sind ungültige Messungen. Ungleich lange Listen sind erlaubt. Zählt niemand: −1 (`kNoRopePlayer`).
40. **Keine Toleranz:** Nur genau gleiche Höhen sind gleich. Bei Gleichstand gilt der höhere Index als weiter
    hinten. Eine Toleranz würde die Sortierung unsauber machen (Frage 46).
41. **Eine Liste = eine Seilschaft**, der Index ist der Platz am Seil. Allein ist man Vorsteiger und Letzter und darf
    ausschlagen. `IsLastInRope(-1, ...)` ist immer false.
42. **Negative Höhen** sind normale Höhen. Die Einheit (Meter oder cm) ist egal, es wird nur verglichen.
43. **`RopeOrder`** (dazu gebaut): alle Gezählten vom Vorsteiger bis zum Letzten. Bei Gleichstand bleibt die
    Reihenfolge stabil (getestet auch mit 40 gleich hohen Spielern).

**G Abspann**

44. **Mehr als 30 eigene Fotos:** Es bleiben die 30 mit der spätesten Zeit, egal in welcher Reihenfolge sie kommen.
    Fotos mit NaN oder unendlicher Zeit fallen vorher weg.
45. **Gleiche Zeit:** zuerst die automatischen, dann die eigenen, sonst in Eingabe-Reihenfolge.
46. **Eigen oder automatisch** bestimmt die Liste, nicht das Feld `own`. `CreditsStep` hat dazu ein Feld `own`
    bekommen (für die Anzeige).
47. **Automatische Fotos** werden hier nicht begrenzt, das macht `SelectPhotos` (Übergabe 5, Teil H).
48. **Kaputte Dauern** (negativ, NaN, ±unendlich) zählen in `TotalDuration` als 0. `CreditsStepAt(schritte,
    sekunden)` (dazu gebaut) überspringt solche Schritte und gibt nach dem Ende −1 (`kNoCreditsStep`). So reicht ein
    Timer für den ganzen Abspann.
49. **Id der automatischen Fotos:** vergibt das Spiel (z.B. Index beim Aufnehmen). `PhotoEvent` aus Übergabe 5 hat
    kein id-Feld (Frage 51).

**Allgemein**

50. **Zahlen** stehen als `constexpr` oben in den Headern und sind mit `static_assert` abgesichert (z.B. „mit voller
    Ausdauer muss man sich durch die ganze Lawine festkrallen können“). Zahlen aus CSVs kommen aus den CSVs.

## 4. Offene Fragen

**Zahlen, die mir unsinnig vorkommen (so umgesetzt wie bestellt):**

1. **Die Sonne springt:** um 06:00 von −10° auf 0° und nach 20:00 von 0° auf −10°. Im Morgengrauen (05:30–06:00)
   und am Abend (20:00–20:30) steht sie bei −10° wie um Mitternacht. Setzt du den Winkel des Directional Light aus
   `SunElevationDeg`, springt das Licht zweimal am Tag. Vorschlag: im Morgengrauen linear von −10° auf 0°, am Abend
   von 0° auf −10°. Die Übergabe-Tests würden gleich bleiben.
2. **Phasen nicht symmetrisch:** Der Tag beginnt um 06:30 bei 4.5° Sonne, der Abend schon um 19:00 bei 8.9°.
   Symmetrisch wäre der Abend ab 19:30. Gewollt (längere Abendstimmung)?
3. **40° Sonne** passt nicht zu 14 Stunden Tag in den Alpen (dort eher 55° bis 60°). 40° passt zu 12 Stunden Tag.
4. **60 Minuten pro Spieltag:** Ab dem Start um 04:30 geht die Sonne nach 3:45 min auf, die Nacht beginnt nach
   40 min, und eine ganze Nacht dauert 22.5 min. Ein langer Aufstieg hat mehrere Tag-Nacht-Wechsel.
5. **Gipfel um 05:50:** Bis zum Sonnenaufgang sind es nur 25 s Echtzeit, und bei der Ankunft ist es dunkel wie um
   Mitternacht (−10°). Beginnt der Abspann gleich am Gipfel, geht die Sonne genau dann auf, wenn Zoom und Titel
   vorbei sind (20 + 5 = 25 s) und die Fotos kommen. Den Sonnenaufgang sieht man dann nicht. Vorschlag: Gipfel
   05:55, dann fällt der Sonnenaufgang in den Zoom, oder der Abspann beginnt erst nach dem Sonnenaufgang.
6. **Lawine kostet 66.8 von 100 Ausdauer:** Wer ein Drittel verbraucht hat, wird mitgerissen. Festkrallen rettet
   fast nur nach einer vollen Rast. Gilt die Schwierigkeit, sind es auf Expedition 86.84 und auf Einsteiger 50.1:
   Mit 50 Ausdauer wird man auch auf der leichtesten Stufe mitgerissen.
7. **15 m Sturz, aber 10 m Seil:** Hängt der Mitgerissene am Seil eines Kameraden, müsste das Seil früher bremsen.
8. **Beben ohne Warnung:** alle anderen Gefahren warnen (Steinschlag 2 s, Bröseln 0.5 s, Eis 3 s, Lawine 4 s). Wer
   gerade frei klettert, kann sich nicht rechtzeitig festkrallen.
9. **Brüchiger Fels 3 % pro Griff:** Bei etwa einem Griff pro Sekunde bricht auf Normal im Mittel alle 33 Griffe
   einer, auf Expedition alle 22. In langen brüchigen Zonen ist das sehr häufig.
10. **Steinschlag 2 s Warnung:** Das reicht für etwa 2 Griffe, kaum bis unter einen Überhang.
11. **Lager 0 hat 16 Haken**, tragen darf man nur 8. Allein bleiben auf Normal 8 liegen, auf Einsteiger 12 von 20.
12. **Abrunden in der Kiste:** Auf Expedition werden aus 2 Kreide oder 2 Rollen 1 (−50 statt −25 %), aus 3
    Energieriegeln 2. Einsteiger bekommt in Lager 1 bis 4 gar nicht mehr Vorräte als Normal (3 × 1.25 = 3.75 → 3).
    Wegen „mindestens 1“ ist eine 1 auf allen Stufen gleich. Vorschlag: kaufmännisch runden oder eigene Spalten pro
    Stufe.
13. **Fixseil-Rollen:** Im Prompt stehen 2 bis 3 Rollen pro Abschnitt. Die Kiste hat höchstens 2, Lager 4 nur 1, und
    auf Expedition gibt es überall nur 1.
14. **Rast +50 Wärme:** `ColdLogic` wärmt in der Biwakschachtel schon mit 5 pro Sekunde, also +150 in den 30 s
    Rast. Nach der Rast ist die Wärme also immer 100, der Bonus wirkt nie. Und wer einfach in einer benutzten
    Schachtel steht, wird trotzdem voll gewärmt. Soll `inShelter` nur während einer erlaubten Rast gelten, oder
    sollen die Werte anders sein?
15. **F04 ist kaputt, aber ohne Wirkung:** Altmetall und Funkgerät haben keine Abnutzung. Im ganzen Aufstieg ist nur
    das Steigeisen aus F06 kaputt (0.9, also 12 % Rutsch-Chance pro Tritt auf Eis). F06 liegt aber auf 2950 m, genau
    bei Lager II, wo man es gleich reparieren kann.
16. **F10 gibt 4 Haken auf 4250 m**, 100 m unter dem Gipfel und direkt vor dem Endkampf. Als Belohnung für einen
    riskanten Fund nützt das kaum noch.
17. **Gleitschirm:** Gleitzahl 6, aus 120 m fliegt man 720 m weit weg von der Wand. Ab 12 m/s Gegenwind hängt der
    Schirm 60 s an Ort und Stelle und sinkt senkrecht, in Wirklichkeit würde er gegen die Wand gedrückt.
18. **Abspann:** Mit 24 automatischen und 30 eigenen Fotos dauert er 197 s, davon 162 s Diashow. Ohne Fotos 35 s,
    davon 20 s Zoom. Eigene Fotos (30) können die automatischen (24) übertreffen. Vorschlag: überspringbar oder
    2 s pro Foto.

**Weitere Fragen:**

*Tageszeit*

19. **Gipfel und Tageszähler:** Wer um 10:00 ankommt, bekommt die Uhr auf 05:50 zurückgestellt. Zählt das als
    neuer Tag? Wenn ja, baue ich `SummitEndsNextDay` wie `SkipEndsNextDay`.
20. **Rasten am Tag:** Wer um 06:30 rastet, überspringt 23.5 h. Soll Rasten nur am Abend und in der Nacht gehen?
21. **Nachtkälte:** Gilt für `ColdInputs::night` die Phase Nacht (ab 20:30) oder die Sonne unter dem Horizont (ab
    20:00)? Zwischen 20:00 und 20:30 und zwischen 05:30 und 06:00 gibt es sonst weder Nachtkälte noch Sonnenwärme.
22. **Sturmzone „Nacht“:** `Berg_Plan.md` nennt die Sturmzone Nacht. Soll die Wetter-Regie dort Nacht erzwingen, oder
    gilt nur die Uhr?

*Naturgefahren*

23. Gilt die Schwierigkeit (`AusdauerVerbrauch`) beim Festkrallen in der Lawine?
24. **Deckung bei der Lawine:** Der Prompt sagt „festkrallen oder in Deckung“. Reicht `secured = true` ohne
    Haken-Belastung, oder soll `Avalanche` einen Parameter `inCover` bekommen (mit Standardwert)?
25. Eine Eisschraube in brechendem Eis hält nicht: Ist sie dann weg wie ein gerissener Haken? Kostet ein gehaltener
    Sturz sie ein `ApplyFall`?
26. **Beben:** einmal pro Beben würfeln oder pro Sekunde? Und gibt es Zahlen für „Griffe lockern sich“ (Prompt 10.3)?
27. Soll der Steinschlag-Schaden mit Schwierigkeit (`GegnerSchaden`) oder Spielerzahl wachsen?
28. **Ausdauer beim Festkrallen:** `Avalanche` zieht 66.8 auf einmal ab, das Festkrallen in Unreal (3.3) zieht pro
    Bild ab. Vorschlag: während der Lawine den Abzug pro Bild aussetzen und am Ende `staminaAfter` übernehmen.
    Oder nur pro Bild abziehen und `Avalanche` nur für die Entscheidung nutzen.
29. **Wer löst was aus:** Die Wetter-Regie (Übergabe 5) kennt Steinschlag, Eisbruch und Lawine, aber kein Beben und
    keinen brüchigen Fels. Kommt das Beben nur vom Endgegner oder aus dem Level? Zählt es zur Grenze von 2 Gefahren?

*Funde*

30. **Tagebuchseiten:** In den Funden liegen nur TAGEBUCH_01, 02, 03, 04, 07, 10 und NOTIZ_07. TAGEBUCH_05, 06, 08,
    09 und NOTIZ_01 bis 06 liegen in keinem Fund. Woher kommen sie (Story-Fortschritt, Nester, Biwakschachteln)?
    Ausserdem liest man TAGEBUCH_10 (F06, 2950 m) vor TAGEBUCH_07 (F08, 3600 m). Gewollt?
31. F04 ist riskant und enthält TAGEBUCH_03. Ein vorsichtiges Team verpasst diese Seite. Gewollt?
32. **Nur ein Gleitschirm:** Er liegt nur im riskanten Fund F07. Lässt das Team F07 aus, gibt es im ganzen Spiel
    keinen Gleitschirm. Gibt es eine zweite Quelle?
33. **Keine Waffe in den Funden**, obwohl der Prompt „kaputte Ausrüstung und Waffen“ nennt. Die Regel für Waffen ist
    gebaut und getestet, wirkt aber mit der jetzigen CSV nie. Messer und Waffe haben beide 0.9. Sollen sie
    verschieden sein?
34. **Haken-Grenze 8:** Die Lager-Kiste beachtet sie (Annahme 26), Funde und Herstellen nicht. Soll sie überall
    gelten? Dann wäre eine gemeinsame Hilfsfunktion sinnvoll. Ausserdem: Wer schon 10 trägt, 2 hineinlegt und sie
    zurückwill, scheitert an der Grenze (getestet).

*Lager*

35. **Spielerzahl:** Soll die Kiste mit der Spielerzahl wachsen (z.B. eine Spalte in `DT_Spielerzahl.csv`)?
    16 Haken in Lager 0 sind zu zweit 8 pro Person, zu viert nur 4.
36. **Wer bekommt die Rast:** alle im Team oder nur die Spieler in der Schachtel? Eingetragen wird pro Team,
    `RestInShelter` rechnet pro Spieler.
37. Wird die Kiste wieder aufgefüllt, wenn das ganze Team im Lager respawnt, oder erst bei einem neuen Lauf?
38. **Vorräte in Biwakschachteln:** Der Prompt nennt sie „mit Vorräten“. Dafür gibt es keine Tabelle. Eigene Kiste
    pro Schachtel, einmal pro Team wie ein Fund, oder nur Atmosphäre?

*Gleitschirm*

39. Kann ein kaputter Gleitschirm im Lager repariert werden (`Repair` aus `WearLogic`)? In `DT_Abnutzung.csv` gibt es
    keine Zeile Gleitschirm.
40. Nach dem Wand-Treffer: festkrallen oder weiterfallen, und gibt es dann noch `ImpactDamage`?
41. **Notfallschirm oder Gleitschirm:** Beide öffnen ab 6 m freiem Fall. Welcher geht auf, wenn man beide hat? Soll
    der Notfallschirm einspringen, wenn für den Gleitschirm die 20 m Luft fehlen? Und soll die 6 aus einer
    gemeinsamen Konstante kommen (`kParachuteMinFreeFallM`)?
42. **Seitenwind** ist nicht gebaut. Und die 20 m Luft werden senkrecht geprüft, obwohl der Schirm 6 m vorwärts pro
    Meter Höhe fliegt. Besser in Unreal entlang der Gleitbahn prüfen?
43. **Wind in zwei Einheiten:** `ColdLogic` erwartet `wind01` (0 bis 1), der Gleitschirm m/s. Welche Einheit hat
    deine Windquelle? Dann baue ich eine Umrechnung.

*Seil-Reihenfolge*

44. **Nicht eingebundene Spieler** (losgebunden, nach dem Seil-Kappen, nach dem Respawn im Lager): mit
    `alive = false` übergeben, damit die Indizes gleich bleiben, oder eine eigene Liste pro Seilstück?
45. Ist „Höhe“ die Z-Koordinate des Actors oder etwa die Höhe des Klettergurts?
46. **Flackern:** Zwei Spieler fast auf gleicher Höhe (Quergang, Standplatz) wechseln sich als Letzter von Bild zu
    Bild ab. Vorschlag: Hysterese in Unreal (der bisherige Letzte bleibt es, bis ein anderer mehr als z.B. 30 cm
    tiefer ist). Eine Toleranz in der Logik würde die Sortierung unsauber machen.
47. **Abstieg und Abseilen:** Dort ist der Letzte eigentlich der Höchste. Kommt später ein Richtungs-Parameter (mit
    Standardwert „aufwärts“)?
48. Darf der Letzte auch ausschlagen, wenn er gerade hängt oder fällt? Das müsste das Spiel prüfen.

*Abspann*

49. Sollen die automatischen Fotos hier zur Sicherheit auch auf 24 begrenzt werden?
50. Dasselbe Bild als automatisches und als eigenes Foto (gleiche id): zweimal zeigen oder einmal?
51. Soll `PhotoEvent` (Übergabe 5) ein id-Feld bekommen? Über Typ und Zeit lässt sich ein Foto nicht eindeutig
    zuordnen.
52. Dauert der Funk fest 10 s oder so lange wie die Audiodatei von `ABSPANN_01`?
53. **30 eigene Fotos:** für das ganze Team oder pro Spieler? Und der Kommentar in
    `Aufgaben_5/Fotos/PhotoLogic.h` („eigene Fotos bleiben immer“) stimmt so nicht mehr. Ich habe ihn nicht
    angefasst.
54. **`ABSPANN_TITEL`** fehlt noch in `Strings_DE.csv` (ich durfte die Datei nicht ändern). Sobald du ihn anlegst,
    mache ich aus dem Hinweis im Test einen echten Check.

*Allgemein*

55. **Unity-Build in Unreal:** Unreal baut mehrere `.cpp` eines Moduls zu einer Datei zusammen. Dann kollidieren
    Hilfsfunktionen mit gleichem Namen in anonymen Namensräumen. Das betrifft **alte** Dateien, nicht Übergabe 6:
    `NonNegative` in `ColdLogic`, `WearLogic`, `BossLogic`, `FixedRopeLogic`, `EnemyLogic`, `LineLogic`,
    `FallLogic` und `WeatherDirectorLogic`, `ClampStage` in `BossLogic` und `RadioDirectorLogic` und `kQuote` in
    `UnrealStrings` und `CsvRows`. Ich habe das mit allen Logik-Dateien in einer Datei nachgebaut, die Dateien aus
    Übergabe 6 bringen keine neue Kollision. Abhilfe: `bUseUnity = false` in der `.Build.cs`, oder ich benenne die
    Hilfsfunktionen in der nächsten Übergabe um. `Aufgaben_5` durfte ich diesmal nicht ändern.
56. **Ausdauer 100** steht in mehreren Headern als eigene Konstante (`kHazardMaxStamina`, `kShelterRestStamina`).
    Eine gemeinsame Konstante habe ich nicht eingeführt, weil der GitHub-Auftrag (`Claude_1`) gleichzeitig daran
    arbeitet und es sonst doppelte Namen geben könnte. Soll es später eine gemeinsame geben?

## 5. Was ich nicht geschafft habe

- **Alles Bestellte ist fertig** (A bis G), geprüft und korrigiert.
- **Nicht gebaut, weil die Übergabe keine Zahlen nennt oder es andere machen:**
  - „Griffe lockern sich“ beim Beben (Prompt 10.3): keine Zahlen (Frage 26).
  - Vorräte in Biwakschachteln: keine Tabelle (Frage 38).
  - Thermoskanne im Lager auffüllen: macht der GitHub-Auftrag.
  - Seitenwind beim Gleitschirm (Frage 42) und ein Tageszähler am Gipfel (Frage 19): erst nach deiner Antwort.
  - Wann eine Gefahr kommt: regelt die Wetter-Regie (Übergabe 5).
- **Nicht geprüft:** Visual Studio (MSVC), hier nicht vorhanden. Der Test für die stabile Sortierung (F) schlägt mit
  g++ und clang nachweislich fehl, wenn jemand `std::stable_sort` durch `std::sort` ersetzt. Ob er das auch mit der
  MSVC-Bibliothek merkt, konnte ich nicht prüfen.
- **Nur gemeldet, nicht geändert:** die Kollisionen im Unity-Build (Frage 55), weil sie in `Aufgaben_5` und älteren
  Ordnern liegen.
