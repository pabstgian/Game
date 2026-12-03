# Übergabe 5 an den Kollegen: die grosse Runde

**Für:** Kollege, ohne Unreal Engine
**Von:** Gian
**Stand:** Gians lokale Session ist bei **Schritt 3.2** (Seil begrenzt den Abstand) und baut deine `RopeLogic` gerade in Unreal ein. Übergabe 1 bis 4 und die Korrekturen danach sind im Hauptbranch `ccr-6b5cba73-4t0icb`, alle 435 Tests bestehen.

---

## 0. Wichtig vorab

- **Bestehende Schnittstellen nicht brechen.** Gian baut `RopeLogic`, `PitonLogic` und die CSV-Parser gerade ein. Neue Parameter nur mit Standardwert, nichts umbenennen, nichts in einen Namensraum verschieben.
- **Reihenfolge = Wichtigkeit.** A bis C braucht Gian in den nächsten Schritten (3.3 bis 6.4). D bis I kommen später. Wenn die Zeit knapp ist: lieber A bis E sauber als alles halb.
- **Gleiche Regeln wie bisher:** reines C++17, ohne Zustand testbar, Bezeichner Englisch, Zahlen in CSV oder als Konstanten oben in der Datei, ein Commit pro Teil, Commit-Nachricht auf Deutsch, kein Push auf den Hauptbranch. Vorher `git merge origin/ccr-6b5cba73-4t0icb`.
- **Neue Ordner:** `Kollege/Aufgaben_5/<Teil>/`, eigenes `run_tests.sh`.
- **Alle neuen Zahlen sind Startwerte.** Wenn dir eine Zahl unsinnig vorkommt, setz sie trotzdem so um und schreib es in die Rückmeldung.

| Teil | Inhalt | Schritt im Prompt | Ordner |
|---|---|---|---|
| A | Offene Punkte aus Übergabe 1 (Haken) | 4.1, 4.4 | bestehend: `Kollege/Seil_Haken/` |
| B | Sturz, Halten, Hochziehen, Seil kappen | 3.3, 3.4, 4.2 | `Sturz/` |
| C | Fixseil, Steigklemme, Respawn im Lager | 6.2, 6.4 | `Fixseil_Respawn/` |
| D | Harpunen-Leine und Enterhaken | 8.6, 8.7 | `Leine/` |
| E | Gegner: Werte, Verhalten, Beute, Nester | 9.1 bis 9.5 | `Gegner/` |
| F | Endkampf: Stufen, Angriffe, Flucht | 13.1 bis 13.4 | `Endkampf/` |
| G | Funk-Regie: wann Elias funkt | 12.2 | `Funk_Regie/` |
| H | Automatische Fotos | 8.10 | `Fotos/` |
| I | Wetter-Regie (optional) | 10.6 | `Wetter/` |

---

## Teil A: Offene Punkte aus Übergabe 1 (Haken)

Deine Fragen aus der ersten Rückmeldung, Gians Antworten:

1. **`CanPlacePiton`:** Du hattest recht. Setzen braucht **mindestens 1 Haken im Vorrat** (`pitonsHeld > 0`) und Fels oder Riss. Neue Funktion `bool CanTakePiton(int pitonsHeld)` für das Ausschlagen: nur wenn `pitonsHeld < kMaxPitonsPerPerson`.
2. **Der letzte Sturz:** Der Haken **fängt den Sturz noch auf**, der ihn auf 0 bringt, und ist danach weg. Neue Funktion `bool PitonHoldsFall(const Piton& before)`: true, wenn `before.fallsLeft >= 1`.
3. **Brüchiger Fels:** dort hält ein Haken **immer nur 1 Sturz**. `NewPiton(float random01, bool brittleRock = false)`, mit Standardwert, damit Gians Aufrufe weiter gehen.
4. **Namensraum:** **nicht jetzt.** Gian baut die Logik gerade ein.

Tests anpassen: `CanPlacePiton(8, true)` ist jetzt **true**, `CanPlacePiton(0, true)` **false**. Bitte in der Rückmeldung auflisten, welche alten Tests du geändert hast.

---

## Teil B: Sturz, Halten, Hochziehen, Seil kappen

