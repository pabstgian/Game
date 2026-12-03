# Rückmeldung an Gian: Übergabe 5 (die grosse Runde)

## 0. Vorab: Branch

- **Branch:** `claude/hopeful-clarke-pvqbc2`, wie bisher. Aus dieser Sitzung kann ich nur auf diesen Branch
  pushen. Auf den Hauptbranch ist nichts gepusht.
- `origin/ccr-6b5cba73-4t0icb` (bis `f951530`, Übergabe 5) ist gemergt (Fast-Forward). Darauf liegen nur die
  Commits unten. Ein Merge geht ohne Konflikte.
- **Alle Teile A bis I sind fertig**, auch der optionale Teil I. Nicht gebaut, wie gewünscht: Sturz und
  Festkrallen (3.3) und Hochziehen/Seil kappen (3.4).
- **Keine bestehende Schnittstelle gebrochen:** nichts umbenannt, nichts verschoben, kein Namensraum. Neue Parameter
  nur mit Standardwert (`NewPiton(zufall, brittleRock = false)`). In `CsvRows.h` sind `EnemyRow`, `ParseEnemyRow`
  und neue Spaltennamen nur **dazugekommen**.

## 1. Dateien und Commits

| Teil | Commit | Dateien |
|---|---|---|
| A Haken | `516c755` | `Kollege/Seil_Haken/PitonLogic.h/.cpp`, `Tests/PitonLogicTest.cpp`, `README.md` |
| B Sturz | `c242420` | `Kollege/Aufgaben_5/Sturz/FallLogic.h/.cpp` und Test, `Aufgaben_5/run_tests.sh`, `README.md`, `.gitignore` |
| C Fixseil, Respawn | `0c8a750` | `Aufgaben_5/Fixseil_Respawn/FixedRopeLogic.h/.cpp`, `RespawnLogic.h/.cpp` und Tests |
| D Leine | `817e14f` | `Aufgaben_5/Leine/LineLogic.h/.cpp` und Test, `Aufgaben_5/Tests/Tables.h` |
| E Gegner | `994d247` | `Vorbereitung/Werte/DT_Gegner.csv` (neu), `Werte/README.md`, `Kollege/Seil_Haken/CsvRows.h/.cpp` (`EnemyRow`), `Aufgaben_5/Gegner/EnemyLogic.h/.cpp` und Test |
| (Aufräumen) | `6456986` | `Aufgaben_5/Tests/Tables.h`: `LoadWeapons` aus `Aufgaben_2/Tests/WeaponTable.h` statt doppelt |
| F Endkampf | `7f35dab` | `Aufgaben_5/Endkampf/BossLogic.h/.cpp` und Test, `Aufgaben_5/Tests/StringKeys.h` |
| G Funk-Regie | `ada5dab` | `Aufgaben_5/Funk_Regie/RadioDirectorLogic.h/.cpp` und Test |
| H Fotos | `9718485` | `Aufgaben_5/Fotos/PhotoLogic.h/.cpp` und Test |
| I Wetter | `af2ca29` | `Aufgaben_5/Wetter/WeatherDirectorLogic.h/.cpp` und Test |
| (Nachtrag E, F) | `0ac04f6` | Timer-Toleranz in `EnemyLogic.h` und `BossLogic.h` von 0.1 ms auf 1 ms, 2 neue Tests (siehe Annahme 30) |

Jeder Commit baut für sich und alle Tests bestehen darin (einzeln in einem eigenen Arbeitsordner geprüft).
`Vorbereitung/Texte/Strings_DE.csv` ist unverändert. Die Keys werden nur gelesen.

## 2. Tests

Alle Tests bestehen, mit g++ 13.3 und clang++ 18.1, ohne Warnungen (`-Wall -Wextra -pedantic`, zusätzlich
`-Wconversion -Wshadow -Werror` sowie AddressSanitizer und UBSan mit g++). Ausgabe von `Kollege/Aufgaben_5/run_tests.sh`:

