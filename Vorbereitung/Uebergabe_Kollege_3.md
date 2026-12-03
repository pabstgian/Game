# Übergabe 3 an den Kollegen: Schwierigkeit, Funk und Kälte

**Für:** Kollege, ohne Unreal Engine
**Von:** Gian
**Vorher:** Übergabe 1 und 2 sind im Hauptbranch `ccr-6b5cba73-4t0icb` gemergt. Seitdem neu entschieden:
- Sturmgewehr und Scharfschützengewehr laden **nur gesichert** nach (`DT_Waffen.csv` angepasst).
- **Jede Waffe ausser dem Messer belegt genau 1 Inventarplatz.**
- Nachladen hängend dauert **1.5-mal** so lang (`ReloadTime` in `WeaponLogic`).
- Die Textliste hat 12 neue Zeilen (Geräusche und sichtbare Texte).

---

## 1. Worum es geht

| # | Aufgabe | Schritt im Prompt | Ordner |
|---|---|---|---|
| A | Schwierigkeit und Spielerzahl | 9.1, 15.2 | `Kollege/Aufgaben_3/Schwierigkeit/` |
| B | Voice-Chat und Walkie-Talkie | 14.4 | `Kollege/Aufgaben_3/Funk/` |
| C | Kälte | 10.4 | `Kollege/Aufgaben_3/Kaelte/` |
| D | Textliste für den Unreal-Import (klein) | 15.6 | `Vorbereitung/Texte/` |

Reihenfolge: A, B, C, D. **A zuerst**, weil B und C die Schwierigkeit als Parameter nutzen.

**Wichtig zu den Zahlen:** Viele Werte unten sind **Startwerte**, die Gian beim Testen anpasst. Darum gehören sie in CSV-Dateien oder Konstanten, nie fest in eine Rechnung. Wo im Prompt oder in `Vorbereitung/Werte/README.md` schon eine Zahl steht, gilt diese.

Wenn etwas im Prompt und hier nicht zusammenpasst: nicht raten, Gian fragen.

---

## 2. Setup

Wie bisher auf deinem Branch:
```
git fetch origin
git merge origin/ccr-6b5cba73-4t0icb
```
Danach unter `Kollege/Aufgaben_3/` arbeiten. Gleiche Regeln wie in Übergabe 1 und 2: reines C++17, ohne Zustand testbar, Bezeichner Englisch, ein Commit pro Aufgabe, Commit-Nachricht auf Deutsch, kein Push auf den Hauptbranch. `CsvRows` und `TestUtil.h` aus `Kollege/Seil_Haken/` darfst du erweitern.

---

## 3. Aufgabe A: Schwierigkeit und Spielerzahl

### Neue CSV-Dateien (du legst sie an)

**`Vorbereitung/Werte/DT_Schwierigkeit.csv`**

| Name | AusdauerVerbrauch | AusdauerErholung | GegnerLeben | GegnerSchaden | HakenInKiste | VorraeteInKiste | Auskuehlen | SturmHaeufigkeit | BruechigerFels | FunkReichweite | LaermLocktGegner |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Einsteiger | 0.75 | 1.0 | 0.8 | 0.8 | 1.25 | 1.25 | 0.8 | 0.8 | 0.7 | 1.0 | false |
| Normal | 1.0 | 1.0 | 1.0 | 1.0 | 1.0 | 1.0 | 1.0 | 1.0 | 1.0 | 1.0 | false |
| Expedition | 1.3 | 0.8 | 1.25 | 1.25 | 0.75 | 0.75 | 1.3 | 1.5 | 1.5 | 0.7 | true |

Aus dem Prompt fest: Einsteiger Verbrauch 0.75, Expedition Verbrauch 1.3 und Erholung 0.8, Expedition mit weniger Haken und Vorräten, härterem Wetter, brüchigerem Fels, kürzerer Funk-Reichweite und „Lärm lockt Gegner an“. Die übrigen Zahlen sind Startwerte.

**`Vorbereitung/Werte/DT_Spielerzahl.csv`**