Aus dem Prompt: Fällt jemand, spannt sich das Seil und reisst die anderen mit. Wer die Taste hält, krallt sich fest (16.7 Ausdauer pro Sekunde, `DT_Ausdauer.csv`). Haken mit Zwischensicherung fangen Stürze, die Fallhöhe ist etwa **doppelt so gross wie der Abstand über dem letzten Haken**. Hochziehen durch den Oberen oder selbst am Seil hochklettern. Seil kappen mit dem Messer.

### Regeln (Startwerte)
- **Fixpunkt** = letzter Haken mit eingehängtem Seil oder, ohne Haken, der sichernde Mitspieler.
- **Fallhöhe** = 2 × Höhe über dem Fixpunkt + Schlappseil. Liegt man **unter** dem Fixpunkt (Nachsteiger), nur das Schlappseil.
- **Sturz-Stärke:** leicht unter 3 m, mittel 3 bis 8 m, **hart ab 8 m**. „Hart“ zählt für die Seil-Abnutzung aus Übergabe 4.
- **Halten ohne Haken:** Der Haltende braucht sofort Ausdauer: leicht 5, mittel 15, hart 30. Hat er weniger und ist nicht gesichert, wird er **mitgerissen**. Gesichert (am Haken) hält er immer, die Kosten fallen trotzdem an.
- **Schaden**, wenn das Seil **nicht** fängt (Aufprall auf Boden oder Vorsprung): `max(0, (Fallhöhe − 4) × 5)`, Spieler haben 100 Leben. Ein **harter**, aber gehaltener Sturz macht 5 Schaden.
- **Notfallschirm:** öffnet ab 6 m freiem Fall, dann kein Aufprall-Schaden.
- **Hochziehen** eines Kameraden: 0.4 m/s, kostet 8 pro Sekunde (`Hochziehen_Kamerad`), nur gesichert oder auf Vorsprung.
- **Selbst am Seil hochklettern:** 0.6 m/s, kostet 1.2 pro Sekunde.
- **Seil kappen:** 2 Sekunden × `KnifeCutTimeFactor` (Abnutzung des Messers).

### Schnittstelle (Vorschlag, Namen frei)
```cpp
enum class FallSeverity { Light, Medium, Hard };
float FallDistance(float heightAboveAnchorM, float slackM);
FallSeverity ClassifyFall(float fallDistanceM);
float CatchStaminaCost(FallSeverity s);
bool  PartnerHolds(float partnerStamina, bool partnerSecured, FallSeverity s);
float ImpactDamage(float freeFallM, bool parachuteOpened);
float CaughtFallDamage(FallSeverity s);
bool  ParachuteCanOpen(float freeFallM);
bool  CanPullUp(bool pullerSecured);
float PullUpTime(float distanceM);
float ClimbRopeTime(float distanceM);
float CutRopeTime(float knifeCutTimeFactor);
```

### Testfälle
| Test | Erwartung |
|---|---|
| 3 m über dem Haken, 0.5 m Schlappseil | Fallhöhe 6.5 m, mittel |
| 5 m über dem Fixpunkt | 10 m, hart |
| 2 m **unter** dem Fixpunkt, 1 m Schlappseil | 1 m, leicht |
| Hart, Partner 20 Ausdauer, ungesichert | mitgerissen |
| Hart, Partner 20 Ausdauer, gesichert | hält |
| Aufprall nach 10 m | 30 Schaden |
| Aufprall nach 24 m | 100 Schaden |
| Aufprall nach 10 m mit Schirm | 0 |
| Schirm nach 5 m freiem Fall | kann nicht öffnen |
| Hochziehen 10 m | 25 s |
| Seil kappen, Messer neu / ganz abgenutzt | 2 s / 6 s |

---

## Teil C: Fixseil, Steigklemme, Respawn im Lager

### Fixseil und Steigklemme (6.4)
- Eine **Fixseil-Rolle** ist 50 m lang (Item `FixseilRolle` in `DT_Items.csv`). Verankern braucht **1 Haken** und geht nur gesichert oder auf einem Vorsprung.
- Mit der **Steigklemme** steigt man **dreimal so schnell** wie beim Klettern: Klettern 0.5 m/s, also 1.5 m/s. Kosten 1 Ausdauer pro Sekunde (`Steigklemme`).
- Fixseile lassen sich aneinanderhängen. Die Gesamtlänge ist dann die Summe.
- Ziel aus dem Prompt: Ein Abgestürzter ist **in unter 1 Minute** zurück beim Team.

