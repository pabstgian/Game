# Übergabe 6 an den Kollegen: Tageszeit, Naturgefahren, Funde, Lager, Gleitschirm, Seil-Reihenfolge, Abspann

**Für:** Kollege, ohne Unreal Engine
**Von:** Gian
**Stand:** Gian ist in Unreal bei Schritt 3.4 und macht als Nächstes Phase 4 bis 6 selbst. Übergabe 1 bis 4 sind gemergt. Übergabe 5 läuft bei dir.

---

## 0. Wichtig vorab

- **Nicht anfassen, das machen andere:**
  - alles aus Übergabe 5, also `Kollege/Aufgaben_5/`
  - alles aus `Vorbereitung/Auftrag_Claude_GitHub_1.md`, also `Kollege/Claude_1/`: Schaden und Heilung, Verbrauchsitems, Schneeblindheit, Fernglas, Story-Fortschritt, Tastenhinweise
- **Bestehende Schnittstellen nicht brechen.** Nichts umbenennen, keine Namensräume, neue Parameter nur mit Standardwert.
- **Vorhandenes wiederverwenden, nicht nachbauen:**
  - CSV lesen mit `Kollege/Seil_Haken/CsvRows.h`
  - Test-Hilfen: `TestUtil.h`, `ValueTables.h`, `Aufgaben_4/Tests/Tables.h`
  - Schwierigkeit und Spielerzahl: `Kollege/Aufgaben_3/Schwierigkeit/DifficultyLogic.h` (`ScaledCratePitons`, `ScaledCrateSupplies`, `BruechigerFels` usw.)
  - Kälte: `Kollege/Aufgaben_3/Kaelte/ColdLogic.h`
  - Abnutzung und kaputte Funde: `Kollege/Aufgaben_4/Abnutzung/WearLogic.h` (`BrokenFindWear`, `Roll`)
  - Haken: `Kollege/Seil_Haken/PitonLogic.h` (`ApplyFall`, `CanRemovePiton`)
  - Items: `Vorbereitung/Werte/DT_Items.csv`, Waffen: `DT_Waffen.csv`, Texte: `Vorbereitung/Texte/Strings_DE.csv`
- **Gleiche Regeln wie bisher:**
  - reines C++17, ohne Zustand testbar
  - Bezeichner Englisch, Zahlen als Konstanten oder CSV
  - ein Commit pro Teil, Commit-Nachricht auf Deutsch
  - kein Push auf den Hauptbranch, vorher `git merge origin/ccr-6b5cba73-4t0icb`
- **Ordner:** `Kollege/Aufgaben_6/<Teil>/` mit eigenem `run_tests.sh`.
- **Alle Zahlen sind Startwerte.** Wenn dir eine unsinnig vorkommt: so umsetzen und in der Rückmeldung nennen.
- **Reihenfolge = Wichtigkeit.** Bei Zeitmangel lieber A bis D sauber fertig.

| Teil | Inhalt | Schritt im Prompt | Ordner |
|---|---|---|---|
| A | Tageszeit und Sonne | 7.3, 10.6 | `Tageszeit/` |
| B | Naturgefahren: Steinschlag, Eisbruch, brüchiger Fels, Lawine, Beben | 10.1 bis 10.3 | `Naturgefahren/` |
| C | Funde der Expedition und riskante Funde | 11.7, 12.4 | `Funde/` |
| D | Biwakschachteln und Lager-Kiste | 6.3, 11 | `Lager/` |
| E | Gleitschirm | 8.14 | `Gleitschirm/` |
| F | Reihenfolge am Seil (Vorsteiger, Letzter) | 4.4 | `Seilreihenfolge/` |
| G | Abspann-Ablauf | 12.5 | `Abspann/` |

---

## Teil A: Tageszeit und Sonne

Aus dem Prompt und `Berg_Plan.md`: Die Tageszeit läuft (Morgen, Mittag, Abend, Nacht). Grundsätzlich ist es sonnig, Ereignisse wie der Sturm verdrängen die Sonne. Am Gipfel kommt man bei **Sonnenaufgang** an. Das Intro endet im Mondlicht, das Spiel beginnt kurz vor dem Morgengrauen.

