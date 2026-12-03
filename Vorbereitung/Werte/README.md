# Werte-Tabellen (Startwerte)

Diese CSV-Dateien sind **Startwerte zum Feintunen**, keine fertigen Zahlen. Sie lassen sich in Unreal als **DataTable** importieren.

| Datei | Für Schritt | Inhalt |
|---|---|---|
| `DT_Ausdauer.csv` | 1.6 Ausdauer | Verbrauch und Erholung pro Aktion (auch Tee: einmalig -15) |
| `DT_Items.csv` | 6.3, 8.13 | Gewicht, Inventarplätze, Stapelgrösse und Wirkung pro Item (Waffen stehen in `DT_Waffen.csv`) |
| `DT_Waffen.csv` | 5.1, 5.2 und Phase 8 | Alle Waffen mit erfundenen Namen und Werten |
| `DT_Schwierigkeit.csv` | 9.1, 15.2 | Faktoren pro Stufe (Einsteiger, Normal, Expedition), 1.0 = wie Normal. Lärm: `LaermBohrhakenSchuesse` (alle Stufen), `LaermHammerStimme` (nur Expedition) |
| `DT_Spielerzahl.csv` | 9.1 | Faktoren für Gegner bei 1 bis 4 Spielern, 1 Spieler zählt wie 2 |
| `DT_Abnutzung.csv` | 8.12 | Abnutzung pro Gebrauch, ab wann sie wirkt, Wirkung bei 1.0, Startwert kaputter Funde (Steigeisen, Messer, Seil, Waffe) |
| `DT_Rezepte.csv` | 8.13 | Rezepte fürs Herstellen im Lager: höchstens zwei Zutaten, Ergebnis 1 Stück, Reihenfolge = Reihenfolge im Menü |
| `DT_Gegner.csv` | 9.1 bis 9.5 | Leben, Schaden, Tempo, Wahrnehmung, Angriffsabstand und Beute pro Gegner (Sturzflieger, Felskrabbler, Seilnager, Nest) |
| `DT_Funde.csv` | 11.7, 12.4 | Funde der Expedition: Ort, Höhe, bis zu drei Inhalte mit Menge, kaputt, Text-Key, riskant |
| `DT_Lagerkiste.csv` | 6.3, 11 | Inhalt der Lager-Kiste pro Lager (0 = Start bis 4) auf Normal |
| `DT_Nester.csv` | 9.5 | Pro Nest: Ort, Höhe, welcher Gegner kommt, wie viele höchstens aktiv, Intervall, Beute-Faktor |

## Für die lokale Claude-Session

Diesen Text kannst du ihr geben:

```
Im Repo liegen unter Vorbereitung/Werte/ zwei CSV-Dateien mit Startwerten (DT_Ausdauer.csv, DT_Waffen.csv).
Erstelle passende C++-Structs (abgeleitet von FTableRowBase), deren Felder den CSV-Spalten entsprechen
(erste Spalte "Name" ist der Row Name), importiere die CSVs als DataTables und lies die Werte im Code
daraus statt sie fest einzutragen. Wenn deine bestehende Struktur anders ist, passe lieber die CSV-Spalten an
und sag mir, was du geändert hast. Die Zahlen sind nur Startwerte zum Feintunen.
```

## Ausdauer: Regeln dazu

- **Maximum:** 100
- **Negativer Verbrauch** heisst Erholung.
- **Erholung beginnt erst 1.5 Sekunden** nach der letzten anstrengenden Aktion.
- **Bei 0** rutscht die Figur ab.
- **Gewicht:** Pro kg über 8 kg Gesamtgewicht steigt der Verbrauch beim Klettern um 4 %. (Kommt mit dem Inventar in 6.3.)
- **Zielzeiten mit voller Ausdauer (100), bei etwa einem Griff pro Sekunde:**