```cpp
bool  CanAnchorFixedRope(bool secured, int pitonsHeld);
float AscenderTime(float distanceM);
float FixedRopeLength(int rolls);
bool  BackWithinAMinute(float distanceM);   // AscenderTime < 60 s
```
Tests: 60 m mit Steigklemme ergibt 40 s, also true. 120 m ergibt 80 s, also false. Verankern ohne Haken geht nicht.

### Respawn im Lager (6.2)
Aus dem Prompt: Wer stirbt, taucht im **letzten Lager** auf. Er kann zum Team aufsteigen oder warten, bis das Team das **nächste Lager** erreicht, und dort einsteigen. Stirbt das **ganze Team**, beginnen alle im letzten Lager. Respawn gibt es auf allen Stufen.

Lager sind durchnummeriert: 0 = Start, 1 bis 4 = Lager I bis IV.
```cpp
int  TeamLastCamp(const std::vector<int>& highestCampPerPlayer);   // höchstes Lager, das jemand im Team erreicht hat
int  RespawnCamp(int teamLastCamp);
bool TeamWiped(const std::vector<bool>& alive);
int  WaitingPlayerJoinCamp(int teamLastCampNow);                    // wer wartet, steigt im aktuell letzten Lager ein
```
Tests: Spieler haben die Lager {1, 2, 2} erreicht, also respawnt man in Lager 2. Alle tot ergibt `TeamWiped` true. Leere Liste ergibt Lager 0.

---

## Teil D: Harpunen-Leine und Enterhaken (8.6, 8.7)

Aus dem Prompt: Zwei Schüsse spannen eine Leine von **höchstens 30 m**, **nur in Fels** (im Eis braucht es eine Eisspitze, die gibt es noch nicht). Sie trägt **höchstens 2 Spieler**, bei 3 reisst sie. Nutzen: Seilrutsche (abwärts, Hände belegt), Quergang (hangeln), Brücke, Pendelpunkt. Bolzen sind knapp und lassen sich zurückholen.

### Regeln (Startwerte)
- **Seilrutsche:** Gefälle mehr als 10°, 6 m/s, keine Ausdauer, man kann nicht schiessen.
- **Quergang:** Gefälle zwischen −10° und +10°, 1 m/s, 4 Ausdauer pro Sekunde.
- **Aufwärts** (mehr als 10° Steigung): nicht nutzbar.
- **Bolzen:** höchstens 6 im Vorrat, zurückholen in 2 m Nähe.
- **Enterhaken:** Reichweite 15 m, nur zu einem Vorsprung, Zug 4 m/s, kostet einmalig 5 Ausdauer.

```cpp
enum class LineUse { Zipline, Traverse, Unusable };
bool    CanSpanLine(float distanceM, bool anchorAIsRock, bool anchorBIsRock);
bool    LineHolds(int playersOnLine);
LineUse ClassifyLine(float slopeDegrees);     // positiv = abwärts
float   LineTravelTime(float lengthM, LineUse use);
bool    CanRetrieveBolt(float distanceM, int boltsHeld);
bool    CanGrapple(float distanceM, bool targetIsLedge);
float   GrappleTime(float distanceM);
```
Tests: 30 m in Fels: ja. 31 m: nein. Eis an einem Ende: nein. 3 Spieler: reisst. 20° abwärts ergibt eine Rutsche, 30 m in 5 s. 0° ergibt einen Quergang, 30 m in 30 s. 20° aufwärts ist nicht nutzbar.

---

## Teil E: Gegner (9.1 bis 9.5)

Aus dem Prompt und `Kreaturen_Entwuerfe.md`:
- **Sturzflieger:** kreist, warnt mit einem Schrei, stürzt herab, packt Spieler und reisst sie von der Wand. Im Anflug abschiessbar, flieht vor der Signalpistole.
- **Felskrabbler:** tarnt sich als Griff, stösst Spieler weg, zerstört Griffe. Mit der Harpune von der Wand ziehbar.
- **Seilnager:** nagt an Seil, Fixseil und Leine. Wird zu lange genagt, reisst das Seil. Mit Seilschutz halber Schaden.
- **Nester:** spawnen Gegner, bis sie zerstört sind. Danach plünderbar.