| Spieler | GegnerLeben | GegnerSchaden | GegnerAnzahl |
|---|---|---|---|
| 1 | 1.0 | 1.0 | 1.0 |
| 2 | 1.0 | 1.0 | 1.0 |
| 3 | 1.15 | 1.05 | 1.15 |
| 4 | 1.3 | 1.1 | 1.3 |

Aus dem Prompt: Mit mehr Spielern machen Gegner **etwas mehr Schaden**, haben **etwas mehr Leben**, und es kommen **ein klein wenig mehr** Gegner. 1 Spieler ist nur zum Testen gedacht und zählt wie 2.

### Schnittstelle

```cpp
struct DifficultyRow { /* Felder wie die CSV-Spalten */ };
struct PlayerCountRow { /* Felder wie die CSV-Spalten */ };

// Ausdauer
float ScaledStaminaCost(float baseCost, const DifficultyRow& d);     // Verbrauch mal AusdauerVerbrauch
float ScaledStaminaRecovery(float baseRecovery, const DifficultyRow& d); // Erholung mal AusdauerErholung

// Gegner
float ScaledEnemyHealth(float baseHealth, const DifficultyRow& d, const PlayerCountRow& p);
float ScaledEnemyDamage(float baseDamage, const DifficultyRow& d, const PlayerCountRow& p);
int   ScaledEnemyCount(int baseCount, const PlayerCountRow& p);      // gerundet, mindestens 1, wenn baseCount >= 1

// Lager-Kiste (abgerundet, mindestens 1, wenn base >= 1)
int ScaledCratePitons(int basePitons, const DifficultyRow& d);
int ScaledCrateSupplies(int baseSupplies, const DifficultyRow& d);

// Lärm (nur wenn LaermLocktGegner = true)
// loudness01: 0 = leise, 1 = sehr laut (Schuss, Bohrhaken, Schreien ins Mikrofon)
// Ein Gegner hört den Lärm, wenn er näher ist als loudness01 * kMaxHearingRangeM.
constexpr float kMaxHearingRangeM = 40.0f;   // Startwert
bool NoiseAttractsEnemy(float loudness01, float distanceM, const DifficultyRow& d);

// Zeile für eine Spielerzahl holen (1 bis 4; ausserhalb wird auf 1 bzw. 4 begrenzt)
const PlayerCountRow& RowForPlayers(const std::vector<PlayerCountRow>& rows, int players);
```

### Testfälle

| Test | Erwartung |
|---|---|
| Klettern 1.2/s auf Expedition | 1.56/s |
| Klettern 1.2/s auf Einsteiger | 0.9/s |
| Erholung 10/s auf Expedition | 8/s |
| Gegner 60 Leben, Normal, 2 Spieler | 60 |
| Gegner 60 Leben, Expedition, 4 Spieler | 97.5 (60 × 1.25 × 1.3) |
| 4 Gegner, 3 Spieler | 5 (4 × 1.15 = 4.6, gerundet) |
| 1 Gegner, 4 Spieler | 1 (1.3 gerundet) |
| 8 Haken, Expedition | 6 |
| 1 Haken, Expedition | 1 (nie 0, wenn vorher mindestens 1) |
| Lärm 1.0 in 30 m, Expedition | true |
| Lärm 0.5 in 30 m, Expedition | false (Hörweite 20 m) |
| Lärm 1.0 in 10 m, Normal | false (auf Normal lockt Lärm nicht) |
| `RowForPlayers(rows, 7)` | Zeile für 4 Spieler |
| `RowForPlayers(rows, 0)` | Zeile für 1 Spieler |

Ein Test soll prüfen, dass `DT_Schwierigkeit.csv` die Prompt-Werte enthält (Einsteiger 0.75, Expedition 1.3 und 0.8).

---

## 4. Aufgabe B: Voice-Chat und Walkie-Talkie

Aus dem Prompt: In der Nähe hört man sich direkt, leiser mit der Distanz. Ab einer gewissen Reichweite geht es nur noch über das Walkie-Talkie (Funkgerät), mit Rauschen und Funk-Klang.