### Regeln (Startwerte)
- **Uhrzeit** in Stunden, 0 bis unter 24.
- **1 Spieltag = 60 Minuten Echtzeit**, also 1 echte Sekunde = 24 Spielsekunden.
- **Start:** 04:30.
- **Sonnenhöhe** in Grad: zwischen 06:00 und 20:00 `40 × sin(π × (t − 6) / 14)`, sonst −10 (Nacht).
- **Phasen:** Nacht (vor 05:30 und ab 20:30), Morgengrauen (05:30 bis 06:30), Tag (06:30 bis 19:00), Abend (19:00 bis 20:30).
- **Sturm:** Sonne zählt als „nicht sichtbar“, die Uhrzeit läuft weiter.
- **Im Lager bis zum Morgen rasten:** nur wenn alle lebenden Spieler im Lager sind. Danach ist es 06:00, am selben Tag, wenn es vor 06:00 ist, sonst am nächsten Tag.
- **Gipfel:** Beim Erreichen des Gipfels wird die Zeit auf 05:50 gesetzt, damit der Sonnenaufgang kommt (Story).

### Schnittstelle (Vorschlag)
```cpp
enum class DayPhase { Night, Dawn, Day, Evening };
float AdvanceTime(float hours, float realSeconds);
float SunElevationDeg(float hours);
DayPhase PhaseAt(float hours);
bool  SunVisible(float hours, bool storm);
bool  CanSkipToMorning(const std::vector<bool>& aliveAtCamp, const std::vector<bool>& alive);
float SkipToMorning(float hours);   // gibt die neue Uhrzeit zurück
float SummitSunriseTime();          // 05:50
```

### Testfälle
| Test | Erwartung |
|---|---|
| Sonnenhöhe 13:00 | 40° |
| Sonnenhöhe 06:00 | 0° |
| Sonnenhöhe 09:30 | 28.28° |
| Sonnenhöhe 03:00 | −10° |
| Phase 06:00 / 12:00 / 19:30 / 22:00 | Morgengrauen / Tag / Abend / Nacht |
| 23.9 h + 60 echte Sekunden | 0.3 h (über Mitternacht) |
| Rasten ab 21:00 | 06:00 |
| Rasten ab 05:00 | 06:00 |
| Einer der Lebenden nicht im Lager | kein Rasten |
| Sturm um 13:00 | Sonne nicht sichtbar |

---

## Teil B: Naturgefahren (Auswirkungen)

Aus dem Prompt: Steinschlag mit Warnsignal (Helm bzw. Steinschlagschutz mindert Schaden), brüchige Griffe, Eisbrüche mit Knacken (Eisschrauben in brechendem Eis halten schlechter), Lawinen (festkrallen oder in Deckung, gesichert übersteht man), Beben (Wand zittert, Griffe lockern sich). **Wann** etwas passiert, regelt die Wetter-Regie (Übergabe 5, Teil I). Hier nur, **was passiert**.

### Regeln (Startwerte)
- **Steinschlag:** Warnung 2 s vorher. Ein Treffer macht 20 Schaden. Mit Steinschlagschutz `× 0.5` (Wert aus `DT_Items.csv`). In Deckung (Überhang) 0. Ohne Deckung trifft er mit 60 % Chance.
- **Brüchiger Fels:** Chance pro Griff, dass er bricht: 3 % × `BruechigerFels` (`DT_Schwierigkeit.csv`). Vorher 0.5 s Bröseln als Warnung.
- **Eisbruch:** Knacken 3 s vorher. Eine Eisschraube in brechendem Eis hält einen Sturz nur mit 50 % Chance.
- **Lawine:** Warnung 4 s, dauert 4 s.
  - Gesichert: hält. Der Haken wird belastet (ein `ApplyFall`).
  - Festgekrallt: kostet 16.7 Ausdauer pro Sekunde (`Festkrallen` aus `DT_Ausdauer.csv`) für die ganze Dauer. Reicht die Ausdauer nicht: mitgerissen.
  - Weder noch: mitgerissen.
  - Mitgerissen heisst 15 m Sturz. Was das bedeutet, rechnet Übergabe 5 Teil B.
- **Beben:** dauert 3 s. Wer weder gesichert ist noch sich festkrallt, rutscht mit 20 % Chance ab.

### Schnittstelle (Vorschlag)
```cpp
float RockfallDamage(bool hasHelmet, bool inCover);
bool  RockfallHits(bool inCover, float random01);
float BrittleHoldChance(const DifficultyRow& d);
float IceScrewHoldChance(bool iceBreaking);
enum class AvalancheResult { Holds, Swept };
AvalancheResult Avalanche(bool secured, bool clinging, float stamina, float& staminaAfter);
float QuakeSlipChance(bool secured, bool clinging);
```