Alle sind von derselben violetten Substanz befallen. Das ist für die Logik egal, nur zur Einordnung.

### Neue CSV: `Vorbereitung/Werte/DT_Gegner.csv` (Startwerte)

| Name | Leben | Schaden | Tempo | Wahrnehmung | Angriffsabstand | Beute1 | Min1 | Max1 | Beute2 | Min2 | Max2 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Sturzflieger | 60 | 15 | 18 | 60 | 3 | Flieger-Federn | 1 | 3 | Flieger-Krallen | 0 | 1 |
| Felskrabbler | 90 | 10 | 1.5 | 8 | 1.5 | Krabbler-Panzer | 1 | 1 | | 0 | 0 |
| Seilnager | 25 | 1 | 2 | 20 | 0.5 | Seilnager-Fell | 1 | 1 | | 0 | 0 |
| Nest | 200 | 0 | 0 | 30 | 0 | Altmetall | 1 | 3 | | 0 | 0 |

- `Tempo` in m/s (Sturzflieger: Sturzflug), `Wahrnehmung` und `Angriffsabstand` in m.
- Seilnager: `Schaden` = Seil-Schaden pro Sekunde Nagen. Ein Seil reisst bei **10 Seil-Schaden**, Seilschutz halbiert.
- Beutenamen müssen in `DT_Items.csv` stehen (ein Test prüft das, wie bei den Rezepten).

### Verhalten als Zustandsautomaten

Pro Gegner eine Funktion `Next(state, inputs, dt) -> state`. Der Zustand enthält die Timer, `inputs` ist, was das Spiel meldet.

**Sturzflieger:** `Circling → Warning (Schrei, 1.5 s) → Diving → Grabbing (trägt 2 s, lässt dann los) → Circling`.
- Getroffen im Sturzflug: `Stunned` für 2 s, dann `Circling`.
- Signalpistole in 20 m Nähe: `Fleeing` für 8 s.
- Nach einem Angriff 10 s Pause, bevor er wieder warnen darf.

**Felskrabbler:** `Hidden → Revealed` (wenn ein Spieler ihn greift oder näher als 1 m ist) `→ Attacking` (stösst, zerstört den Griff) `→ Retreating` (3 s zurück in den Spalt) `→ Hidden`. Harpune trifft: `PulledOff`, dann tot.

**Seilnager:** `Approaching → Gnawing` (Seil-Schaden pro Sekunde) `→ Fleeing` (bei Treffer, Messer oder Signalpistole).
- Eine Funktion `RopeDamageAfter(seconds, hasRopeProtector)`.
- Eine Funktion `RopeSnaps(totalRopeDamage)`.

**Nest:** spawnt alle 20 s einen Gegner, höchstens 3 gleichzeitig aktiv. Zerstört heisst kein Spawn mehr, Beute freigegeben.

**Beute:** `LootAmount(min, max, random01)` = min + floor(random01 × (max − min + 1)), höchstens max.

**Skalierung:** Leben und Schaden mit `ScaledEnemyHealth`/`ScaledEnemyDamage` aus Übergabe 3 (Schwierigkeit und Spielerzahl), nicht neu bauen.

### Testfälle (Auswahl)
| Test | Erwartung |
|---|---|
| Sturzflieger sieht Ziel in 50 m, Pause vorbei | Circling → Warning |
| Warning nach 1.5 s | Diving |
| Diving, getroffen | Stunned |
| Signalpistole in 15 m | Fleeing |
| Felskrabbler, Spieler greift ihn | Revealed |
| Seilnager 10 s Nagen ohne Schutz | Seil reisst |
| gleich, mit Seilschutz | Seil hält (5 Schaden) |
| Nest, 2 aktiv, 20 s vorbei | spawnt |
| Nest, 3 aktiv | spawnt nicht |
| Beute 1 bis 3, random 0.0 / 0.5 / 0.99 | 1 / 2 / 3 |
| Sturzflieger auf Expedition mit 4 Spielern | 60 × 1.25 × 1.3 = 97.5 Leben |

---

## Teil F: Endkampf (13.1 bis 13.4)

