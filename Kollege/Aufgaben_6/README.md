# Übergabe 6: Tageszeit, Naturgefahren, Funde, Lager, Gleitschirm, Seil-Reihenfolge, Abspann

Logik für SEILSCHAFT, ohne Unreal Engine. Reines C++17, keine fremden Bibliotheken.
Aufgabe und Regeln: `Vorbereitung/Uebergabe_Kollege_6.md`. Gleicher Aufbau wie `Kollege/Aufgaben_4/`.
Nichts hier bindet etwas aus `Kollege/Aufgaben_5/` ein: Übergabe 6 baut und testet auch ohne Übergabe 5.

| Datei | Inhalt | Schritt |
|---|---|---|
| `Tageszeit/DayTimeLogic.h` / `.cpp` | Uhrzeit, Sonnenhöhe, Tagesphasen, Rasten bis zum Morgen, Gipfel um 05:50 | 7.3, 10.6 |
| `Tageszeit/Tests/DayTimeLogicTest.cpp` | Tests | |
| `Naturgefahren/NaturalHazardLogic.h` / `.cpp` | Steinschlag, brüchiger Fels, Eisbruch, Lawine, Beben: was passiert | 10.1 bis 10.3 |
| `Naturgefahren/Tests/NaturalHazardLogicTest.cpp` | Tests mit `DT_Schwierigkeit.csv`, `DT_Items.csv`, `DT_Ausdauer.csv` und echten Haken | |
| `Funde/FindLogic.h` / `.cpp` | Funde der Expedition öffnen: einmal pro Team, kaputte Ausrüstung, Text-Key | 11.7, 12.4 |
| `Funde/Tests/FindLogicTest.cpp` | Tests mit `DT_Funde.csv`, Inhalte gegen `DT_Items.csv`/`DT_Waffen.csv`, Keys gegen `Strings_DE.csv` | |
| `Lager/CampLogic.h` / `.cpp` | Biwakschachtel (einmal pro Team rasten), Lager-Kiste: Inhalt, nehmen, hineinlegen | 6.3, 11 |
| `Lager/Tests/CampLogicTest.cpp` | Tests mit `DT_Lagerkiste.csv` und `DT_Schwierigkeit.csv` | |
| `Gleitschirm/GliderLogic.h` / `.cpp` | Gleitschirm öffnen, Flugzeit und -strecke mit Wind, Landung, Zusammenlegen | 8.14 |
| `Gleitschirm/Tests/GliderLogicTest.cpp` | Tests | |
| `Seilreihenfolge/RopeOrderLogic.h` / `.cpp` | Vorsteiger und Letzter am Seil (für `CanRemovePiton`) | 4.4 |
| `Seilreihenfolge/Tests/RopeOrderLogicTest.cpp` | Tests, zusammen mit `CanRemovePiton` | |
| `Abspann/CreditsLogic.h` / `.cpp` | Abspann-Ablauf: Kamera, Titel, Fotos nach Zeit, Funksignal | 12.5 |
| `Abspann/Tests/CreditsLogicTest.cpp` | Tests, Keys gegen `Strings_DE.csv` | |
| `Tests/Tables.h` | Test-Hilfe: liest `DT_Funde.csv`, `DT_Lagerkiste.csv` und die Keys aus `Strings_DE.csv` | |
| `run_tests.sh` | Baut und startet alle Tests | |
| `Rueckmeldung.md` | Rückmeldung an Gian: Commits, Tests, Annahmen, offene Fragen | |

Dazu (ausserhalb dieses Ordners): `Vorbereitung/Werte/DT_Funde.csv` und `DT_Lagerkiste.csv` (neu, Regeln in
`Vorbereitung/Werte/README.md`) und in `Kollege/Seil_Haken/CsvRows.h` die Zeilen `FindRow` und `CrateRow` mit
`ParseFindRow` und `ParseCrateRow` (nur dazugekommen, nichts geändert).

Alle einstellbaren Werte stehen als `constexpr` oben in den Headern.

## Einbau in Unreal (kurz)

**Tageszeit:** Die Uhr einmal stellen (Start `kStartTimeH` = 04:30) und dann `AdvanceTime(gestellteUhrzeit,
SekundenSeitdem)` rechnen statt in jedem Bild `AdvanceTime(t, DeltaTime)`, sonst summiert sich die Float-Rundung. Die
Sekunden seit dem Stellen als `double` zählen (z.B. `GetWorld()->GetTimeSeconds()` minus Zeitpunkt des Stellens) und
erst beim Aufruf in `float` wandeln. `SunElevationDeg` gibt die Sonnenhöhe für das Directional Light (auch für die
Schneeblindheit von `Kollege/Claude_1/`), `SunVisible(t, sturm)` ob die Sonne scheint. Rasten im Lager:
`CanSkipToMorning(imLager, lebt)`, dann `SkipToMorning` (06:00); `SkipEndsNextDay` und `HoursUntilMorning` sagen, ob
ein neuer Tag beginnt und wie viele Stunden vergangen sind. Am Gipfel die Uhr auf `SummitSunriseTime()` stellen.