```
---- fall_test ----
FallLogic: 35 bestanden, 0 fehlgeschlagen
---- fixed_rope_test ----
FixedRopeLogic: 28 bestanden, 0 fehlgeschlagen
---- respawn_test ----
RespawnLogic: 20 bestanden, 0 fehlgeschlagen
---- line_test ----
LineLogic: 41 bestanden, 0 fehlgeschlagen
---- enemy_test ----
EnemyLogic: 82 bestanden, 0 fehlgeschlagen
---- boss_test ----
BossLogic: 44 bestanden, 0 fehlgeschlagen
---- radio_director_test ----
RadioDirectorLogic: 41 bestanden, 0 fehlgeschlagen
---- photo_test ----
PhotoLogic: 22 bestanden, 0 fehlgeschlagen
---- weather_test ----
WeatherDirectorLogic: 31 bestanden, 0 fehlgeschlagen
Alle Tests bestanden.
```

Und `Kollege/Seil_Haken/run_tests.sh` (Teil A):

```
RopeLogic: 22 bestanden, 0 fehlgeschlagen
PitonLogic: 45 bestanden, 0 fehlgeschlagen
CsvRows: 31 bestanden, 0 fehlgeschlagen
Alle Tests bestanden.
```

Alle Ordner zusammen: **797 Tests** (vorher 436 nach meiner Zählung, du schreibst 435).

| Ordner | Tests |
|---|---|
| `Seil_Haken` | 98 (RopeLogic 22, PitonLogic 45, CsvRows 31) |
| `Aufgaben_2` | 76 (WeaponLogic 40, InventoryLogic 27, Strings_DE 9) |
| `Aufgaben_3` | 175 (DifficultyLogic 57, VoiceLogic 22, ColdLogic 66, UnrealStrings 30) |
| `Aufgaben_4` | 104 (WearLogic 41, CraftingLogic 38, TransferLogic 25) |
| `Aufgaben_5` | 344 (siehe oben) |

**Alle Testfälle aus deinen Tabellen sind drin**, jeweils als „Aus der Übergabe“ markiert, dazu Grenzen, NaN,
negative Werte und ganze Abläufe. Die Tests lesen die echten Tabellen:

- **B:** harter Sturz mit `PitonHoldsFall`, `ApplyFall` und der Seil-Abnutzung aus `DT_Abnutzung.csv` (+0.05).
- **C:** `FixseilRolle`, `Steigklemme` und `Haken` in `DT_Items.csv`. Steigklemme 1 Ausdauer/s aus `DT_Ausdauer.csv`.
- **D:** Die Reichweite der Harpune in `DT_Waffen.csv` (30) ist gleich `kMaxLineLengthM`.
- **E:** alle Werte aus `DT_Gegner.csv`. Alle Beutenamen stehen in `DT_Items.csv`. Der Nage-Schaden des
  Seilnagers ist gleich `kGnawerRopeDamagePerSec`, der Seilschutz in `DT_Items.csv` gleich `kRopeProtectorFactor`
  (0.5). Expedition mit 4 Spielern ergibt 97.5. Der Parser wird mit fehlender Spalte, falscher Feldzahl,
  Kommazahl bei Min/Max und anderer Spaltenreihenfolge geprüft.
- **F:** Treffer pro Stufe aus `DT_Spielerzahl.csv` (8 / 8 / 9 / 10), `VOICELINE_01` bis `_05` in `Strings_DE.csv`.
- **G:** alle Keys aus `Strings_DE.csv`, keiner ist im Code fest eingetragen.
- **I:** Sturm-Faktoren aus `DT_Schwierigkeit.csv`. Die Sturm-Höhen sind gleich `kCloudTopM` und `kSummitAltitudeM`
  aus `ColdLogic`.
- **Nicht getestet:** Visual Studio (MSVC) ist hier nicht vorhanden. Die Befehle stehen im README.

