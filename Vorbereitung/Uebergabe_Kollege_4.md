# Übergabe 4 an den Kollegen: Korrekturen, Abnutzung, Herstellen, Weitergeben

**Für:** Kollege, ohne Unreal Engine
**Von:** Gian
**Vorher:** Übergabe 1 bis 3 sind im Hauptbranch `ccr-6b5cba73-4t0icb` gemergt, alle 295 Tests bestehen.

---

## 1. Worum es geht

| # | Aufgabe | Schritt im Prompt | Ordner |
|---|---|---|---|
| A | Korrekturen aus Übergabe 3 (Gians Antworten auf deine Fragen) | 9.1, 10.4, 14.4, 15.2 | bestehende Dateien in `Kollege/Aufgaben_3/` und `Vorbereitung/Werte/` |
| B | Abnutzung und Reparatur | 8.12 | `Kollege/Aufgaben_4/Abnutzung/` |
| C | Herstellen im Lager | 8.13 | `Kollege/Aufgaben_4/Herstellen/` |
| D | Items weitergeben | 8.11 | `Kollege/Aufgaben_4/Weitergeben/` |

Reihenfolge: A, B, C, D. **A zuerst**, damit die bestehenden Tests gleich wieder zu den Entscheidungen passen.

Gleiche Regeln wie bisher: reines C++17, ohne Zustand testbar, Bezeichner Englisch, Zahlen als Konstanten oder in CSV-Dateien, ein Commit pro Aufgabe, Commit-Nachricht auf Deutsch, kein Push auf den Hauptbranch. Vorher `git merge origin/ccr-6b5cba73-4t0icb`.

Zahlen, die hier neu sind, sind **Startwerte**. Gian stellt sie beim Testen nach.

---

## 2. Aufgabe A: Korrekturen aus Übergabe 3

Gian hat deine 9 Fragen so beantwortet. Bitte umsetzen, alte Tests anpassen und neue dazu.

### A1. Lärm in zwei Stufen (deine Frage 1)
- `DT_Schwierigkeit.csv`: Spalte `LaermLocktGegner` ersetzen durch **zwei** Spalten:
  - `LaermBohrhakenSchuesse`: auf **allen** Stufen `true`
  - `LaermHammerStimme`: nur auf **Expedition** `true`
- Schnittstelle:
  ```cpp
  enum class NoiseSource { DrillPiton, Shot, Hammer, Voice };
  bool NoiseAttractsEnemy(float loudness01, float distanceM, NoiseSource source, const DifficultyRow& d);
  ```
- Hörweite bleibt `loudness01 × 40 m`.
- Tests: Bohrhaken 1.0 in 30 m auf Normal → true. Hammer 1.0 in 10 m auf Normal → false. Stimme 1.0 in 10 m auf Expedition → true.

### A2. Stürme dauern länger (Frage 2)
- Neue Spalte `SturmDauer` in `DT_Schwierigkeit.csv`: Einsteiger 0.8, Normal 1.0, Expedition 1.5.
- Funktion `float ScaledStormDuration(float baseSeconds, const DifficultyRow& d);`

### A3. Sonne wärmt (Frage 3)
- In der Sonne **und** bei Kälte 0: Körperwärme **+2 pro Sekunde**.
- Lagerfeuer (+10) und Biwakschachtel (+5) haben Vorrang. Es zählt immer nur die stärkste Wärmequelle.

### A4. Kälte unter den Wolken schwächer (Frage 4)
- Nacht, Schatten und Nässe wirken **unter 2500 m nur zu 25 %**, dann linear mehr bis **100 % bei 2800 m**.
- Wind und Sturm bleiben unverändert.

### A5. Kälte-Stufe für die Effekte (Frage 5)
`ColdEffects` bekommt ein Feld `int stage`:

| Stufe | Körperwärme | Bedeutung (Gian macht die Effekte in Unreal) |
|---|---|---|
| 0 | ab 60 | warm |
| 1 | unter 60 | frierend: Atemdampf, Zittern, Frost am Rand |
| 2 | steife Finger (unter 40, mit Handschuhen unter 25) | Hände rötlich, dann bläulich |
| 3 | unter 15 | Erfrierung |

### A6. Sturmzone milder (Frage 6)
- **Sturm enthält den Wind:** Wenn Sturm, zählt der Wind-Anteil nicht zusätzlich.
- **Grund-Auskühlen halbieren:** 0.5 statt 1.0 pro Sekunde und Kälte-Einheit.
- Kontrolle: 4000 m, Sturm, Nacht, ohne Jacke, Normal → Erfrierung (unter 15) nach etwa **99 s**. Mit normaler Jacke etwa **166 s**.