| Situation | Ziel | Rechnung |
|---|---|---|
| Normal klettern | etwa 45 s | 1.2 + 1.0 pro Griff = 2.2 pro Sekunde |
| Am Überhang | etwa 20 s | 4.0 + 1.0 pro Griff = 5 pro Sekunde (Überhang ersetzt normales Klettern) |
| Fallenden Kameraden halten | etwa 6 s | 16.7 pro Sekunde |
| Still an der Wand | etwa 3 min | 0.5 pro Sekunde |
| Erholung am Karabiner | 20 s bis voll | 5 pro Sekunde |
| Erholung auf festem Untergrund | 10 s bis voll | 10 pro Sekunde |

- **Schwierigkeit über den Berg, nicht über die Ausdauer:** Die Ausdauer bleibt überall gleich. Wie schwer es ist, entscheidet der Abstand zwischen Rastplätzen. Schon unten eher wenige, damit man sich nicht an ständige Pausen gewöhnt. Das Spiel soll von Anfang an relativ schwierig sein. Nach oben werden natürliche Rastplätze noch seltener. Vorsprünge und Überhänge müssen natürlich aussehen und zum Berg gehören (Gesteinsbänder, Absätze, Risse), nie wie hingestellte Plattformen. Wo es keinen Vorsprung gibt, rastet man selbst: Haken in Risse und Lücken schlagen und sich mit dem Karabiner einhängen, oder sich an einem selbst befestigten Fixseil einhängen. Haken sind knapp und können im Lager hergestellt werden.
- **Erholung am Karabiner (5 pro Sekunde)** gilt auch, wenn man sich an einem Fixseil einhängt.
- **Steigklemme:** 2.5 m/s (fünfmal so schnell wie Klettern), 1 Ausdauer pro Sekunde. 120 m dauern 48 s.
- **Harpunen-Leine:** Quergang 1 m/s und 2 Ausdauer pro Sekunde (Zeile `Quergang`), Schiessen geht dabei nicht.
  Enterhaken einmalig 5 (Zeile `Enterhaken`).
- **Spürbare Schwellen (Schritt 1.7):**

| Ausdauer | Was man spürt |
|---|---|
| unter 60 | Keuchen beginnt, leise |
| unter 40 | Hände zittern, Keuchen lauter, Fadenkreuz schwankt |
| unter 25 | dunkler Bildrand, Puls hörbar |
| unter 10 | alles stark, Keuchen gehetzt |
| 0 | abrutschen |

- **Expedition (schwer):** Alle Verbrauchswerte mal 1.3, Erholung mal 0.8.
- **Einsteiger:** Verbrauch mal 0.75.

## Items: Regeln dazu

- **Items geben immer gleich viel**, unabhängig von der Schwierigkeit. Tee gibt auf jeder Stufe 15 Ausdauer.
- **Inventarplätze:** Getragenes (Jacke, Handschuhe, Steigeisen, Schutz, Haken am Gurt) braucht 0 Plätze, das Gewicht zählt trotzdem. Alles andere braucht Plätze, gestapelt nach `ProPlatz` (z.B. 8 Flieger-Federn in einem Platz).
- **Hergestelltes** landet im Rucksack. Ist er voll, kommt es in die Lager-Kiste.
- **Wirkung der hergestellten Sachen:** Bessere Steigeisen nutzen sich halb so schnell ab und rutschen halb so oft (eigene Zeile in `DT_Abnutzung.csv`). Seilschutz: Seilnager-Bisse halber Schaden. Steinschlagschutz: halber Schaden durch Steinschlag. Federjacke: Jacken-Faktor 0.45.
- **Row Names ohne Leerzeichen** (z.B. `BessereSteigeisen`), der Anzeigename steht in `Anzeigename`.

## Waffen: Regeln dazu