### Testfälle
| Test | Erwartung |
|---|---|
| Steinschlag ohne Schutz / mit Schutz / in Deckung | 20 / 10 / 0 |
| Brüchiger Fels Normal / Expedition / Einsteiger | 0.03 / 0.045 / 0.021 |
| Eisschraube, Eis bricht / bricht nicht | 0.5 / 1.0 |
| Lawine, gesichert | hält |
| Lawine, festgekrallt, 70 Ausdauer | hält, danach 3.2 Ausdauer |
| Lawine, festgekrallt, 50 Ausdauer | mitgerissen |
| Lawine, weder noch | mitgerissen |
| Beben, frei hängend / gesichert / festgekrallt | 0.2 / 0 / 0 |

---

## Teil C: Funde der Expedition und riskante Funde

Aus dem Prompt und `Story_Texte.md`: Verschollene Expedition (Rucksäcke, Tagebuchseiten, Filmrollen), **Funde immer am selben Ort**. Riskante Funde abseits der Route haben bessere Beute. Man findet auch **kaputte** Ausrüstung, die erst nach der Reparatur im Lager richtig funktioniert.

### Neue CSV `Vorbereitung/Werte/DT_Funde.csv` (Startwerte)

Spalten: `Name,Ort,Hoehe,Inhalt1,Menge1,Inhalt2,Menge2,Inhalt3,Menge3,Kaputt,TextKey,Riskant`

| Name | Ort | Höhe | Inhalt | Kaputt | TextKey | Riskant |
|---|---|---|---|---|---|---|
| F01_Gisler | Leiche Gisler, untere Wand | 1750 | Haken 2, Altmetall 1, Verband 1 | false | TAGEBUCH_01 | false |
| F02_Band | alter Rucksack auf dem Band | 2050 | Kreide 1, Energieriegel 2 | false | TAGEBUCH_02 | false |
| F03_Ueberhang | unter einem Überhang | 2200 | FixseilRolle 1, Haken 3 | false | | true |
| F04_Hoehle | Rand des grossen Nests, Höhle | 2400 | Altmetall 3, Funkgeraet 1 | true | TAGEBUCH_03 | true |
| F05_Wolken | Felsband in der Wolkendecke | 2650 | Energieriegel 1, Verband 1 | false | TAGEBUCH_04 | false |
| F06_Zelt | Zelt von Hanna und Kälin, Gletscherterrasse | 2950 | Daunenjacke 1, Steigeisen 1, Thermoskanne 1 | true | TAGEBUCH_10 | false |
| F07_Spalte | Gletscherspalte | 3050 | Gleitschirm 1 | false | | true |
| F08_Beat | kleine Höhle obere Eiswand | 3600 | Altmetall 2, Flieger-Krallen 2 | false | TAGEBUCH_07 | false |
| F09_Biwak_Elias | Elias' leeres Biwak, Sturmzone | 4000 | Energieriegel 2, Funkgeraet 1 | false | NOTIZ_07 | false |
| F10_Grat | Wechte am Gipfelgrat | 4250 | Haken 4 | false | | true |

- Die Inhalte müssen in `DT_Items.csv` oder `DT_Waffen.csv` stehen, die TextKeys in `Strings_DE.csv`. Je ein Test dafür.
- Die Platzierung der Tagebuchseiten ist ein Entwurf. Gian kann sie später umstellen. Die Logik muss also nur mit der Tabelle arbeiten.

### Regeln
- **Ein Fund gibt seinen Inhalt einmal pro Team.** Danach ist er leer.
- **Kaputt = true:** Werkzeuge und Ausrüstung mit Abnutzung (Steigeisen, Waffen, Funkgerät, Messer, Seil) starten mit `BrokenFindWear` aus `DT_Abnutzung.csv`. Gibt es für ein Item keine Abnutzungszeile, ist es einfach normal.
- **TextKey** wird nur mitgeliefert. Was mit der Seite passiert (vorlesen, Rucksack), regelt der Story-Fortschritt im GitHub-Auftrag, nicht du.