Aus dem Prompt (Story): Elias wird am Gipfel übernommen. **5 klare Stufen, nicht fliessend.** Nach einer einstellbaren Zahl Treffer schreit er auf und verwandelt sich in die nächste Stufe. Stufe 4 ist viel grösser, Stufe 5 am stärksten. Nach einer Weile in Stufe 5 und weiteren Treffern **flieht** er mit den Sturzfliegern. Zwischen den Stufen kommt er kurz zu sich (5 Voicelines). Mit der Harpune kann man ihn kurz an den Fels nageln, dann ist er verwundbar.

### Regeln (Startwerte)
- **Treffer pro Stufe:** 8, mal `GegnerLeben` aus `DT_Spielerzahl.csv`, gerundet.
- **Stufenwechsel:** Aufschrei, 2 s unverwundbar, dann ein **„zu sich kommen“-Moment** von 4 s mit der nächsten Voiceline (`VOICELINE_01` bis `_05` aus `Strings_DE.csv`, der Reihe nach, jede nur einmal).
- **Festgenagelt** (Harpune): 5 s, Treffer zählen **doppelt**.
- **Flucht:** in Stufe 5, frühestens nach 60 s **und** mindestens 8 Treffern in Stufe 5.
- **Grösse:** Stufe 1 bis 5 = 1.0 / 1.1 / 1.25 / 1.5 / 2.0.
- **Angriffe pro Stufe** (kommen dazu, bleiben):

| Stufe | neu dazu |
|---|---|
| 1 | Haken ausschlagen, falsche Funkstimmen |
| 2 | Seil angreifen |
| 3 | Sturzflieger und andere Kreaturen rufen |
| 4 | Lawinen und Beben |
| 5 | alle Angriffe, schneller (Abklingzeiten × 0.6) |

```cpp
enum class BossAttack { RemovePitons, FakeRadioVoices, AttackRope, SummonCreatures, AvalancheQuake };
struct BossState { int stage; int hitsInStage; float timeInStage; float invulnerableFor; float lucidFor; int voicelinesUsed; float pinnedFor; bool fled; };
BossState BossOnHit(BossState s, int hitsPerStage);
BossState BossTick(BossState s, float dt);
BossState BossPinned(BossState s);
std::vector<BossAttack> AvailableAttacks(int stage);
float BossScale(int stage);
float AttackCooldownFactor(int stage);
std::string CurrentVoicelineKey(const BossState& s);   // leer, wenn gerade kein Moment
```
Tests:
- 8 Treffer in Stufe 1 ergeben Stufe 2 und 2 s Unverwundbarkeit.
- Treffer während der Unverwundbarkeit zählen nicht.
- Festgenagelt zählt ein Treffer als 2.
- Stufe 5 flieht nach 30 s noch nicht, nach 60 s mit 8 Treffern schon.
- In Stufe 3 sind 4 Angriffe verfügbar.
- Die Voicelines kommen der Reihe nach, jede einmal.

---

## Teil G: Funk-Regie (12.2)

Aus dem Prompt und `Story_Texte.md`: Elias funkt an **bestimmten Stellen**, beim **Erreichen eines Lagers** und manchmal **zufällig**. Seine Stimme kippt, je höher man ist (Höhe 1 bis 5). Die Sätze stehen mit Keys in `Vorbereitung/Texte/Strings_DE.csv` (`FUNK_H1_01` …, `FUNK_LAGER_01` bis `_04`, `FUNK_ZUFALL_UNTEN/MITTE/OBEN_xx`).

### Regeln (Startwerte, Höhen aus `Berg_Plan.md`)
| Funk-Höhe | Meter |
|---|---|
| 1 | unter 2300 |
| 2 | 2300 bis 2800 (Höhle, Wolkendecke) |
| 3 | 2800 bis 3400 |
| 4 | 3400 bis 4100 |
| 5 | ab 4100 |

- **Stellen:** Gian setzt in Unreal Auslöser. Beim Betreten kommt der **nächste noch nicht gespielte** Satz der aktuellen Höhe (`FUNK_H{n}_xx` in Reihenfolge). Varianten und Drohungen (`FUNK_H4_03_VARIANTE`, `_DROHUNG_xx`) nur, wenn Gian sie ausdrücklich auslöst.
- **Lager:** Lager 1 bis 4 → `FUNK_LAGER_01` bis `_04`, jedes nur einmal.
- **Zufall:** frühestens 120 s nach dem letzten Funk, dann mit 10 % pro 10 s. Zone: unten (Höhe 1 bis 2), Mitte (3), oben (4 bis 5). Nie zweimal derselbe Satz hintereinander.
- Die Keys **aus der CSV lesen**, nicht in den Code schreiben.