- **Namen sind erfunden** (Dohle, Steinbock, Föhn, Gratwächter, Seilfalke, Leuchtfeuer). Andere Ideen sind willkommen.
- **Haende = 2** heisst: nur gesichert am Haken oder auf einem Vorsprung benutzbar.
- **Scharfschützengewehr:** Atem anhalten kostet **8 Ausdauer pro Sekunde**, maximal 4 Sekunden. Wer unter 40 Ausdauer hat, zielt unruhig.
- **Revolver:** Nachladen nur gesichert.
- **Ladehemmung:** ab 80 % Abnutzung möglich, die Chance pro Schuss steigt bis 100 % bei völliger Abnutzung (`WeaponJamChance`).
- **Inventar:** Jede Waffe (auch Sturmgewehr und Scharfschützengewehr) belegt genau **einen** Inventarplatz. Das Messer ist immer dabei und braucht keinen Platz.
- **Zweihändige Waffen** (Sturmgewehr, Scharfschützengewehr) lassen sich nur gesichert oder auf einem Vorsprung benutzen **und** nachladen. Hängend an der Wand geht beides nicht, weil eine Hand am Fels bleibt.
- **Nachladen an der Wand** (ungesichert, nur Waffen, die das dürfen, z.B. Pistole) dauert **1.5-mal so lang** wie gesichert. Umgesetzt in `Kollege/Aufgaben_2/Waffen/WeaponLogic.h` (`kHangingReloadFactor`, `ReloadTime`).
- **Abnutzung** kommt in Phase 8 dazu (Spalte später ergänzen).
- **Zum Vergleich der Schadenswerte:** Sturzflieger 60 Leben, Felskrabbler 90, Seilnager 25 (jetzt in `DT_Gegner.csv`).
- **Einheiten:** Gewicht in kg, Reichweite in m, Nachladezeit in Sekunden, Rückstoss von 0 (keiner) bis 1 (sehr stark).

## Gegner: Regeln dazu

- **Einheiten:** `Tempo` in m/s (Sturzflieger: Sturzflug), `Wahrnehmung` und `Angriffsabstand` in m.
- **Leben und Schaden** gelten für Normal mit 1 bis 2 Spielern. Skaliert wird mit `GegnerLeben` und `GegnerSchaden`
  aus `DT_Schwierigkeit.csv` und `DT_Spielerzahl.csv` (Sturzflieger auf Expedition mit 4 Spielern: 60 × 1.25 × 1.3 = 97.5 Leben).
- **Seilnager:** `Schaden` ist der Seil-Schaden pro Sekunde Nagen. Ein Seil (auch Fixseil und Leine) reisst bei
  **10 Seil-Schaden**. Seilschutz halbiert ihn (`Wert` 0.5 in `DT_Items.csv`). Der Seil-Schaden skaliert nur mit
  `GegnerSchaden` aus `DT_Schwierigkeit.csv`, **nicht** mit der Spielerzahl (Expedition: 1.25 pro s, reisst nach 8 s).
  Er bleibt am Seil, bis es im Lager repariert wird, und ist unabhängig von der Seil-Abnutzung in `DT_Abnutzung.csv`.
- **Felskrabbler:** Innerhalb seiner `Wahrnehmung` (8 m) sieht man die violetten Adern im Spalt.
- **Nest:** `Schaden` 0, `Tempo` 0 (bewegt sich nicht). Was es spawnt, wie viele höchstens aktiv sind und wie oft,
  steht pro Nest in `DT_Nester.csv` (ohne Zeile: alle 20 s, höchstens 3). Zerstört gibt es seine Beute frei:
  Beute der Zeile `Nest` mal `BeuteFaktor` (grosse Nester 2).
- **Endgegner (Elias):** 8 Treffer pro Stufe und 8 Treffer für die Flucht in Stufe 5, beides mal `GegnerLeben` aus
  `DT_Spielerzahl.csv` und `DT_Schwierigkeit.csv`, gerundet (Expedition mit 4 Spielern: 13).
- **Beute:** `Beute1` und `Beute2` sind Item-Namen aus `DT_Items.csv` (leer = keine). Menge zufällig von `Min` bis
  `Max`: Min + abgerundet(Zufall × (Max − Min + 1)), höchstens Max. Bei Menge 0 fällt nichts.
