# Übergabe an den Kollegen: Seil (Phase 3) und Haken (Phase 4)

**Für:** Kollege, ohne Unreal Engine
**Von:** Gian
**Stand:** Gian ist bei Schritt 1.7 (Klettern allein)

---

## 1. Worum es geht

Das Spiel heisst SEILSCHAFT: Koop-Kletterspiel in Unreal Engine 5, 2 bis 4 Spieler am Seil, Alpen-Nordwand mit Fantasy-Kreaturen.

Du übernimmst die **Logik** für zwei Teile:
- **Seil** (Schritte 3.2 und 3.3 im Prompt): Abstandsregel und Festkrallen
- **Haken** (Schritte 4.1 bis 4.4 im Prompt): Haken-Vorrat, Haltbarkeit, Warnung, Ausschlagen

Das Klettern selbst (Phase 1 und 2) macht Gian. Du fasst die Dateien dafür nicht an.

Vollständige Regeln stehen in:
- `Prompt_Seilschaft.md` (Abschnitt „Systeme“, Schritte 3 und 4)
- `Vorbereitung/Werte/DT_Ausdauer.csv` (Festkrallen: 16.7 Ausdauer pro Sekunde)
- `Vorbereitung/Werte/README.md`

---

## 2. Setup (einmalig)

1. Repo klonen: `git clone https://github.com/pabstgian/Game` (du brauchst Zugriff, Gian lädt dich ein)
2. Eigenen Branch anlegen:
   ```
   git checkout -b kollege/seil-haken ccr-6b5cba73-4t0icb
   ```
3. Alles, was du schreibst, unter **`Kollege/Seil_Haken/`** ablegen. Dort liegen nur reine C++-Dateien, keine Unreal-Dateien.

**Unreal musst du nicht installieren.** Deine Logik ist reines C++17 ohne Engine-Abhängigkeit. Du kannst sie mit einem normalen Compiler bauen und testen (`g++ -std=c++17` oder `clang++`, unter Windows z.B. über Visual Studio oder MSYS2).

---

## 3. Regeln

- **Nur reines C++17.** Keine `#include "CoreMinimal.h"`, keine `UCLASS`, keine `FVector` aus Unreal. Stattdessen eigene einfache Typen (siehe Schnittstellen unten).
- **Bezeichner auf Englisch**, Kommentare dürfen Deutsch sein.
- **Keine Zahlen im Code festschreiben.** Werte als Parameter oder Konstanten oben in der Datei, damit Gian sie später in Unreal einstellen kann.
- **Jede Funktion ist ohne Zustand testbar.** Keine globalen Variablen, kein Zufall ohne Parameter.
- **Ein Commit pro Teil** (Seil, dann Haken). Commit-Nachricht auf Deutsch.
- **Kein Push auf `ccr-6b5cba73-4t0icb`.** Nur auf deinen eigenen Branch. Gian führt zusammen.

---

## 4. Aufgabe A: Seil

**Dateien:** `Kollege/Seil_Haken/RopeLogic.h` und `RopeLogic.cpp`

### Typen

```cpp
struct Vec3 { float x, y, z; };
```

### Schnittstelle

```cpp
// Abstand, den das Seil höchstens erlaubt (in Metern, entspricht Schritt 3.2)
constexpr float kMaxRopeLength = 10.0f;

// Gibt die Korrektur für Spieler B zurück, damit der Abstand zu A höchstens maxLength beträgt.
// Liefert (0,0,0), wenn der Abstand im Rahmen ist.
// stiffness 0..1: wie stark gezogen wird (0 = gar nicht, 1 = sofort auf die Grenze).
Vec3 ComputeRopeCorrection(Vec3 posA, Vec3 posB,
                           float maxLength = kMaxRopeLength,
                           float stiffness = 0.5f);

// Festkrallen (Schritt 3.3): Ausdauer sinkt pro Sekunde um clingCostPerSec.
// Gibt die neue Ausdauer zurück, nie unter 0.
float StaminaAfterCling(float stamina, float dt, float clingCostPerSec = 16.7f);

// Kann man sich noch festkrallen? (Ausdauer über 0)
bool CanKeepClinging(float stamina);
```

### Testfälle