```cpp
int  FunkStage(float altitudeM);
std::string NextTriggeredLine(int stage, const std::set<std::string>& played, const std::vector<std::string>& allKeys);
std::string CampLine(int camp, const std::set<std::string>& played);
bool RandomFunkDue(float secondsSinceLastFunk, float random01);
std::string RandomLine(int stage, const std::string& lastKey, const std::vector<std::string>& allKeys, float random01);
```
Tests:
- 2000 m ergibt Funk-Höhe 1, 4200 m Funk-Höhe 5.
- Erster Auslöser in Höhe 2 ergibt `FUNK_H2_01`, danach `FUNK_H2_02`.
- Lager 2 ergibt `FUNK_LAGER_02`, beim zweiten Mal leer.
- 100 s nach dem letzten Funk ist kein Zufallsfunk fällig.
- Höhe 5, Zufall ergibt einen `FUNK_ZUFALL_OBEN_*`-Key, nie den letzten.

---

## Teil H: Automatische Fotos (8.10)

Aus dem Prompt: Das Spiel macht unterwegs selbst Fotos von wichtigen und lustigen Momenten. Sie laufen im Abspann zusammen mit den eigenen Fotos (Kamera-Item).

### Regeln (Startwerte)
| Ereignis | Punkte |
|---|---|
| Seil gekappt | 100 |
| Gipfel erreicht | 100 |
| Rettung in letzter Sekunde (Festkrallen mit unter 10 Ausdauer gehalten) | 95 |
| Wolkendurchbruch | 85 |
| Sturzflieger packt einen Spieler | 80 |
| Sonnenaufgang | 70 |
| Item fällt beim Zuwerfen in die Tiefe | 60 |
| Felskrabbler stösst jemanden weg | 50 |
| Lager erreicht | 40 |

- **Höchstens 24** automatische Fotos pro Aufstieg, die mit den meisten Punkten.
- **Höchstens 3 vom gleichen Ereignis.**
- **Mindestens 30 s Abstand**, ausser das Foto hat 90 Punkte oder mehr.
- **Eigene Fotos** zählen nicht dazu und bleiben immer.
- Reihenfolge im Abspann: nach Zeit.

```cpp
struct PhotoEvent { std::string type; float time; int score; };
std::vector<PhotoEvent> SelectPhotos(const std::vector<PhotoEvent>& events, int maxCount = 24);
```
Tests:
- 30 Ereignisse ergeben höchstens 24.
- 5 Lager-Fotos ergeben höchstens 3.
- Zwei Fotos im Abstand von 10 s: nur das bessere, ausser es hat 90 Punkte oder mehr.
- Das Ergebnis ist nach Zeit sortiert.

---

## Teil I (optional): Wetter-Regie (10.6)

Nur, wenn A bis H fertig sind.

Aus dem Prompt: Wetter und Naturgefahren natürlich verteilen, abhängig von Höhe, Tageszeit und Schwierigkeit. Manchmal mehrere Dinge gleichzeitig, aber nie unfair gehäuft. Unten ruhiger, oben härter.
- **Sturm-Chance pro Minute:** 0 unter 2800 m, dann linear bis 4 % auf 4350 m, mal `SturmHaeufigkeit`.
- **Sturmdauer:** 3 min × `SturmDauer`.
- **Ereignisse** (Steinschlag, Eisbruch, Lawine): höchstens **2 gleichzeitig**, danach 60 s Pause.
- **Kein Ereignis** in den ersten 30 s nach einem Respawn.

Schnittstelle nach deinem Vorschlag, Tests wie gewohnt.

---

## Was du zurückmeldest

Wie bisher in `Kollege/Aufgaben_5/Rueckmeldung.md`:
1. Dateien und Commits pro Teil
2. Tests mit Ausgabe
3. Bei Teil A: welche alten Tests geändert und warum
4. Annahmen
5. Offene Fragen
6. Was du **nicht** geschafft hast und warum