- Logik und Tests: `Kollege/Aufgaben_5/Gegner/`.

## Funde: Regeln dazu

- **Immer am selben Ort.** Ein Fund gibt seinen Inhalt **einmal pro Team**, danach ist er leer.
- **Inhalt1 bis Inhalt3:** Item-Namen aus `DT_Items.csv` (oder Waffen aus `DT_Waffen.csv`), leer = keiner (Menge 0).
- **Kaputt = true:** Ausrüstung mit einer Zeile in `DT_Abnutzung.csv` startet mit `KaputterFundStart` (Steigeisen 0.9,
  Waffen über die Zeile `Waffe`). Items ohne Zeile (z.B. Funkgerät, Daunenjacke) sind normal.
- **TextKey:** Tagebuchseite oder Notiz aus `Strings_DE.csv`, leer = keine. Was mit der Seite passiert (vorlesen,
  Rucksack), regelt der Story-Fortschritt (`Kollege/Claude_1/`).
- **Riskant = true:** abseits der Route, bessere Beute.
- **Ort** ist nur zum Lesen. Felder mit Komma stehen in Anführungszeichen. Die Platzierung ist ein Entwurf.
- Logik und Tests: `Kollege/Aufgaben_6/Funde/`.

## Lager-Kiste: Regeln dazu

- **Eine Zeile pro Lager** (0 = Start, 1 bis 4). Die Spalte `Lager` ist der Row Name in Unreal, die anderen
  Spaltennamen sind Item-Namen aus `DT_Items.csv`.
- **Werte gelten für Normal.** Haken mal `HakenInKiste`, alles andere mal `VorraeteInKiste` aus `DT_Schwierigkeit.csv`,
  abgerundet, mindestens 1 (Lager 1 auf Expedition: 9 Haken, 2 Energieriegel).
- **Spielerzahl:** vorerst keine Anpassung.
- **Hineinlegen:** Was ein Spieler in die Kiste legt, bleibt in **diesem** Lager.
- Logik und Tests: `Kollege/Aufgaben_6/Lager/`.

## Nester: Regeln dazu

- **Eine Zeile pro Nest.** `Name` ist der Row Name, `Ort` nur zum Lesen, `Hoehe` in m.
- **Gegner:** Name aus `DT_Gegner.csv` (nicht `Nest`). **MaxAktiv:** höchstens so viele gleichzeitig.
  **Intervall:** Sekunden zwischen zwei Spawns. Ist das Maximum erreicht, spawnt das Nest sofort, sobald einer weg ist.
- **BeuteFaktor:** 1 normal, 2 für grosse, gut bewachte Nester (Höhle, Beat, Sturmzone).
- Die Platzierung ist ein Entwurf (passend zu `Berg_Plan.md` und `DT_Funde.csv`).
- Logik und Tests: `Kollege/Aufgaben_5/Gegner/`.

## Naturgefahren: wie oft

Chance pro Minute (Echtzeit), die Wetter-Regie verhindert trotzdem Häufungen (höchstens 2 gleichzeitig, danach 60 s
Pause, 30 s Schutz nach Respawn):

| Gefahr | Chance pro Minute | Wo | Tageszeit |
|---|---|---|---|
| Steinschlag | 6 % | unter 3100 m | × 1.5 von 13 bis 18 Uhr, × 0.5 nachts |
| Eisbruch | 4 % | ab 3100 m | × 1.5 von 10 bis 17 Uhr, × 0.5 nachts |
| Lawine | 2 % | ab 2800 m | egal; × 3 in den 30 min nach einem Sturm |
| Beben | nie zufällig | – | nur Story oder Endgegner |

- **Nacht** wie in `Kollege/Aufgaben_6/Tageszeit/DayTimeLogic.h`: 20:30 bis 05:30.
- Logik und Tests: `Kollege/Aufgaben_5/Wetter/` (`HazardChancePerMinute`, `HazardStarts`).