### A7. Jacke als Faktor (Frage 7)
- In `ColdInputs` statt `bool jacket` ein `float jacketFactor`.
- Konstanten: `kNoJacket = 1.0f`, `kDownJacket = 0.6f`, `kFeatherJacket = 0.45f` (die Federjacke wird in Aufgabe C hergestellt).

### A8. Tee gibt Ausdauer (Frage 8)
- Neue Zeile in `DT_Ausdauer.csv`: `Tee,Tee trinken,0,-15,Gibt einmalig 15 Ausdauer zurück` (negativ = Ausdauer zurück, wie bei der Erholung).
- Ein Test prüft, dass die Zeile da ist und −15 ergibt.

### A9. Unreal-Import (Frage 9)
Nichts zu tun. Gian prüft den Import, sobald die Texte in Unreal dran sind.

### Neue Kontrollwerte Kälte (ersetzen die alten in den Tests)

| Test | Erwartung |
|---|---|
| 2000 m, Nacht | Kälte 0.075 (0.3 × 25 %) |
| 2650 m, Nacht | Kälte 0.081 + Nacht 0.1875 (Anteil 62.5 %) = 0.27 (gerundet) |
| 3000 m, Nacht | Kälte 0.27 + 0.3 = 0.57 (gerundet) |
| 4350 m, Sturm, voller Wind | Kälte 1.6 (Wind zählt nicht) |
| 4350 m, Sturm, ohne Jacke, Normal, 10 s, Start 100 | 92 |
| gleich, normale Jacke | 95.2 |
| gleich, Federjacke | 96.4 |
| Sonne, Kälte 0, Start 50, 5 s | 60 |
| Sonne und Lagerfeuer, Start 50, 2 s | 70 (Feuer zählt, nicht beides) |
| `GetColdEffects(70, false).stage` | 0 |
| `GetColdEffects(50, false).stage` | 1 |
| `GetColdEffects(30, true).stage` | 1 (Handschuhe: noch keine steifen Finger) |
| `GetColdEffects(30, false).stage` | 2 |
| `GetColdEffects(10, true).stage` | 3 |

Rechne die gerundeten Werte bitte selbst nach und melde, falls du anders rechnest.

---

## 3. Aufgabe B: Abnutzung und Reparatur

Aus dem Prompt (8.12): Steigeisen, Messer, Seil und Waffen nutzen sich ab, sichtbar am Gegenstand, ohne Balken. Folgen: stumpfe Steigeisen rutschen, stumpfes Messer kappt langsamer, ausgefranstes Seil reisst bei harten Stürzen eher, abgenutzte Waffe klemmt. Reparatur **nur im Lager**. Man findet auch **kaputte** Ausrüstung, die erst nach der Reparatur richtig funktioniert.

### Neue CSV: `Vorbereitung/Werte/DT_Abnutzung.csv` (Startwerte)

| Name | AbnutzungProGebrauch | Gebrauch | WirkungAb | WirkungMax | KaputterFundStart |
|---|---|---|---|---|---|
| Steigeisen | 0.002 | pro Tritt auf Eis | 0.5 | 0.15 | 0.9 |
| Messer | 0.01 | pro Schnitt oder Nahkampf-Treffer | 0.0 | 2.0 | 0.9 |
| Seil | 0.05 | pro harter Sturz | 0.6 | 0.5 | 0.8 |
| Waffe | 0.002 | pro Schuss | 0.8 | 1.0 | 0.9 |

Bedeutung von `WirkungAb` und `WirkungMax`:
- **Steigeisen:** Rutsch-Chance pro Tritt auf Eis, 0 bis Abnutzung 0.5, dann linear bis 15 % bei 1.0.
- **Messer:** Kapp-Zeit-Faktor, 1.0 bei neu, linear bis 1 + 2.0 = **3-mal so lang** bei 1.0.
- **Seil:** Reiss-Chance bei einem harten Sturz, 0 bis 0.6, dann linear bis 50 % bei 1.0.
- **Waffe:** klemmt ab 0.8. Dafür gibt es schon `IsJammed` in `WeaponLogic`, bitte wiederverwenden, nicht neu bauen.

### Schnittstelle