## 3. Teil A: geänderte alte Tests

| Test in `PitonLogicTest.cpp` | Vorher | Jetzt | Warum |
|---|---|---|---|
| `CanPlacePiton(8, true)` | false („Vorrat voll“) | **true** | deine Antwort 1: Setzen braucht nur mindestens 1 Haken |
| `CanPlacePiton(0, true)` | true („wie in der Tabelle, siehe offene Frage“) | **false** | dasselbe: ohne Haken im Vorrat kein Setzen |
| `CanPlacePiton(9, true)` | false | **true** | Beim Setzen gibt es keine Obergrenze mehr. Die 8 gilt jetzt beim Einstecken (`CanTakePiton(8)` = false) |

Unverändert: `CanPlacePiton(7, false)`, `CanPlacePiton(7, true)`, `CanPlacePiton(-1, true)` (false, ungültig),
`CanRemovePiton` und alle Tests zu `NewPiton`, `ApplyFall`, `PitonBroke`, `PitonWarning`.
Neu sind 17 Tests: `CanTakePiton`, `PitonHoldsFall` (auch ein Haken mit 2 Stürzen über drei Stürze), brüchiger Fels und
`NewPiton(1.0)` ohne zweiten Wert wie bisher.

## 4. Annahmen, bitte prüfen

**A Haken**

1. `CanTakePiton` mit negativem Vorrat: false (ungültig), wie bei `CanPlacePiton`.
2. Ausschlagen heisst jetzt `CanRemovePiton(isLastInRope) && CanTakePiton(pitonsHeld)`. Das steht im Header und
   im README.
3. Brüchiger Fels: Der Zufall zählt dann nicht. Der Haken ist neu nicht verbogen, warnt aber sofort (1 Sturz übrig),
   wie jeder Haken mit 1 Sturz.

**B Sturz**

4. **Grenzen:** genau 3 m ist mittel, genau 8 m hart. Ab 4 m über dem Fixpunkt ohne Schlappseil ist jeder Sturz hart.
5. **Nur harte Stürze** belasten den Haken (`ApplyFall`) und das Seil (Abnutzung), so wie in der Übergabe. Leichte und
   mittlere lassen den Haken unberührt. Siehe Frage 3.
6. `ImpactDamage` ist nach oben offen (30 m ergibt 130). Über 100 ist man tot. Dafür gibt es zusätzlich
   `IsDeadlyImpact`.
7. **Notfallschirm:** `ImpactDamage` bekommt nur „Schirm offen ja/nein“. Ob er offen ist, entscheidet das Spiel:
   Schirm im Inventar, ausgelöst und `ParachuteCanOpen(freierFall)`. Unter 6 m gibt es also normalen Schaden
   (5 m ergeben 5), auch mit Schirm im Rucksack.
8. **Deine Fallhöhe in Unreal (3.3):** Den Unreal-Code sehe ich hier nicht, im Repo steht dazu nichts. Zum
   Abgleich: `RopeLogic` erlaubt höchstens 10 m Seil. Wer 10 m über dem letzten Haken stürzt, fällt hier also 20 m
   plus Schlappseil.

**C Fixseil und Respawn**

9. `CanAnchorFixedRope` prüft nur. Den Haken zieht das Spiel ab (`kFixedRopeAnchorPitons` = 1).
10. **Unter 1 Minute** heisst echt kleiner: 90 m ergeben genau 60 s, also false.
11. Die Länge einer Rolle (50 m) ist eine Konstante, weil `DT_Items.csv` keine Spalte dafür hat. Siehe Frage 8.
12. Zusätzlich gibt es `FixedRopeRollsNeeded` (120 m → 3) und `AscenderStaminaCost` (60 m → 40 Ausdauer).
13. **Respawn:** Lager werden auf 0..4 begrenzt. Eine leere Liste bei `TeamWiped` ergibt false (kein Team, nichts
    neu zu starten). Zusätzlich gibt es `WaitingPlayerCanJoin(wartetIn, teamJetzt)`. Ohne das müsste das Spiel selbst
    vergleichen, ob das Team ein neues Lager erreicht hat.