### Entscheidungen für diese Aufgabe (Startwerte)
- **Direkt:** volle Lautstärke bis 5 m, dann linear leiser bis 0 bei 30 m.
- **Funk:** nur, wenn **beide** ein Funkgerät tragen **und** der Sprecher die **Funk-Taste** hält (Push-to-Talk). Reichweite 800 m, mal `FunkReichweite` aus der Schwierigkeit.
- **Rauschen:** 0 bis 60 % der Reichweite, dann linear bis 1.0 am Ende der Reichweite. Sturm erhöht das Rauschen um 0.3 (höchstens 1.0).
- **Ausserhalb der Reichweite:** nichts mehr hörbar.
- Nah **und** Funk gleichzeitig ist erlaubt. Im Spiel hört man dann beides, das ist realistisch.

### Schnittstelle

```cpp
constexpr float kDirectFullVolumeM = 5.0f;
constexpr float kDirectMaxRangeM = 30.0f;
constexpr float kRadioRangeM = 800.0f;
constexpr float kRadioNoiseStart = 0.6f;     // ab 60 % der Reichweite
constexpr float kStormNoiseBonus = 0.3f;

struct VoiceResult {
    float directVolume;   // 0..1
    float radioVolume;    // 0..1 (0 = kein Funk)
    float radioNoise;     // 0..1 (nur sinnvoll, wenn radioVolume > 0)
};

VoiceResult EvaluateVoice(float distanceM,
                          bool speakerHasRadio, bool listenerHasRadio, bool radioKeyHeld,
                          bool storm, float radioRangeMultiplier /* aus DT_Schwierigkeit */);
```

### Testfälle

| Test | Erwartung |
|---|---|
| 3 m, kein Funk | direct 1.0, radio 0 |
| 17.5 m, kein Funk | direct 0.5 |
| 30 m | direct 0 |
| 100 m, beide Funk, Taste gehalten | direct 0, radio 1.0, noise 0 |
| 100 m, nur einer hat Funk | radio 0 |
| 100 m, beide Funk, Taste **nicht** gehalten | radio 0 |
| 640 m (80 % von 800), beide Funk, Taste | noise 0.5 |
| 640 m mit Sturm | noise 0.8 |
| 800 m | radio 0 (Ende der Reichweite) |
| 600 m, Expedition (Reichweite 560 m) | radio 0 |
| 10 m, beide Funk, Taste | direct > 0 **und** radio > 0 |

---

## 5. Aufgabe C: Kälte

Aus dem Prompt (Schritt 10.4) und dem Berg-Plan: Kälte spürt man ohne Anzeige. Es wird kälter durch **Höhe, Nacht, Wind, Sturm, Schatten und Nässe**. **Unter den Wolken** (unter etwa 2500 m) spielt Kälte kaum eine Rolle, **über den Wolken** wird es richtig kalt. Folgen: **steife Finger** (Ausdauer sinkt schneller, Zielen unruhiger), zu lange kalt gibt **Erfrierungen** (Schaden). Wärmen: **Lagerfeuer, Biwakschachtel, Sonne, Tee, Daunenjacke, Handschuhe**. Handschuhe: Finger werden später steif, beim Schiessen ist man aber etwas ungenauer.

### Modell (Startwerte)
- **Körperwärme** von 0 (erfroren) bis 100 (warm). Start 100.
- **Kälte-Wert** (0 oder mehr), zusammengesetzt:
  - Höhe: 0 bis 2500 m, dann linear bis 1.0 bei 4350 m (Gipfel)
  - Nacht +0.3, Wind +0.3 × Windstärke (0..1), Sturm +0.6, Schatten +0.2, nass +0.3
  - Sonne −0.3 (nie unter 0)
- **Auskühlen pro Sekunde** = Kälte × 1.0 × Faktoren:
  - Daunenjacke × 0.6
  - Schwierigkeit × `Auskuehlen` aus `DT_Schwierigkeit.csv`
- **Wärmen pro Sekunde:** Lagerfeuer +10, Biwakschachtel +5 (statt Auskühlen, nicht zusätzlich)
- **Tee:** +30 sofort, höchstens bis 100. Eine Portion pro Aufruf.
- **Wirkungen** nach Körperwärme:

