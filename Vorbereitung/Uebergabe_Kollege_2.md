# Übergabe 2 an den Kollegen: Waffen, Inventar und Textliste

**Für:** Kollege, ohne Unreal Engine
**Von:** Gian
**Vorher:** Seil und Haken (Übergabe 1) sind fertig und getestet. Gian merged den Branch `claude/hopeful-clarke-pvqbc2` in den Hauptbranch `ccr-6b5cba73-4t0icb`.

---

## 1. Worum es geht

Drei Aufgaben, die sich nicht in die Quere kommen:

| # | Aufgabe | Art | Dateien |
|---|---|---|---|
| A | Waffen-Logik (Schritte 5.1, 5.2) | reines C++17 | `Kollege/Aufgaben_2/Waffen/` |
| B | Inventar-Logik (Schritt 6.3) | reines C++17 | `Kollege/Aufgaben_2/Inventar/` |
| C | Textliste für Sprachaufnahmen und Englisch (Schritte 14.3, 15.6) | Textarbeit, kein Code | `Vorbereitung/Texte/Strings_DE.csv` |

Bitte in dieser Reihenfolge. Die Punkte Schwierigkeit, Walkie-Talkie und Kälte kommen erst danach, in einer Übergabe 3.

Zahlen und Regeln stehen in:
- `Prompt_Seilschaft.md` (Schritte 5.1, 5.2, 6.3, 14.3, 15.6)
- `Vorbereitung/Werte/DT_Waffen.csv` und `Vorbereitung/Werte/README.md`
- `Vorbereitung/Story_Texte.md`

**Wenn etwas im Prompt und in den Werten nicht zusammenpasst:** nicht raten. Frag Gian.

---

## 2. Setup

1. Hauptbranch holen und neuen Branch anlegen:
   ```
   git fetch origin
   git checkout -b kollege/aufgaben-2 origin/ccr-6b5cba73-4t0icb
   ```
2. Zum Testen die gleiche Struktur wie in `Kollege/Seil_Haken/` verwenden. Die Datei `run_tests.sh` dort ist ein Vorbild.
3. Nur Dateien unter `Kollege/Aufgaben_2/` und `Vorbereitung/Texte/` anfassen.

---

## 3. Regeln (wie bei Übergabe 1)

- **Reines C++17** für A und B. Keine Unreal-Typen, kein `UCLASS`.
- **Bezeichner auf Englisch**, Kommentare dürfen Deutsch sein.
- **Keine Zahlen fest im Code.** Konstanten oben in der Datei. Werte, die in den CSV-Dateien stehen, nicht doppelt erfinden.
- **Ohne Zustand testbar.**
- **Ein Commit pro Aufgabe**, Commit-Nachricht auf Deutsch.
- **Kein Push auf den Hauptbranch**, nur auf `kollege/aufgaben-2`.

---

## 4. Aufgabe A: Waffen

**Dateien:** `Kollege/Aufgaben_2/Waffen/WeaponLogic.h` und `.cpp`

Grundlage: die Struktur `WeaponSpec` und der Parser `ParseWeaponRow` aus `Kollege/Seil_Haken/CsvRows.h`. Dort kannst du die Felder nachlesen (Schaden, Magazin, Hände, Nachladen nur gesichert, usw.).

### Schnittstelle