### Schnittstelle (Vorschlag)
```cpp
struct FoundItem { std::string item; int amount; bool broken; float wear; };
struct FindResult { bool firstTime; std::vector<FoundItem> items; std::string textKey; };
FindResult OpenFind(const FindRow& find, const std::set<std::string>& openedByTeam,
                    const std::vector<WearRow>& wearRows);
```

### Testfälle
- F01 zum ersten Mal ergibt 3 Items und `TAGEBUCH_01`. Beim zweiten Mal leer, `firstTime` = false.
- F06 (kaputt): Steigeisen mit Abnutzung 0.9, Daunenjacke normal.
- Alle Inhalte und TextKeys sind bekannt.
- Riskante Funde sind genau F03, F04, F07, F10.

---

## Teil D: Biwakschachteln und Lager-Kiste

Aus dem Prompt: Biwakschachteln sind alte Blechunterkünfte mit Vorräten. **Einmal pro Lauf** kann man darin rasten: füllt die Ausdauer auf und wärmt, speichert aber nicht. Lager-Kiste: gemeinsame, **knappe** Kiste in jedem Lager, aus der das Team aufteilt. Was man nicht braucht, legt man hinein.

### Regeln (Startwerte)
- **Rasten in der Biwakschachtel:** einmal pro Schachtel und Team. Rasten dauert 30 s, danach Ausdauer 100 und Körperwärme +50 (höchstens 100). Kein Speichern.
- **Neue CSV `Vorbereitung/Werte/DT_Lagerkiste.csv`:** `Lager,Haken,Energieriegel,Verband,Kreide,FixseilRolle`

| Lager | Haken | Energieriegel | Verband | Kreide | FixseilRolle |
|---|---|---|---|---|---|
| 0 (Start) | 16 | 4 | 4 | 2 | 2 |
| 1 | 12 | 3 | 3 | 2 | 2 |
| 2 | 12 | 3 | 3 | 1 | 2 |
| 3 | 10 | 2 | 2 | 1 | 2 |
| 4 | 8 | 2 | 2 | 1 | 1 |

- **Schwierigkeit:** Haken mit `ScaledCratePitons`, alles andere mit `ScaledCrateSupplies` (Übergabe 3).
- **Spielerzahl:** vorerst keine Anpassung (noch nicht entschieden, in der Rückmeldung nennen).
- **Thermoskanne** wird im Lager wieder auf 3 Portionen gefüllt. Das macht der GitHub-Auftrag, hier nicht.
- **Hineinlegen:** Was ein Spieler in die Kiste legt, bleibt in **diesem** Lager.

### Schnittstelle (Vorschlag)
```cpp
bool  CanRestInShelter(const std::string& shelterId, const std::set<std::string>& usedByTeam);
struct RestResult { float stamina; float warmth; };
RestResult RestInShelter(float warmth);
ItemCounts CrateContents(const CrateRow& row, const DifficultyRow& d);
bool  TakeFromCrate(ItemCounts& crate, ItemCounts& inventory, const std::string& item, int amount);
void  PutIntoCrate(ItemCounts& crate, ItemCounts& inventory, const std::string& item, int amount);
```
`ItemCounts` ist schon in `Kollege/Aufgaben_4/Herstellen/CraftingLogic.h` definiert, bitte wiederverwenden.

### Testfälle
- Erste Rast in einer Schachtel: ja. Zweite Rast in derselben: nein. In einer anderen Schachtel: ja.
- Rast bei Wärme 40 ergibt 90, bei 70 ergibt 100.
- Lager 1 auf Expedition: 9 Haken, 2 Energieriegel.
- Lager 1 auf Einsteiger: 15 Haken.
- Mehr nehmen als da ist: false, nichts verändert.
- Hineinlegen und wieder nehmen ergibt denselben Stand.

---

## Teil E: Gleitschirm (8.14)

Aus dem Prompt: selten und wertvoll. Bei einem Sturz öffnen und zu einer anderen Stelle der Wand gleiten. Wind beeinflusst den Flug.

### Regeln (Startwerte)
- **Öffnen:** frühestens nach 6 m freiem Fall **und** mit mindestens 20 m Luft darunter.
- **Flug:** sinkt 2 m/s, fliegt 12 m/s vorwärts. Rückenwind addiert, Gegenwind subtrahiert (höchstens bis 0).
- **Landung:** nur auf Vorsprung oder Boden. Trifft man die Wand: 20 Schaden, Schirm kaputt (Abnutzung 1.0).
- **Wiederverwendbar.** Zusammenlegen dauert 60 s und geht nur im Lager.

