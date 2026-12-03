# Auftrag 1 für Claude auf GitHub (etwa 30 Dollar)

**Überschneidungsfrei:** Nichts davon steht in Übergabe 1 bis 5 an den Kollegen. Gian ist in Unreal bei Schritt 3.4 (Hochziehen und Seil kappen) und baut als Nächstes Phase 4 bis 6. Dieser Auftrag betrifft Systeme aus Phase 8, 10, 12 und 15.

So benutzt du die Datei: Auf GitHub ein neues Issue anlegen und Titel und Text unten kopieren. Die Details liest Claude aus dieser Datei im Repo.

**Titel:**
```
@claude Auftrag 1: Schaden und Heilung, Verbrauchsitems, Schneeblindheit, Fernglas, Story-Fortschritt, Tastenhinweise
```

**Text:**
```
@claude

Bitte setz den Auftrag in Vorbereitung/Auftrag_Claude_GitHub_1.md um (Teile A bis D, Abschnitt "Für Claude").
Halte dich an CLAUDE.md. Alles neu unter Kollege/Claude_1/<Teil>/ mit eigenem run_tests.sh.
Fass nichts aus Kollege/Aufgaben_5/ an und nichts, was in Vorbereitung/Uebergabe_Kollege_*.md steht.
Ein Commit pro Teil. Am Ende Kollege/Claude_1/Rueckmeldung.md und einen Pull Request nach ccr-6b5cba73-4t0icb vorbereiten.
Wenn das Budget knapp wird: lieber A und B sauber fertig und den Rest als offen beschreiben.
```

---

## Für Claude

Allgemein:
- Regeln aus `CLAUDE.md`: reines C++17 ohne Unreal, Zahlen als Konstanten oder in CSV unter `Vorbereitung/Werte/`, bestehende Schnittstellen nicht brechen, alle `run_tests.sh` unter `Kollege/` müssen am Ende bestehen.
- **Vorhandene Logik wiederverwenden, nicht nachbauen:**
  - Werte-Tabellen lesen mit `Kollege/Seil_Haken/CsvRows.h`; Test-Hilfen in `Kollege/Seil_Haken/Tests/TestUtil.h`, `Kollege/Aufgaben_3/Tests/ValueTables.h`, `Kollege/Aufgaben_4/Tests/Tables.h`
  - Kälte und Tee: `Kollege/Aufgaben_3/Kaelte/ColdLogic.h` (`DrinkTea`, Erfrierung)
  - Hände frei oder nicht: `Hands` aus `Kollege/Aufgaben_4/Weitergeben/TransferLogic.h`
  - Item-Werte: `Vorbereitung/Werte/DT_Items.csv` (Energieriegel 30, Kreide 0.8, Verband 30, Thermoskanne); Tee-Ausdauer: Zeile `Tee` in `DT_Ausdauer.csv`
  - Text-Keys: `Vorbereitung/Texte/Strings_DE.csv` (aus der CSV lesen, nicht in den Code schreiben)
- Alle Zahlen unten sind **Startwerte**.
- Testfälle aus den Tabellen und sinnvolle Randfälle (0, negativ, NaN, Grenzen).

### Teil A: Schaden, Heilung und Verbrauchsitems (Schritte 8.1, 8.8)

Aus dem Prompt: Schaden ohne Lebensbalken, gezeigt durch Pochen, Herzklopfen, leicht roten Bildrand, schweren Atem, je verletzter, desto stärker. Der Verband heilt. Tod führt zum Respawn im Lager. Verbrauchsitems wirken mit kurzer Animation, an der Wand nur mit einer freien Hand.

**Leben:** 100. Schaden kommt als Zahl von aussen (Stürze aus Übergabe 5, Gegner, Erfrierung pro Sekunde aus `ColdLogic`). Bei 0 ist man tot.

**Verletzungs-Stufe** (für die Effekte in Unreal):

| Stufe | Leben | Effekt |
|---|---|---|
| 0 | ab 75 | nichts |
| 1 | unter 75 | leichtes Pochen |
| 2 | unter 50 | Herzklopfen, leicht roter Rand |
| 3 | unter 25 | starkes Pochen, roter Rand, schwerer Atem |

**Heilung:** im Lager +5 pro Sekunde bis 100. Sonst keine natürliche Heilung.

**Verbrauchsitems** (Werte aus `DT_Items.csv` bzw. `DT_Ausdauer.csv`):

| Item | Wirkung | Dauer der Animation |
|---|---|---|
| Energieriegel | Ausdauer +30 sofort (höchstens 100) | 2 s |
| Kreide | Ausdauer-Verbrauch beim Klettern × 0.8 für 60 s; erneut benutzen setzt die 60 s neu, stapelt nicht | 2 s |
| Verband | Leben +30 (höchstens 100) | 3 s |
| Thermoskanne | 1 Portion: Wärme über `DrinkTea`, Ausdauer +15 (Zeile `Tee`); 3 Portionen, im Lager wieder auf 3 | 2 s |