| Test | Erwartung |
|---|---|
| A und B 9 m auseinander | Korrektur = (0,0,0) |
| A und B 10 m auseinander | Korrektur = (0,0,0) |
| A und B 12 m auseinander, stiffness 1.0 | Nach Anwendung der Korrektur ist der Abstand genau 10 m |
| A und B 12 m auseinander, stiffness 0.5 | Abstand liegt zwischen 10 und 12 m, Korrektur zeigt zu A hin |
| Gleiche Position | Korrektur = (0,0,0), kein Absturz (keine Division durch 0) |
| Festkrallen, Start 100, dt = 1.0 | 83.3 |
| Festkrallen, Start 100, 6 Sekunden | ca. 0 (Gian will etwa 6 Sekunden Halten) |
| Festkrallen, Start 5, dt = 1.0 | 0 (nie negativ) |
| `CanKeepClinging(0.0)` | false |

---

## 5. Aufgabe B: Haken

**Dateien:** `Kollege/Seil_Haken/PitonLogic.h` und `PitonLogic.cpp`

### Schnittstelle

```cpp
constexpr int kMaxPitonsPerPerson = 8;   // Vorrat (Schritt 4.1)
constexpr int kMinFalls = 1;             // Haltbarkeit: 1 bis 3 Stürze (Schritt 4.4)
constexpr int kMaxFalls = 3;

struct Piton {
    int fallsLeft;      // wie viele Stürze der Haken noch hält
    bool bent;          // sichtbar verbogen (Warnung)
};

// Neuer Haken mit zufälliger Haltbarkeit zwischen kMinFalls und kMaxFalls.
// Zufall über einen übergebenen Wert (0..1), damit es testbar bleibt.
Piton NewPiton(float randomValue01);

// Ein Sturz, der über den Haken aufgefangen wird.
// Reduziert fallsLeft um 1. Bei 1 verbiegt sich der Haken (bent = true).
// Bei 0 reisst er (siehe PitonBroke).
Piton ApplyFall(Piton p);

// Hat der Haken keine Haltbarkeit mehr? (Haken reisst)
bool PitonBroke(const Piton& p);

// Warnung vor dem Reissen (Schritt 4.4: verbiegen, Funken, bröckelnder Fels)
bool PitonWarning(const Piton& p);

// Darf man einen Haken setzen? (nur in Fels oder Riss, Vorrat unter Maximum)
bool CanPlacePiton(int pitonsHeld, bool onRockOrCrack);

// Darf man einen Haken ausschlagen? (Schritt 4.4: nur der Letzte in der Seilschaft)
bool CanRemovePiton(bool isLastInRope);
```

### Testfälle

| Test | Erwartung |
|---|---|
| `NewPiton(0.0)` | fallsLeft = 1 |
| `NewPiton(1.0)` | fallsLeft = 3 |
| `NewPiton(0.5)` | fallsLeft = 2 |
| Haken mit fallsLeft = 3, ein Sturz | fallsLeft = 2, bent = false |
| Haken mit fallsLeft = 2, ein Sturz | fallsLeft = 1, bent = true |
| Haken mit fallsLeft = 1, ein Sturz | fallsLeft = 0, `PitonBroke` = true |
| `PitonWarning` bei fallsLeft = 1 | true |
| `PitonWarning` bei fallsLeft = 3 | false |
| `CanPlacePiton(8, true)` | false (Vorrat voll) |
| `CanPlacePiton(7, false)` | false (kein Fels, z.B. Eis braucht eine Schraube) |
| `CanPlacePiton(7, true)` | true |
| `CanRemovePiton(false)` | false |
| `CanRemovePiton(true)` | true |

---

## 6. Aufgabe C (optional): Werte einlesen

Die CSV-Dateien `Vorbereitung/Werte/DT_Ausdauer.csv` und `DT_Waffen.csv` liegen im Repo. Schreib dazu eine kleine Funktion, die eine CSV-Zeile in einen Struct wandelt. Das ist unkritisch und zum Üben gut. Die Spaltennamen stehen in der ersten Zeile.

---

## 7. Was du zurückmeldest

Schreib Gian kurz:
1. **Welche Dateien** du geschrieben hast und in welchem Branch sie liegen
2. **Welche Tests laufen** und welche nicht (mit Ausgabe, wenn etwas fehlschlägt)
3. **Welche Annahmen** du getroffen hast, die Gian prüfen sollte, zum Beispiel bei der Korrektur der Seilabstände
4. **Offene Fragen**

---

## 8. Bekannte Lücken

- Die Logik ist noch nicht im Spiel. Gian baut die Anbindung an Unreal, und dabei kann sich die Schnittstelle leicht ändern.
- Die Seilregel in Unreal wirkt über den Netzwerk-Server. Deine Funktion berechnet nur die Korrektur, Gian entscheidet, wie sie angewendet wird.
- Die Ausdauer kommt in der echten Anwendung aus Gians Code. Deine Funktion nimmt sie nur als Zahl entgegen.