### Schnittstelle (Vorschlag)
```cpp
bool  CanOpenGlider(float freeFallM, float clearanceBelowM);
float GlideTime(float heightM);
float GlideDistance(float heightM, float windAlongMps);
float WallImpactDamage();
bool  CanRepackGlider(bool inCamp);
```

### Testfälle
| Test | Erwartung |
|---|---|
| 5 m freier Fall | nicht öffnen |
| 8 m freier Fall, 15 m Luft | nicht öffnen |
| 8 m freier Fall, 30 m Luft | öffnen |
| 120 m Höhe | 60 s Flug |
| 120 m, kein Wind / 3 m/s Rückenwind / 3 m/s Gegenwind | 720 m / 900 m / 540 m |
| Gegenwind 15 m/s | 0 m vorwärts |

---

## Teil F: Reihenfolge am Seil (4.4)

Aus dem Prompt: Der **Letzte** in der Seilschaft kann Haken wieder ausschlagen (`CanRemovePiton(isLastInRope)` aus Übergabe 1). Dafür muss das Spiel wissen, wer der Erste (Vorsteiger) und wer der Letzte ist.

### Regeln
- Reihenfolge nach Höhe: der **Höchste** ist Vorsteiger, der **Tiefste** ist der Letzte.
- Gleiche Höhe: der mit dem **höheren Platz am Seil** (Index) gilt als weiter hinten.
- Allein (Solo-Test): man ist gleichzeitig Vorsteiger und Letzter.
- Tote Spieler zählen nicht.

### Schnittstelle (Vorschlag)
```cpp
int  LeaderIndex(const std::vector<float>& heights, const std::vector<bool>& alive);
int  LastIndex(const std::vector<float>& heights, const std::vector<bool>& alive);
bool IsLastInRope(int playerIndex, const std::vector<float>& heights, const std::vector<bool>& alive);
```

### Testfälle
- Höhen {120, 115, 108}: Vorsteiger 0, Letzter 2.
- Höhen {100, 100}: Letzter ist Index 1.
- Höhen {120, 115, 108}, Spieler 2 tot: Letzter ist 1.
- Nur ein Spieler: Vorsteiger = Letzter = 0.
- Niemand lebt: −1.

---

## Teil G: Abspann-Ablauf (12.5)

Aus `Story_Texte.md`: Die eigene Figur steht oben, die Kamera zieht weg, „Expedition abgeschlossen“ erscheint, dann laufen die Fotos (automatische und eigene), zum Schluss das neue Funksignal (`ABSPANN_01`).

### Regeln (Startwerte)
- **Ablauf:** Kamera zieht weg (20 s), Titel (5 s, Text-Key `ABSPANN_TITEL`, den legt Gian später in `Strings_DE.csv` an), Fotos, Funksignal `ABSPANN_01` (10 s).
- **Fotos:** alle automatischen (die Auswahl macht Übergabe 5 Teil H) und alle eigenen, gemischt und **nach Zeit** sortiert. 3 s pro Foto.
- **Eigene Fotos höchstens 30.** Bei mehr: die letzten 30.

### Schnittstelle (Vorschlag)
```cpp
struct CreditsPhoto { float time; bool own; std::string id; };
struct CreditsStep { std::string type; float duration; std::string key; };   // type: Zoom, Title, Photo, Radio
std::vector<CreditsStep> BuildCredits(const std::vector<CreditsPhoto>& autoPhotos,
                                      const std::vector<CreditsPhoto>& ownPhotos);
float TotalDuration(const std::vector<CreditsStep>& steps);
```

### Testfälle
- 24 automatische und 10 eigene Fotos: 34 Foto-Schritte, Gesamtdauer 20 + 5 + 34 × 3 + 10 = 137 s.
- 40 eigene Fotos: nur die letzten 30.
- Fotos sind nach Zeit sortiert, eigene und automatische gemischt.
- Ohne Fotos: Zoom, Titel, Funk, 35 s.
- Reihenfolge immer Zoom, Titel, Fotos, Funk.

---

## Was du zurückmeldest

Wie bisher in `Kollege/Aufgaben_6/Rueckmeldung.md`:
1. Dateien und Commits pro Teil
2. Tests mit Ausgabe
3. Annahmen
4. Offene Fragen
5. Was du nicht geschafft hast und warum