**D Leine**

14. **Grenzen:** genau 10° abwärts und genau 10° aufwärts sind noch Quergang. Eine Leine braucht mehr als 0 m.
15. Eine nicht nutzbare Leine gibt bei `LineTravelTime` −1 (`kLineNotUsable`).
16. **Schiessen im Quergang:** nicht möglich (`kCanShootOnTraverse = false`), weil Hangeln beide Hände braucht.
    Die Übergabe sagt das nur für die Rutsche.
17. Bolzen: Eine Leine braucht 2, mit eigenem Haken als erstem Anker 1 (so steht es im Prompt 8.6).
    Zurückholen geht nur, wenn danach höchstens 6 im Vorrat sind.

**E Gegner**

18. **Neue Zeiten, die nicht in der Übergabe stehen (Startwerte von mir):** Felskrabbler zeigt sich 0.5 s,
    stösst 1 s, wird von der Harpune 1 s abgezogen und ist dann tot.
19. **Sturzflieger:**
    - Verliert er im Sturzflug das Ziel (ausserhalb 60 m), bricht er ab und hat 10 s Pause.
    - Ein Treffer während des Schreis betäubt nicht, nur im Sturzflug.
    - Die 10 s Pause zählen ab dem Ende des Angriffs (Loslassen, Treffer, Abbruch, Signalpistole) und laufen auch
      während Betäubung und Flucht.
20. **Signalpistole:** Die 20 m gelten auch für den Seilnager (die Übergabe nennt keinen Abstand). Ein neuer Schuss
    während der Flucht startet die 8 s neu.
21. **Felskrabbler:**
    - Nach dem Zeigen greift er nur an, wenn jemand im Angriffsabstand (1.5 m) ist oder ihn hält, sonst zieht er
      sich gleich zurück.
    - Die Harpune wirkt auch im Versteck.
    - `Wahrnehmung` (8 m) nutzt der Zustandsautomat nicht. Siehe Frage 6.
22. **Seilnager:**
    - Fleeing bleibt Fleeing, das Spiel entfernt ihn.
    - Ist das Seil weg, geht er zurück zu Approaching.
    - Den Seil-Schaden pro Tick zählt das Spiel pro Seil zusammen.
23. **Skalierung:** `ScaledEnemyRow` skaliert Leben und Schaden, beim Seilnager also auch den Seil-Schaden pro
    Sekunde. Auf Expedition mit 4 Spielern reisst ein Seil darum nach 7.3 s statt nach 10 s. Siehe Frage 5.
24. **Nest:**
    - Der erste Spawn kommt nach 20 s, nicht sofort.
    - Ist es voll, läuft der Timer weiter. Sobald einer weg ist, spawnt es sofort.
    - Ob es zerstört ist, meldet das Spiel (Leben 0).
25. **Beute:** Zufall ausserhalb 0..1 wird begrenzt, NaN zählt als 0. Bei max < min gilt min. Bei Menge 0 fällt
    nichts (Sturzflieger: Krallen in etwa der Hälfte der Fälle).
26. **Next:** Die Funktion ist für jeden Zustandstyp überladen (`Next(DiverState, ...)`, `Next(CrawlerState, ...)`
    usw.). Sie bekommt zusätzlich die Gegner-Zeile, weil Wahrnehmung und Angriffsabstand aus der CSV kommen.
    Pro Aufruf gibt es höchstens einen Zustandswechsel.
27. `DT_Gegner.csv` hat genau deine Spalten, ohne `Beschreibung`.

**F Endkampf**

