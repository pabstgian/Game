# Übergabe 5: Haken, Sturz, Fixseil, Respawn, Leine, Gegner, Endkampf, Funk-Regie, Fotos, Wetter

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_5.md`. Gleicher Aufbau wie `Kollege/Aufgaben_4/`.

Teil A (Haken-Korrekturen) steckt in den bestehenden Dateien von `Kollege/Seil_Haken/` (`PitonLogic`).

| Datei | Inhalt | Schritt |
|---|---|---|
| `Sturz/FallLogic.h` / `.cpp` | Fallhöhe mit Zwischensicherung, Sturz-Stärke, Aufprall-Schaden, Notfallschirm | 4.2, 6.4, 8.1 |
| `Sturz/Tests/FallLogicTest.cpp` | Tests, zusammen mit `ApplyFall` (Haken) und der Seil-Abnutzung | |
| `Fixseil_Respawn/FixedRopeLogic.h` / `.cpp` | Fixseil verankern, Länge, Steigklemme, „in unter 1 Minute zurück“ | 6.4 |
| `Fixseil_Respawn/RespawnLogic.h` / `.cpp` | Respawn im letzten Lager, ganzes Team tot, Wartende steigen ein | 6.2 |
| `Fixseil_Respawn/Tests/` | Tests, Fixseil mit `DT_Items.csv` und `DT_Ausdauer.csv` | |
| `Leine/LineLogic.h` / `.cpp` | Harpunen-Leine (spannen, halten, Rutsche, Quergang, Bolzen) und Enterhaken | 8.6, 8.7 |
| `Leine/Tests/LineLogicTest.cpp` | Tests, Reichweite der Harpune aus `DT_Waffen.csv` | |
| `Gegner/EnemyLogic.h` / `.cpp` | Gegner: Skalierung, Zustandsautomaten (Sturzflieger, Felskrabbler, Seilnager, Nest), Seil-Schaden, Beute | 9.1 bis 9.5 |
| `Gegner/Tests/EnemyLogicTest.cpp` | Tests mit `DT_Gegner.csv`, Beutenamen gegen `DT_Items.csv` | |
| `Endkampf/BossLogic.h` / `.cpp` | Endkampf: Stufen, Treffer, Unverwundbarkeit, Voicelines, Festnageln, Flucht, Angriffe, Grösse | 13.1 bis 13.4 |
| `Endkampf/Tests/BossLogicTest.cpp` | Tests, Treffer pro Stufe aus `DT_Spielerzahl.csv`, Voicelines gegen `Strings_DE.csv` | |
| `Funk_Regie/RadioDirectorLogic.h` / `.cpp` | Funk-Regie: Funk-Höhe, Sätze an Auslösern, in Lagern und zufällig | 12.2 |
| `Funk_Regie/Tests/RadioDirectorLogicTest.cpp` | Tests mit den Keys aus `Strings_DE.csv` | |
| `Fotos/PhotoLogic.h` / `.cpp` | Automatische Fotos: Punkte pro Ereignis, Auswahl für den Abspann | 8.10 |
| `Fotos/Tests/PhotoLogicTest.cpp` | Tests zur Auswahl | |
| `Wetter/WeatherDirectorLogic.h` / `.cpp` | Wetter-Regie (optional): Sturm-Chance und -Dauer, Gefahren nie gehäuft, Schutz nach Respawn | 10.6 |
| `Wetter/Tests/WeatherDirectorLogicTest.cpp` | Tests mit `DT_Schwierigkeit.csv` | |
| `Tests/Tables.h` | Test-Hilfe: liest weitere Werte-Tabellen (baut auf `Aufgaben_4/Tests/Tables.h` auf) | |
| `Tests/StringKeys.h` | Test-Hilfe: liest alle Keys aus `Vorbereitung/Texte/Strings_DE.csv` | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Rückmeldung an Gian: Commits, Tests, angepasste alte Tests, Annahmen, offene Fragen | |

Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

**Sturz:** `FallDistance` → `ClassifyFall`. Hält das Seil, gibt `CaughtFallDamage` den Schaden (hart: 5). Bei
`LoadsPiton` (mittel und hart) wird der Haken belastet (`PitonHoldsFall`, dann `ApplyFall`). Nur bei `IsHardFall`
nutzt sich das Seil ab (`WearAfterUse` mit der Zeile `Seil`). Hält das Seil nicht, gibt `ImpactDamage(freierFall, schirmOffen)` den
Schaden. Ob der Schirm offen ist, entscheidet das Spiel: Schirm im Inventar, Spieler löst aus und
`ParachuteCanOpen(freierFall)`.

**Fixseil:** `CanAnchorFixedRope(gesichert, haken)` prüft nur. Den Haken zieht das Spiel ab
(`kFixedRopeAnchorPitons`). Die Ausdauer am Fixseil gibt `AscenderStaminaCost` mit der Zeile `Steigklemme` aus
`DT_Ausdauer.csv`.

**Respawn:** Lager 0 = Start, 1 bis 4 = Lager I bis IV. Das Spiel merkt sich pro Spieler das höchste erreichte
Lager. `RespawnCamp(TeamLastCamp(...))` sagt, wo ein Gestorbener auftaucht. Wartet er, fragt das Spiel bei
jedem neuen Lager `WaitingPlayerCanJoin(wartetIn, TeamLastCamp(...))` und setzt ihn nach
`WaitingPlayerJoinCamp(...)`.

**Leine:** Gefälle positiv = abwärts, vom Startpunkt aus gesehen. Dieselbe Leine ist also in die eine Richtung eine
Rutsche und in die andere nicht nutzbar. `LineTravelTime` gibt bei nicht nutzbar `kLineNotUsable` (−1).
Ob man auf der Leine schiessen kann, sagt `CanShootOnLine`.

**Gegner:** Neue Tabelle `Vorbereitung/Werte/DT_Gegner.csv`, Struct und Parser (`EnemyRow`, `ParseEnemyRow`) in
`Kollege/Seil_Haken/CsvRows.h`. Zuerst `ScaledEnemyRow(row, schwierigkeit, spielerzahl)`, dann mit dieser Zeile
arbeiten. Pro Gegner ein Zustand (`DiverState`, `CrawlerState`, `GnawerState`, `NestState`) und pro Tick
`zustand = Next(zustand, inputs, dt, zeile)`. Das Spiel reagiert auf Zustandswechsel: z.B. Schrei beim Wechsel nach
`Warning`, Spieler packen bei `Grabbing`, Griff abbrechen bei `Attacking`, Gegner spawnen bei `spawnNow`.
Abstände in den Inputs: negativ heisst „keiner da“ (`kNone`). Seil-Schaden: `ropeDamageThisTick` pro Seil
zusammenzählen und `RopeSnaps` fragen. Der Schaden bleibt am Seil, bis es im Lager repariert wird
(`RepairRopeDamage`). Beim Seilnager skaliert `ScaledEnemyRow` den Seil-Schaden nur mit der Schwierigkeit
(`GnawerRopeDamagePerSec`). Felskrabbler: violette Adern zeigen, solange `CrawlerVeinsVisible` true ist.
Nester: Werte pro Nest aus `Vorbereitung/Werte/DT_Nester.csv` (`NestRow`, `ParseNestRow`), dann
`Next(zustand, inputs, dt, nestZeile)`. Beute: `RollLoot(zeile, zufall1, zufall2)`, beim Nest
`RollNestLoot(zeileNest, nestZeile, zufall1, zufall2)`.

**Endkampf:** Start mit `BossState{}` (Stufe 1). `hitsPerStage = BossHitsPerStage(zeileSpielerzahl, zeileSchwierigkeit)` und
`fleeHits = BossFleeHits(zeileSpielerzahl, zeileSchwierigkeit)` einmal zu Beginn. Pro Treffer
`BossOnHit(s, hitsPerStage, fleeHits)`, pro Tick `BossTick(s, dt, fleeHits)`, Harpune trifft: `BossPinned`. Das Spiel reagiert auf
Änderungen: `stage` steigt → Aufschrei und Verwandlung (`BossScale`), `CurrentVoicelineKey` wird nicht leer →
Voiceline abspielen (die fünfte 30 s nach Beginn von Stufe 5), `fled` → Flucht ohne Voiceline mit den Sturzfliegern. Angreifen nur bei `BossCanAttack`, Auswahl aus
`AvailableAttacks(stage)`, Abklingzeiten mal `AttackCooldownFactor(stage)`.

**Funk-Regie:** Das Spiel merkt sich die gespielten Keys (`played`) und die Zeit seit dem letzten Funk (egal
welcher Art). `allKeys` sind alle Keys aus der String Table (`Strings_DE.csv`). Auslöser betreten:
`NextTriggeredLine(FunkStage(höhe), played, allKeys)`. Lager erreicht: `CampLine(lager, played, allKeys)`.
Zufall: regelmässig `RandomFunkDue(seitLetztemFunk, zufall, abstandDerAufrufe)`, wenn fällig
`RandomLine(FunkStage(höhe), letzterKey, allKeys, zufall)`. Ein leerer Key heisst: nichts funken. Varianten und
Drohungen löst Gian selbst mit ihrem Key aus.

**Fotos:** Bei jedem Ereignis macht das Spiel ein Bild und merkt sich `MakePhotoEvent(typ, zeit)` (Typen als
Konstanten `kPhoto...` in `PhotoLogic.h`, Rettung in letzter Sekunde nur bei `IsLastSecondRescue(ausdauer)`).
Am Ende liefert `SelectPhotos(alle)` die automatischen Fotos für den Abspann, nach Zeit sortiert. Lager-Fotos
zählen nicht zum Limit von 3 pro Typ: jedes Lager einmal (bis 4). Eigene Fotos
kommen ungefiltert dazu.

**Wetter:** Läuft kein Sturm, fragt das Spiel regelmässig `StormStarts(höhe, schwierigkeit, zufall, abstand)`. Beginnt
einer, dauert er `StormDurationS(schwierigkeit)`. Gefahren: regelmässig pro Gefahr
`HazardStarts(gefahr, höhe, uhrzeit, zufall, abstand, seitSturmende)`, ausgelöst nur bei
`CanStartHazard(zustand, seitRespawn)`, dann `HazardStarted`, am Ende `HazardEnded`, pro Tick `HazardTick`.
Beben kommen nie zufällig, nur aus der Story oder vom Endgegner.

## Tests starten

Linux, macOS oder Windows mit MSYS2 / Git Bash, im Ordner `Kollege/Aufgaben_5`:

```bash
./run_tests.sh
```

Mit clang statt g++:

```bash
CXX=clang++ ./run_tests.sh
```

Windows mit Visual Studio (in der „Developer Command Prompt“, im Ordner `Kollege/Aufgaben_5`):

```
mkdir build
cl /std:c++17 /EHsc /W4 /utf-8 Sturz\FallLogic.cpp Sturz\Tests\FallLogicTest.cpp ..\Seil_Haken\PitonLogic.cpp ..\Aufgaben_4\Abnutzung\WearLogic.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\fall_test.exe /Fobuild\
build\fall_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Fixseil_Respawn\FixedRopeLogic.cpp Fixseil_Respawn\Tests\FixedRopeLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\fixed_rope_test.exe /Fobuild\
build\fixed_rope_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Fixseil_Respawn\RespawnLogic.cpp Fixseil_Respawn\Tests\RespawnLogicTest.cpp /Febuild\respawn_test.exe /Fobuild\
build\respawn_test.exe
cl /std:c++17 /EHsc /W4 /utf-8 Leine\LineLogic.cpp Leine\Tests\LineLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\line_test.exe /Fobuild\
build\line_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Gegner\EnemyLogic.cpp Gegner\Tests\EnemyLogicTest.cpp ..\Aufgaben_3\Schwierigkeit\DifficultyLogic.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\enemy_test.exe /Fobuild\
build\enemy_test.exe ..\..\Vorbereitung\Werte
cl /std:c++17 /EHsc /W4 /utf-8 Endkampf\BossLogic.cpp Endkampf\Tests\BossLogicTest.cpp ..\Aufgaben_3\Schwierigkeit\DifficultyLogic.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\boss_test.exe /Fobuild\
build\boss_test.exe ..\..\Vorbereitung\Werte ..\..\Vorbereitung\Texte
cl /std:c++17 /EHsc /W4 /utf-8 Funk_Regie\RadioDirectorLogic.cpp Funk_Regie\Tests\RadioDirectorLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\radio_director_test.exe /Fobuild\
build\radio_director_test.exe ..\..\Vorbereitung\Texte
cl /std:c++17 /EHsc /W4 /utf-8 Fotos\PhotoLogic.cpp Fotos\Tests\PhotoLogicTest.cpp /Febuild\photo_test.exe /Fobuild\
build\photo_test.exe
cl /std:c++17 /EHsc /W4 /utf-8 Wetter\WeatherDirectorLogic.cpp Wetter\Tests\WeatherDirectorLogicTest.cpp ..\Aufgaben_3\Schwierigkeit\DifficultyLogic.cpp ..\Seil_Haken\CsvRows.cpp /Febuild\weather_test.exe /Fobuild\
build\weather_test.exe ..\..\Vorbereitung\Werte
```

Die Tests bekommen den Ordner mit den CSV-Dateien als Argument (`respawn_test` und `photo_test` brauchen keinen, `boss_test` zusätzlich
den Ordner mit `Strings_DE.csv`, `radio_director_test` nur diesen). Ohne Argument suchen sie `../../Vorbereitung/Werte` und `../../Vorbereitung/Texte`,
also passend, wenn man sie aus `Kollege/Aufgaben_5` startet.