**Naturgefahren:** Wann etwas passiert, entscheidet die Wetter-Regie. Hier steht nur, was passiert. Zufall kommt von
aussen (`FMath::FRand()`), z.B. `RockfallHits(inDeckung, zufall)` und dann `RockfallDamage(steinschlagschutz,
inDeckung, faktor)` mit dem Schutz-Faktor aus `DT_Items.csv` (ohne Faktor gilt 0.5). Lawine: `Avalanche(gesichert,
festgekrallt, ausdauer, ausdauerDanach)`. Gesichert belastet sie den Haken (`AvalanchePiton`), mitgerissen heisst ein
Sturz von `AvalancheFallDistanceM` (15 m), den die Sturz-Logik von Übergabe 5 weiterrechnet. Alle Funktionen sind ohne
Zustand, also kann sie auch der Endgegner auslösen. Der Header bindet `Seil_Haken/RopeLogic.h` ein (nur für
`kClingCostPerSec`), `RopeLogic.cpp` muss nicht mitgebaut werden.

**Funde:** Pro Team (auf dem Server) ein `std::set<std::string>` mit den geöffneten Funden. `OpenFind(zeile,
geoeffnet, abnutzung, waffenNamen)` gibt Items und Text-Key, danach `MarkFindOpened`. Items und Text-Key nur
verteilen, wenn `MarkFindOpened` true liefert, sonst bekommt das Team sie doppelt, wenn zwei gleichzeitig öffnen. Was
mit dem Text-Key passiert, regelt der Story-Fortschritt (`Kollege/Claude_1/`).

**Lager:** Pro Team ein `std::set<std::string>` mit den benutzten Biwakschachteln (`CanRestInShelter`,
`MarkShelterUsed`, `RestInShelter`). Die Schachtel erst nach der ganzen Rast (`kShelterRestDurationS`, 30 s ohne
Abbruch) als benutzt merken. Die Kisten aller Lager zu Beginn mit `InitialCampCrates(zeilen, schwierigkeit)` bauen,
dann pro Lager `TakeFromCrate` und `PutIntoCrate`. Inventarplätze und Gewicht prüft `InventoryLogic`
(`Kollege/Aufgaben_2/`).

**Gleitschirm:** `CanOpenGlider(freierFall, luftDarunter, zusammengelegt, abnutzung)`, im Flug
`GlideForwardSpeed(wind)` pro Bild, `LandGlider(fläche, abnutzung)` bei der Landung. Danach erst im Lager wieder
zusammenlegen (`CanRepackGlider`, `kGliderRepackTimeS`).

**Seil-Reihenfolge:** `IsLastInRope(spieler, hoehen, lebt)` an `CanRemovePiton` aus `Kollege/Seil_Haken/` geben.

**Abspann:** `BuildCredits(automatische, eigene)` gibt die Schritte. Mit `CreditsStepAt(schritte, sekunden)` reicht
ein einziger Timer für den ganzen Abspann. Die automatischen Fotos wählt Übergabe 5 (Teil H) aus.

## Visual Studio (ohne run_tests.sh)

In der „Developer Command Prompt“ aus `Kollege\Aufgaben_6`:

```
cl /std:c++17 /EHsc /W4 Tageszeit\DayTimeLogic.cpp Tageszeit\Tests\DayTimeLogicTest.cpp /Fe:build\daytime_test.exe
cl /std:c++17 /EHsc /W4 Naturgefahren\NaturalHazardLogic.cpp Naturgefahren\Tests\NaturalHazardLogicTest.cpp ..\Aufgaben_4\Abnutzung\WearLogic.cpp ..\Seil_Haken\PitonLogic.cpp ..\Aufgaben_3\Schwierigkeit\DifficultyLogic.cpp ..\Seil_Haken\CsvRows.cpp /Fe:build\natural_hazard_test.exe
cl /std:c++17 /EHsc /W4 Funde\FindLogic.cpp Funde\Tests\FindLogicTest.cpp ..\Aufgaben_4\Abnutzung\WearLogic.cpp ..\Aufgaben_3\Texte\UnrealStrings.cpp ..\Seil_Haken\CsvRows.cpp /Fe:build\find_test.exe
cl /std:c++17 /EHsc /W4 Lager\CampLogic.cpp Lager\Tests\CampLogicTest.cpp ..\Aufgaben_4\Herstellen\CraftingLogic.cpp ..\Aufgaben_3\Schwierigkeit\DifficultyLogic.cpp ..\Seil_Haken\CsvRows.cpp /Fe:build\camp_test.exe
cl /std:c++17 /EHsc /W4 Gleitschirm\GliderLogic.cpp Gleitschirm\Tests\GliderLogicTest.cpp ..\Seil_Haken\CsvRows.cpp /Fe:build\glider_test.exe
cl /std:c++17 /EHsc /W4 Seilreihenfolge\RopeOrderLogic.cpp Seilreihenfolge\Tests\RopeOrderLogicTest.cpp ..\Seil_Haken\PitonLogic.cpp /Fe:build\rope_order_test.exe
cl /std:c++17 /EHsc /W4 Abspann\CreditsLogic.cpp Abspann\Tests\CreditsLogicTest.cpp ..\Aufgaben_3\Texte\UnrealStrings.cpp ..\Seil_Haken\CsvRows.cpp /Fe:build\credits_test.exe
```

Dann z.B. `build\find_test.exe ..\..\Vorbereitung\Werte ..\..\Vorbereitung\Texte`.