- Benutzen geht mit `Hands::BothFree` oder `Hands::OneFree`, **nicht** mit `Hands::NoneFree` (beim Festkrallen).
- **Tee einem Mitspieler geben:** eine Portion aus der eigenen Kanne, der andere bekommt die Wirkung, höchstens 2 m Abstand, beide nicht `NoneFree`.

Schnittstelle nach eigenem Vorschlag, z.B. `ApplyDamage`, `Heal`, `InjuryStage`, `CampHealing`, `CanUseItem`, `UseEnergyBar`, `ChalkStaminaFactor(secondsSinceUse)`, `Thermos` mit Portionen, `CanGiveTea`.

### Teil B: Schneeblindheit und Fernglas (Schritte 10.5, 8.9)

Aus dem Prompt: Sonne auf Schnee und Eis überstrahlt das Bild zunehmend. Die Schneebrille verhindert es, macht das Bild aber nachts und in Höhlen dunkler. Fernglas: Route planen und Gegner markieren, die Markierung sehen alle.

**Schneeblindheit:**
- Blendung von 0 bis 1.
- Zunahme pro Sekunde: 0.02 × Sonnenfaktor × Untergrund. Sonnenfaktor: 0 bei Sonnenhöhe ≤ 0° (Nacht), linear bis 1 bei 45° und mehr. Untergrund: Schnee/Eis 1.0, Fels 0.2. Im Sturm (keine Sonne) keine Zunahme.
- Abnahme pro Sekunde: 0.05 im Schatten, in der Höhle oder mit Schneebrille.
- Mit Schneebrille keine Zunahme.
- Stufe für Unreal: 0 (unter 0.3), 1 (unter 0.7, leicht überstrahlt), 2 (ab 0.7, stark geblendet).
- Schneebrille bei Nacht oder in der Höhle: Helligkeit × 0.7, sonst × 1.0.

**Fernglas:**
- Zielen nur mit beiden Händen frei (`BothFree`).
- Reichweite 300 m.
- Markierung hält 30 s und ist für alle sichtbar.
- Höchstens 3 Markierungen pro Spieler. Eine vierte ersetzt die älteste.
- Schnittstelle z.B. `MarkList` mit `AddMark`, `Tick(dt)`, `ActiveMarks`.

### Teil C: Story-Fortschritt (Schritte 12.3, 12.4)

Aus `Vorbereitung/Story_Texte.md`: Tagebuchseiten (`TAGEBUCH_01` bis `_10`) und Notizen von Elias (`NOTIZ_01` bis `_07`) werden beim Finden vorgelesen und sind danach im Rucksack nachlesbar. Die Funde der Expedition stehen in Abschnitt 4b (Gisler, Hanna und Kälin, Beat, Elias' Biwak).

- **Fund:** Eine Seite gilt fürs ganze Team als gefunden. Vorgelesen wird nur beim **ersten** Fund.
- **Rucksack-Liste:** Tagebuch und Notizen getrennt, jeweils in Story-Reihenfolge (nach Nummer), nicht in Fund-Reihenfolge. Noch nicht gefundene Seiten erscheinen nicht.
- **Story-Merker:**
  - „Wendung bekannt“, sobald `TAGEBUCH_08` gefunden ist
  - „Beat gefunden“, „Hanna und Kälin gefunden“, „Gisler gefunden“, „Biwak von Elias gefunden“ als einzelne Funde
- **Zählung** für ein späteres Menü: z.B. „Tagebuch 6/10, Notizen 3/7“.
- Keys aus `Strings_DE.csv` lesen. Ein Test prüft, dass alle 10 + 7 Keys dort vorhanden sind.

### Teil D: Tastenhinweise beim ersten Mal (Schritt 15.4)

Aus dem Prompt: kein Tutorial. Beim ersten Mal zeigt das Spiel kurz die Tasten: erstes Mal an der Wand, erster Haken, erste Waffe in der Hand, erstes Item, Rucksack, Seil kappen usw. Danach nie wieder (pro Spieler gespeichert).

- **Neue CSV** `Vorbereitung/Werte/DT_Hinweise.csv`: `Name,Ausloeser,Taste,Text,Dauer`. Startwerte:
  - Wand: Linksklick/Rechtsklick, „Linke und rechte Hand greifen dorthin, wo du hinschaust“
  - Festkrallen
  - erster Haken
  - Waffe
  - Item benutzen
  - Rucksack: Tab
  - aufheben und fangen: E
  - Seil kappen
  - Funk-Taste
  - Fernglas

  Wo die Taste noch nicht festgelegt ist (alles ausser E, Tab, Linksklick/Rechtsklick), `Taste` leer lassen und es in der Rückmeldung nennen.
- **Logik:** `ShouldShowHint(name, shownSet)`, `MarkShown`.
  - Höchstens 1 Hinweis gleichzeitig. Kommt ein zweiter, wartet er.
  - Anzeigedauer 4 s.
  - Die gespeicherte Liste als einfacher Text, damit Unreal sie speichern kann: `ToText` und `FromText`, ein Name pro Zeile.

---

**Kosten:** grobe Schätzung 15 bis 35 Dollar für alle vier Teile. Genau weiss man es erst nach dem Lauf (Console → Usage). Setz vorher das Monatslimit.