28. **Fünfte Voiceline:** Es gibt nur 4 Stufenwechsel, aber 5 Voicelines. `VOICELINE_05` („Ich will nach Hause.“)
    kommt darum bei der Flucht, ebenfalls als 4-s-Moment. Siehe Frage 4.
29. **Treffer während des Moments „bei sich“ zählen**, nur die 2 s Aufschrei sind unverwundbar.
    - Ein Stufenwechsel beendet das Festnageln, überzählige Treffer verfallen (7 + 2 ergibt Stufe 2 mit 0 Treffern).
    - Zusätzlich gibt es `BossCanAttack`: Er greift nicht an, solange er schreit, bei sich ist oder festgenagelt ist.
30. **Timer-Toleranz 1 ms** (auch bei Gegnern und Wetter). Bei 60 Bildern pro Sekunde fehlen nach 60 s sonst
    0.7 ms und die Flucht käme ein Bild zu spät.
31. Ein riesiges `dt` (über 6 s in einem Tick) direkt nach einem Stufenwechsel überspringt den Moment, die Voiceline
    gilt dann trotzdem als verbraucht. Bei normalen Bildraten kommt das nicht vor.

**G Funk-Regie**

32. **Reihenfolge nach Nummer** (`FUNK_H2_01` vor `_02`), nicht nach Zeile in der CSV. `FUNK_H10_01` zählt nicht zu
    Höhe 1. Varianten und Drohungen fallen weg, weil nach der Nummer nichts mehr kommen darf.
33. **„Nie zweimal derselbe Satz hintereinander“:** `lastKey` ist der zuletzt gespielte Funk, egal welcher Art.
34. **Zufall pro 10 s:** Wer nicht alle 10 s fragt, gibt den Abstand als dritten Wert mit. Die Chance passt sich an:
    10 Fragen im Abstand von 1 s ergeben zusammen wieder 10 %. Ohne dritten Wert gilt 10 s, also wie in der Übergabe.
35. `CampLine` hat einen optionalen dritten Wert `allKeys`. Ist er gesetzt, kommt nur ein Key, der in der CSV steht.
    Lager 0 (Start) hat keinen Satz.

**H Fotos**

36. **Auswahl nach Punkten:** zuerst die mit den meisten Punkten, bei gleichen Punkten das frühere.
    - Ein Foto unter 90 braucht 30 s Abstand zu allen schon gewählten Fotos, auch zu denen ab 90.
    - Ein Foto ab 90 braucht keinen Abstand, zählt aber bei den 3 pro Typ mit.
37. **Ereignis-Typen:** Texte ohne Umlaute als Konstanten (`kPhotoSummit` = `"GipfelErreicht"` usw.). Die Punkte
    stehen als Tabelle im Header, nicht in einer CSV.
    - Rettung in letzter Sekunde: `IsLastSecondRescue(ausdauer)` heisst unter 10.
    - Ereignisse mit NaN-Zeit fallen weg.

**I Wetter (Schnittstelle nach meinem Vorschlag)**

38. **Sturm** ist auch unabhängig davon, wie oft das Spiel fragt (wie beim Funk). Die Dauer kommt aus
    `ScaledStormDuration`, nichts Neues.
39. **„Höchstens 2 gleichzeitig, danach 60 s Pause“:**
    - Waren 2 gleichzeitig aktiv, kommt keine neue Gefahr, bis beide vorbei sind. Danach folgen 60 s Pause.
    - Eine einzelne Gefahr löst keine Pause aus.
40. **Respawn-Schutz** gilt nur für Gefahren, nicht für Stürme, und für das ganze Team.
41. **Tageszeit** ist nicht drin, dafür gibt die Übergabe keine Zahlen. Wo und wie oft Gefahren kommen, setzt du im
    Level. Die Logik sagt nur, ob gerade eine darf.

## 5. Offene Fragen

**Zahlen, die mir unsinnig vorkommen (so umgesetzt wie bestellt):**