```cpp
struct WearRow { /* Felder wie die CSV-Spalten */ };

float WearAfterUse(float wear, const WearRow& row, int uses = 1);   // nie über 1.0
float CramponSlipChance(float wear, const WearRow& row);
float KnifeCutTimeFactor(float wear, const WearRow& row);
float RopeBreakChance(float wear, const WearRow& row);

// Reparatur: nur im Lager. Setzt die Abnutzung auf 0. Ausserhalb des Lagers bleibt sie gleich.
float Repair(float wear, bool inCamp);

// Startwert für einen kaputten Fund
float BrokenFindWear(const WearRow& row);

// Zufall von aussen, damit testbar: true, wenn random01 < chance
bool Roll(float chance, float random01);
```

### Testfälle (Auswahl, bitte ergänzen)

| Test | Erwartung |
|---|---|
| Steigeisen 0.0, 100 Tritte | 0.2 |
| Steigeisen 0.99, 10 Tritte | 1.0 (nie mehr) |
| Rutsch-Chance bei 0.5 | 0 |
| Rutsch-Chance bei 0.75 | 0.075 |
| Rutsch-Chance bei 1.0 | 0.15 |
| Messer-Faktor bei 0 / 0.5 / 1.0 | 1.0 / 2.0 / 3.0 |
| Seil-Reiss-Chance bei 0.6 / 0.8 / 1.0 | 0 / 0.25 / 0.5 |
| `Repair(0.9, true)` | 0 |
| `Repair(0.9, false)` | 0.9 |
| Kaputte Waffe (0.9) | `IsJammed` = true, nach Reparatur im Lager false |
| `Roll(0.15, 0.10)` / `Roll(0.15, 0.20)` | true / false |

---

## 4. Aufgabe C: Herstellen im Lager

Aus dem Prompt (8.13): Aus Kreaturen-Teilen im Lager Ausrüstung bauen. Teile wiegen und belegen Platz. Herstellen nur im Lager.

### Wichtig für das Menü (Gian baut es in Unreal)
Das Menü soll **übersichtlich und simpel** sein:
- **Eine einzige Liste**, keine Kategorien, keine Untermenüs (es gibt nur 5 Rezepte).
- **Pro Zeile:** Ergebnis, Zutaten mit „habe / brauche“ (z.B. „Flieger-Federn 3/4“), ein Knopf **Herstellen**.
- **Nicht herstellbar** = Zeile ausgegraut, fehlende Zutat rot. Man sieht sofort, was fehlt.
- **Immer gleiche Reihenfolge** (wie in der CSV), damit man sich das Menü merken kann.
- **Ein Klick stellt her.** Keine Bestätigungsdialoge, keine Mengen-Auswahl.

Deine Logik soll genau das liefern, damit Gian im Menü nichts mehr rechnen muss.

### Neue CSV: `Vorbereitung/Werte/DT_Rezepte.csv` (Startwerte)

| Name | Zutat1 | Menge1 | Zutat2 | Menge2 | Ergebnis | Beschreibung |
|---|---|---|---|---|---|---|
| Steinschlagschutz | Krabbler-Panzer | 2 | | 0 | Steinschlagschutz | Helm oder Schulterplatte, weniger Schaden durch Steinschlag |
| Federjacke | Flieger-Federn | 4 | Daunenjacke | 1 | Federjacke | Wärmer bei gleichem Gewicht (Jacken-Faktor 0.45) |
| Bessere Steigeisen | Flieger-Krallen | 2 | Steigeisen | 1 | Bessere Steigeisen | Greifen im Eis fester |
| Seilschutz | Seilnager-Fell | 3 | | 0 | Seilschutz | Seil hält Bissen länger stand |
| Haken | Altmetall | 2 | | 0 | Haken | Neuer Kletterhaken (Haken sind knapp) |

Höchstens **zwei Zutaten** pro Rezept, das hält es simpel. Ergebnis immer **1 Stück**.

### Schnittstelle

```cpp
using ItemCounts = std::map<std::string, int>;   // Item-Name -> Anzahl im Inventar

struct Ingredient { std::string item; int have; int need; bool enough; };

struct RecipeStatus {
    std::string name;
    std::string result;
    std::vector<Ingredient> ingredients;   // in CSV-Reihenfolge, nur Zutaten mit Menge > 0
    bool canCraft;                         // alle Zutaten reichen UND im Lager
    std::string reason;                    // leer, sonst z.B. "Nur im Lager" oder "Es fehlen 1 Flieger-Federn"
};

// Für das Menü: alle Rezepte in CSV-Reihenfolge, mit Status
std::vector<RecipeStatus> AllRecipeStatus(const std::vector<RecipeRow>& recipes,
                                          const ItemCounts& inventory, bool inCamp);

// Herstellen: zieht die Zutaten ab und fügt das Ergebnis hinzu.
// Gibt false zurück und ändert nichts, wenn es nicht geht.
bool Craft(const RecipeRow& recipe, ItemCounts& inventory, bool inCamp);
```