```cpp
// Atem anhalten beim Scharfschützengewehr (Werte/README.md):
// 8 Ausdauer pro Sekunde, höchstens 4 Sekunden.
constexpr float kBreathHoldCostPerSec = 8.0f;
constexpr float kBreathHoldMaxSec = 4.0f;

// Ausdauer, die das Atem-Anhalten für eine Dauer kostet (Dauer wird auf das Maximum begrenzt).
float BreathHoldCost(float seconds);

// Darf man schiessen?
// Regeln:
//  - Magazin nicht leer (ammo > 0)
//  - Zweihändig (hands == 2) nur, wenn gesichert oder auf Vorsprung (secured == true)
//  - genug Ausdauer für einen Schuss (stamina >= w.staminaPerShot)
bool CanFire(const WeaponSpec& w, float stamina, bool secured, int ammo);

// Darf man nachladen?
// Regel: Wenn nachladenNurGesichert, dann nur gesichert.
bool CanReload(const WeaponSpec& w, bool secured);

// Ist die Waffe so abgenutzt, dass sie klemmt? (Ladehemmung, Schritt 8.12)
// Hier nur die Schwelle: wear von 0 (neu) bis 1 (kaputt). Ab 0.8 klemmt sie.
bool IsJammed(float wear, float jamThreshold = 0.8f);
```

Hinweis: `staminaPerShot` ist der Wert `AusdauerProSchuss` aus `DT_Waffen.csv`. Wenn das Feld in deinem Struct anders heisst, nimm den Namen aus `CsvRows.h`.

### Testfälle

| Test | Erwartung |
|---|---|
| `BreathHoldCost(1.0)` | 8.0 |
| `BreathHoldCost(4.0)` | 32.0 |
| `BreathHoldCost(10.0)` | 32.0 (max. 4 Sekunden) |
| `BreathHoldCost(-1.0)` | 0.0 |
| Scharfschützengewehr, Ausdauer 100, ungesichert | `CanFire` = false (zweihändig) |
| Scharfschützengewehr, Ausdauer 100, gesichert | `CanFire` = true |
| Pistole, Ausdauer 100, ungesichert | `CanFire` = true (einhändig) |
| Pistole, Magazin 0 | `CanFire` = false |
| Pistole, Ausdauer unter Schusskosten | `CanFire` = false |
| Revolver, ungesichert | `CanReload` = false |
| Revolver, gesichert | `CanReload` = true |
| Pistole, ungesichert | `CanReload` = true (Pistole darf auch ungesichert nachladen, laut Konzept) |
| `IsJammed(0.79)` | false |
| `IsJammed(0.8)` | true |

Die Pistole darf nachladen, weil im Konzept steht „langsames Nachladen an der Wand“. Falls das bei der Pistole gar nicht geht, sag Gian Bescheid, das ist eine Entscheidung für ihn.

---

## 5. Aufgabe B: Inventar

**Dateien:** `Kollege/Aufgaben_2/Inventar/InventoryLogic.h` und `.cpp`

### Schnittstelle

```cpp
constexpr int kMinSlots = 4;             // Inventar mit 4 bis 5 Plätzen (Schritt 6.3)
constexpr int kMaxSlots = 5;
constexpr float kFreeWeightKg = 8.0f;    // bis hierhin keine Mehrkosten
constexpr float kExtraCostPerKg = 0.04f; // 4 % pro kg darüber

struct Item {
    float weightKg;
    int slots;               // Inventarplätze, die das Item braucht
};

// Gesamtgewicht aller Items.
float TotalWeight(const std::vector<Item>& items);

// Faktor für den Ausdauerverbrauch beim Klettern.
// 1.0 bis 8 kg, danach +4 % pro kg darüber. Beispiel: 10 kg ergibt 1.08.
float StaminaCostMultiplier(float totalWeightKg);

// Passt ein Item noch in das Inventar?
bool CanAddItem(int usedSlots, int maxSlots, int itemSlots);

// Gesamtzahl der belegten Plätze.
int UsedSlots(const std::vector<Item>& items);
```

### Testfälle

| Test | Erwartung |
|---|---|
| `StaminaCostMultiplier(5.0)` | 1.0 |
| `StaminaCostMultiplier(8.0)` | 1.0 |
| `StaminaCostMultiplier(10.0)` | 1.08 (Toleranz 0.001) |
| `StaminaCostMultiplier(0.0)` | 1.0 |
| `CanAddItem(3, 4, 1)` | true |
| `CanAddItem(4, 4, 1)` | false |
| `CanAddItem(3, 5, 2)` | true |
| `CanAddItem(4, 5, 2)` | false |
| `UsedSlots` mit Portaledge-Beispiel (nicht im Spiel, also weglassen) | nicht testen |
| `TotalWeight` mit 3 Items (1.0, 2.5, 0.5 kg) | 4.0 |
| Leeres Inventar | `TotalWeight` = 0, `UsedSlots` = 0 |