1. **Quergang an der Leine:** 4 Ausdauer/s bei 1 m/s heisst, 30 m Quergang kosten **120 Ausdauer**, mehr als die
   volle Leiste (100). Eine ganze Leine schafft man also nie am Stück, höchstens 25 m. Vorschlag: 2 Ausdauer/s
   (30 m = 60) oder 2 m/s.
2. **Fixseil „in unter 1 Minute zurück“:** Mit 1.5 m/s geht das nur für weniger als 90 m. Ein ganzer Abschnitt mit 2 bis 3
   Rollen (100 bis 150 m, Prompt 6.4) dauert 67 bis 100 s und kostet 67 bis 100 Ausdauer. Soll die Steigklemme
   schneller sein (z.B. 2.5 m/s, also fünfmal Klettern)?
3. **Mittlere Stürze belasten den Haken gar nicht.** Ein Haken reisst also erst nach 1 bis 3 harten Stürzen,
   beliebig viele mittlere (bis 8 m) hält er. Ist das so gewollt?
4. **Endkampf:**
   - Ist die fünfte Voiceline bei der Flucht richtig (Annahme 28)? Oder soll es einen fünften Moment geben, z.B.
     beim Erreichen von Stufe 5 nach 30 s?
   - Sollen die 8 Treffer für die Flucht auch mit der Spielerzahl skaliert werden wie die Treffer pro Stufe
     (4 Spieler: 10)?
   - Zählt die Schwierigkeit (`GegnerLeben` in `DT_Schwierigkeit.csv`) bei den Treffern pro Stufe mit?
5. **Seilnager:**
   - Soll der Seil-Schaden mit Schwierigkeit und Spielerzahl skaliert werden (Annahme 23)?
   - Bleibt der Seil-Schaden am Seil, bis es im Lager repariert wird? Oder heilt er?
   - Hängt er mit der Seil-Abnutzung aus Übergabe 4 zusammen?
6. **Felskrabbler:** Wofür ist `Wahrnehmung` (8 m) gedacht? Ideen: In 8 m sieht man die violetten Adern im
   „Griff“, oder er zuckt hörbar.
7. **Fotos, Lager erreicht:** Es gibt 4 Lager, aber höchstens 3 Fotos pro Typ. Ein Lager fehlt also immer im
   Abspann, und Lager-Fotos (40 Punkte) fallen zuerst weg. Ausnahme für Lager oder höhere Punkte?
8. **Tabellen:** Sollen die 50 m der Fixseil-Rolle in `DT_Items.csv` (z.B. `Wirkung` = `FixseilLaenge`, `Wert` = 50)
   und Quergang (4/s) und Enterhaken (5 einmalig) als Zeilen in `DT_Ausdauer.csv`? Im Moment sind es Konstanten
   oben in den Headern.

**Weitere Fragen:**

9. **Zufallsfunk Mitte:** Es gibt nur einen Satz (`FUNK_ZUFALL_MITTE_01`). War er der letzte Funk, kommt in
   Höhe 3 kein Zufallsfunk. Kommen noch Sätze dazu?
10. **Nest:** Welche Gegner spawnt ein Nest, fest pro Nest oder gemischt? Im Moment entscheidet das Spiel.
11. **Schiessen im Quergang:** erlaubt oder nicht (Annahme 16)?

## 6. Was ich nicht geschafft habe

- **Alles Bestellte ist fertig** (A bis I, auch der optionale Teil I).
- **Bewusst nicht gebaut:** Sturz und Festkrallen (3.3) und Hochziehen/Seil kappen (3.4), wie in der Übergabe.
- **Nur zum Teil:** In Teil I fehlen Tageszeit und Häufigkeit der einzelnen Gefahren, weil die Übergabe dafür keine
  Zahlen nennt (Annahme 41). Mit Zahlen von dir baue ich das gern nach.
- **Nicht geprüft:** Visual Studio (MSVC), hier nicht vorhanden.