| Körperwärme | Wirkung |
|---|---|
| ab 60 | nichts (nur sichtbarer Atem, macht Gian) |
| unter 40 | steife Finger: Ausdauer-Verbrauch × 1.2, Zielwackeln × 1.3 |
| unter 40, **mit Handschuhen** | noch keine steifen Finger |
| unter 25, mit Handschuhen | steife Finger wie oben |
| Handschuhe immer | Zielwackeln × 1.1 (ungenauer) |
| unter 15 | Erfrierung: 1 Schaden pro Sekunde |

### Schnittstelle

```cpp
struct ColdInputs {
    float altitudeM;
    bool night;
    float wind01;       // 0..1
    bool storm;
    bool shade;
    bool wet;
    bool inSun;
    bool jacket;
    bool gloves;
    bool nearFire;      // Lagerfeuer
    bool inShelter;     // Biwakschachtel
};

struct ColdEffects {
    float staminaCostMultiplier;  // 1.0 = normal
    float aimShakeMultiplier;     // 1.0 = normal
    float frostbiteDamagePerSec;  // 0 = keine Erfrierung
};

float Coldness(const ColdInputs& in);
float WarmthAfter(float warmth, const ColdInputs& in, float dt, float difficultyColdMultiplier);
float DrinkTea(float warmth);
ColdEffects GetColdEffects(float warmth, bool gloves);
```

### Testfälle

| Test | Erwartung |
|---|---|
| 2000 m, Tag, kein Wind, trocken | Kälte 0 |
| 2000 m, Nacht | Kälte 0.3 |
| 4350 m, Tag, kein Wind | Kälte 1.0 |
| 4350 m, Sturm | Kälte 1.6 |
| 3000 m in der Sonne, kein Wind | Kälte nie unter 0 |
| 4350 m, Sturm, ohne Jacke, Normal, 10 s, Start 100 | 84 |
| gleich, mit Jacke | 90.4 |
| gleich, Expedition (1.3), ohne Jacke | 79.2 |
| Lagerfeuer, Start 50, 3 s | 80 |
| Lagerfeuer, Start 95, 3 s | 100 (nie über 100) |
| Tee bei 80 | 100 |
| Tee bei 50 | 80 |
| Wärme nie unter 0 | 0 |
| `GetColdEffects(50, false)` | alles 1.0, Schaden 0 |
| `GetColdEffects(30, false)` | Ausdauer 1.2, Zielen 1.3 |
| `GetColdEffects(30, true)` | Ausdauer 1.0, Zielen 1.1 |
| `GetColdEffects(20, true)` | Ausdauer 1.2, Zielen 1.3 × 1.1 |
| `GetColdEffects(10, false)` | Schaden 1.0 pro Sekunde |

---

## 6. Aufgabe D: Textliste für Unreal

Der String-Table-Import von Unreal erwartet die Spalten `Key` und `SourceString`.

- Lege `Vorbereitung/Texte/Strings_DE_Unreal.csv` an, mit genau zwei Spalten: `Key,SourceString`, Inhalt aus `Strings_DE.csv` (Spalte `Deutsch`).
- Schreib ein kleines Programm oder Skript, das diese Datei aus `Strings_DE.csv` erzeugt, damit sie nach Änderungen neu gebaut werden kann. Dazu einen Test, der prüft, dass beide Dateien gleich viele Zeilen und dieselben Keys haben.
- `Strings_DE.csv` selbst nicht verändern.

---

## 7. Was du zurückmeldest

Wie bisher in `Kollege/Aufgaben_3/Rueckmeldung.md`:
1. Dateien, Branch, Commits
2. Tests mit Ausgabe
3. Annahmen (besonders bei der Rundung der Gegner-Anzahl und beim Kälte-Modell)
4. Offene Fragen

---

## 8. Bekannte Lücken

- Die Kälte-Werte sind geschätzt. Ob man in der Sturmzone zu schnell oder zu langsam erfriert, zeigt erst das Spiel.
- Die Lautstärke im Mikrofon (`loudness01`) liefert später der Voice-Chat in Unreal. Hier ist sie nur eine Zahl.
- Wie das Spiel „Sonne“, „Schatten“ und „nass“ erkennt, entscheidet Gian in Unreal. Deine Funktion nimmt sie als fertige Werte entgegen.
