# Werte-Tabellen (Startwerte)

Diese CSV-Dateien sind **Startwerte zum Feintunen**, keine fertigen Zahlen. Sie lassen sich in Unreal als **DataTable** importieren.

| Datei | Für Schritt | Inhalt |
|---|---|---|
| `DT_Ausdauer.csv` | 1.6 Ausdauer | Verbrauch und Erholung pro Aktion |
| `DT_Waffen.csv` | 5.1, 5.2 und Phase 8 | Alle Waffen mit erfundenen Namen und Werten |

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

## Waffen: Regeln dazu

- **Namen sind erfunden** (Dohle, Steinbock, Föhn, Gratwächter, Seilfalke, Leuchtfeuer). Andere Ideen sind willkommen.
- **Haende = 2** heisst: nur gesichert am Haken oder auf einem Vorsprung benutzbar.
- **Scharfschützengewehr:** Atem anhalten kostet **8 Ausdauer pro Sekunde**, maximal 4 Sekunden. Wer unter 40 Ausdauer hat, zielt unruhig.
- **Revolver:** Nachladen nur gesichert.
- **Abnutzung** kommt in Phase 8 dazu (Spalte später ergänzen).
- **Zum Vergleich der Schadenswerte, als Annahme für später:** Sturzflieger etwa 60 Leben, Felskrabbler 90, Seilnager 25.
- **Einheiten:** Gewicht in kg, Reichweite in m, Nachladezeit in Sekunden, Rückstoss von 0 (keiner) bis 1 (sehr stark).