`Craft` darf `inventory` als Ausgabe ändern. Das ist die einzige Ausnahme von „ohne Zustand“.

### Testfälle

| Test | Erwartung |
|---|---|
| 4 Federn + 1 Daunenjacke, im Lager | Federjacke `canCraft` = true |
| 3 Federn + 1 Daunenjacke, im Lager | false, reason „Es fehlen 1 Flieger-Federn“, Federn have 3 / need 4 |
| 4 Federn + 1 Daunenjacke, **nicht** im Lager | false, reason „Nur im Lager“ |
| `Craft` Federjacke | danach 0 Federn, 0 Daunenjacken, 1 Federjacke |
| `Craft` ohne genug Teile | false, Inventar unverändert |
| 5 Altmetall, 2-mal `Craft` Haken | 2 Haken, 1 Altmetall übrig |
| `AllRecipeStatus` | genau 5 Einträge, Reihenfolge wie in der CSV |
| Rezept mit einer Zutat | `ingredients` hat genau 1 Eintrag (die leere zweite fehlt) |

---

## 5. Aufgabe D: Items weitergeben

Aus dem Prompt (8.11): Über das Seil ein Item hoch- oder herunterlassen (sicher, langsam). Zuwerfen ist schnell, aber wer nicht fängt, verliert das Item in die Tiefe.

### Regeln (Startwerte)
- **Am Seil:** Nur zwischen Spielern am selben Seil, der Sender muss gesichert sein oder auf einem Vorsprung stehen. Dauer = Abstand ÷ 0.5 m/s (bei 10 m also 20 s). Kommt immer an.
- **Zuwerfen:** höchstens 10 m weit.
  - Fang-Chance: 95 % bis 2 m, dann linear bis 30 % bei 10 m. Über 10 m: 0.
  - Fänger hat **beide Hände frei** (gesichert oder Vorsprung): × 1.0
  - Fänger hängt, **eine Hand frei**: × 0.7
  - Fänger krallt sich fest, **keine Hand frei**: 0
  - **Nach oben** werfen (Fänger höher als Werfer): × 0.8
  - **Sturm**: × 0.7

### Schnittstelle

```cpp
enum class Hands { BothFree, OneFree, NoneFree };

constexpr float kRopeTransferSpeedMps = 0.5f;
constexpr float kMaxThrowDistanceM = 10.0f;

bool  CanSendOnRope(bool sameRope, bool senderSecured);
float RopeTransferTime(float distanceM);
float CatchChance(float distanceM, bool throwingUp, Hands receiverHands, bool storm);
```
Ob gefangen wird, entscheidet `Roll(chance, random01)` aus Aufgabe B.

### Testfälle

| Test | Erwartung |
|---|---|
| `RopeTransferTime(10)` | 20 s |
| `CanSendOnRope(true, false)` | false |
| `CatchChance(2, false, BothFree, false)` | 0.95 |
| `CatchChance(6, false, BothFree, false)` | 0.625 |
| `CatchChance(10, false, BothFree, false)` | 0.30 |
| `CatchChance(11, ...)` | 0 |
| `CatchChance(2, false, OneFree, false)` | 0.665 |
| `CatchChance(2, false, NoneFree, false)` | 0 |
| `CatchChance(2, true, BothFree, true)` | 0.532 (0.95 × 0.8 × 0.7) |

---

## 6. Was du zurückmeldest

Wie bisher in `Kollege/Aufgaben_4/Rueckmeldung.md`: Dateien und Commits, Tests mit Ausgabe, Annahmen, offene Fragen. Bei Aufgabe A bitte auflisten, welche alten Tests du ändern musstest und warum.

---

## 7. Bekannte Lücken

- Welche Items es genau gibt und wie sie heissen, ist noch nicht in einer Tabelle. Nimm für Rezepte und Tests die Namen aus dieser Übergabe.
- Das Menü selbst (Aussehen, Bilder) macht Gian in Unreal. Deine Logik liefert nur die Daten dafür.
- Seilnager-Bisse am Seil sind nicht Teil der Abnutzung, die kommen mit den Gegnern (Phase 9).