Hinweis: Die Schaden- und Erholungswerte bleiben in den CSV-Dateien und werden nicht hier nachgebaut.

---

## 6. Aufgabe C: Textliste (ohne Code)

**Datei:** `Vorbereitung/Texte/Strings_DE.csv`

Alle Texte aus `Vorbereitung/Story_Texte.md` als Tabelle. Das dient zwei Zwecken: Gian nimmt die Sätze auf (14.3) und später übersetzt er sie ins Englische (15.6).

### Spalten (genau diese Reihenfolge)

| Spalte | Inhalt | Beispiel |
|---|---|---|
| `Key` | eindeutiger Schlüssel | `FUNK_H1_01` |
| `Deutsch` | der Satz, **ohne** Regieanweisungen | `Ich seh eure Lampen.` |
| `Englisch` | leer lassen | |
| `Sprecher` | wer spricht: Elias, Stimme, Team, Tagebuch Kälin, Notiz Elias | `Elias` |
| `Stimmung` | ruhig, verzweifelt, kippt, fremd, Gänsehaut | `warm` |
| `Hoehe` | Höhe-Stufe 1 bis 5, Lager, Gipfel, Zufall | `1` |
| `Regie` | Anweisung in eckigen oder kursiven Klammern aus dem Text | `bricht ab, Rauschen` |
| `Quelle` | Abschnitt in Story_Texte.md | `3. Funksprüche, Höhe 2` |

### Regeln
- **Regieanweisungen** wie `*[kippt]*` oder `*(Pause)*` kommen **nicht** in `Deutsch`, sondern in `Regie`.
- **Der Kippe-Punkt** bleibt als Wort im Satz erhalten, nur die Markierung wandert nach `Regie`. Beispiel: `Ich bin – [kippt] – bald bei euch.` wird zu `Deutsch` = `Ich bin bald bei euch.` und `Regie` = `kippt nach „Ich bin“`.
- **Alle Quellen:** Funksprüche (alle 5 Höhen, Lager, Zufall), Tagebuch (10 Seiten), Notizen Elias (7), Voicelines (5), falsche Funkstimmen (5), Gipfel-Dialog, Stufen-Sätze der bösen Stimme. Nichts weglassen.
- **Kein Umbruch in Zellen.** Eine Zeile pro Satz.
- **Anführungszeichen** in der Zelle mit `""` escapen.
- **UTF-8** speichern, Umlaute bleiben.

### Prüfungen (von dir selbst)
- Jeder `Key` kommt nur einmal vor.
- `Deutsch` ist nie leer.
- `Englisch` ist überall leer.
- Die Anzahl der Zeilen steht in der Rückmeldung.

---

## 7. Was du zurückmeldest

Wie bei Übergabe 1, pro Aufgabe:
1. Welche Dateien, welcher Branch, welcher Commit
2. Welche Tests laufen (mit Ausgabe), welche nicht
3. Welche Annahmen du getroffen hast (besonders bei der Pistole und beim Nachladen)
4. Anzahl der Zeilen in `Strings_DE.csv` und welche Quellen du nicht gefunden hast
5. Offene Fragen

---

## 8. Bekannte Lücken

- Die Waffen-Logik kennt keine Abnutzung ausser der Ladehemmung. Die Abnutzung selbst kommt in Phase 8 dazu.
- Das Inventar kennt keine Rucksack-Upgrades. Gian entscheidet später, ob es sie gibt.
- Die Textliste ist eine erste Fassung aus Story_Texte.md. Gian ergänzt neue Sätze, die du dann nachträgst.
