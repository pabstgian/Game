# Prompt für die lokale Session: Claude auf GitHub prüft und programmiert

In die lokale Claude-Session auf dem Haupt-PC einfügen:

```
Richte für mein Repo pabstgian/Game eine automatische Prüfung auf GitHub ein, die mit meinem API-Guthaben aus der Claude Console läuft (100 Dollar). Das Guthaben ist nicht mein Claude-Abo, mit dem du gerade läufst: Diese Session bleibt auf dem Abo. Falls Claude Code meldet, dass mein Login abläuft, sag es mir, ich mache dann /login.

Ausgangslage:
- Mein Kollege pusht reine C++17-Logik unter Kollege/ auf den Branch claude/hopeful-clarke-pvqbc2. Jeder Ordner unter Kollege/ hat ein run_tests.sh (g++, keine Unreal-Abhängigkeit).
- Ich merge seine Arbeit danach in den Hauptbranch ccr-6b5cba73-4t0icb.
- Die Regeln und Werte stehen in Prompt_Seilschaft.md, Vorbereitung/Werte/ (CSV-Dateien und README.md), Vorbereitung/Story_Texte.md, Vorbereitung/Texte/ und in den Übergabe-Dateien Vorbereitung/Uebergabe_Kollege_*.md.

Ziel: Bei jedem Push auf den Branch des Kollegen läuft automatisch:
1. TESTS (ohne KI, kostet kein Guthaben): alle Kollege/*/run_tests.sh auf ubuntu-latest mit g++. Ergebnis pro Ordner sichtbar.
2. PRÜFUNG DURCH CLAUDE (kostet Guthaben): Claude liest, was seit dem letzten Stand von ccr-6b5cba73-4t0icb neu ist, und schreibt einen kurzen Bericht auf Deutsch:
   - Was ist neu (welcher Teil welcher Übergabe)?
   - Laufen die Tests? Wenn nicht: warum vermutlich?
   - Widersprüche zu Vorbereitung/Werte/, zum Prompt oder zur Übergabe (z.B. ein Wert im Code anders als in der CSV, eine Regel falsch umgesetzt)?
   - Wurden bestehende Schnittstellen gebrochen (umbenannt, Parameter ohne Standardwert)?
   - Empfehlung: mergen ja oder nein, und was vorher zu beheben ist.
   Claude ändert dabei nichts am Code und pusht nichts. Nur lesen und berichten.

Umsetzung:
- Nutze die offizielle Claude Code GitHub Action von Anthropic. Lies ihr README und die Doku, rate keine Eingaben oder Optionen. In Claude Code gibt es dafür vermutlich /install-github-app; prüf, ob das passt.
- Workflow-Datei unter .github/workflows/, im Hauptbranch ccr-6b5cba73-4t0icb committen. Sag mir, ob sie auch auf dem Branch des Kollegen liegen muss, damit sie dort läuft (er merged vor jeder Aufgabe den Hauptbranch in seinen Branch).
- Auslöser: Push auf claude/hopeful-clarke-pvqbc2, ausserdem manuell startbar (workflow_dispatch) zum Testen.
- Die Claude-Prüfung nur starten, wenn sich unter Kollege/ oder Vorbereitung/ etwas geändert hat.
- Bei mehreren Pushes kurz hintereinander nur den letzten prüfen (laufende Läufe abbrechen).
- Bericht dort ablegen, wo ich ihn leicht finde: als Kommentar am Commit und in der Zusammenfassung des Workflow-Laufs. Schlag vor, was besser ist.
- Kosten begrenzen: maximale Anzahl Runden für Claude, Modell claude-opus-5-5. Sag mir, was ein Lauf ungefähr kostet.
- Rechte im Workflow so klein wie möglich: Code nur lesen, Kommentare schreiben.
- Der API-Schlüssel kommt als Repository-Secret ANTHROPIC_API_KEY. Schreib ihn nie in eine Datei. Sag mir genau, wo ich ihn eintragen muss.

TEIL 2: Claude programmiert auch selbst (virtueller Kollege)
- Wenn ich auf GitHub ein Issue anlege (z.B. mit dem Inhalt einer Übergabe-Datei) und @claude darin erwähne, soll Claude:
  1. einen eigenen Branch anlegen (nie direkt auf ccr-6b5cba73-4t0icb pushen),
  2. die Aufgabe als reine C++17-Logik mit Tests unter Kollege/ umsetzen, genau wie mein Kollege bisher (Vorbild: Kollege/Seil_Haken, Kollege/Aufgaben_2 bis 4),
  3. alle run_tests.sh laufen lassen und nur weitermachen, wenn sie bestehen,
  4. einen Pull Request nach ccr-6b5cba73-4t0icb öffnen, mit einer Rückmeldung wie Kollege/Aufgaben_4/Rueckmeldung.md (Dateien, Tests, Annahmen, offene Fragen).
- Die Prüfung aus Teil 1 soll auch bei diesen Pull Requests laufen.
- Lege im Repo eine CLAUDE.md mit den Regeln für Claude auf GitHub an: nur reines C++17 ohne Unreal, Zahlen in CSV oder Konstanten, bestehende Schnittstellen nicht brechen (neue Parameter nur mit Standardwert), nur unter Kollege/ und Vorbereitung/Werte/ ändern, ein Commit pro Teil, Commit-Nachrichten auf Deutsch, Mixamo-/Fab-/Megascans-Dateien nie ins Repo.
- Kosten begrenzen: maximale Anzahl Runden pro Auftrag. Schätz mir, was eine kleine und eine grosse Übergabe kostet.
- Unreal kann Claude auf GitHub nicht bedienen. Alles, was den Editor braucht, bleibt bei dir in der lokalen Session.

Zum Schluss:
- Starte den Workflow einmal manuell und zeig mir das Ergebnis.
- Teste Teil 2 mit einem kleinen Issue, z.B. Teil A aus Vorbereitung/Uebergabe_Kollege_5.md, falls mein Kollege den noch nicht gemacht hat.
- Sag mir, was der Lauf gekostet hat (Tokens) und wie viele GitHub-Actions-Minuten er gebraucht hat.
- Liste auf, was ich selbst tun muss.
```

---

## Was du selbst tun musst

1. **Ausgabenlimit:** In der Claude Console unter Settings → Limits ein Monatslimit setzen, zum Beispiel 50 Dollar.
2. **API-Schlüssel:** In der Console einen Schlüssel erstellen und auf GitHub unter Settings → Secrets and variables → Actions als `ANTHROPIC_API_KEY` eintragen, oder so, wie es die Session dir sagt.
3. **GitHub Actions:** Private Repos haben ein monatliches Gratis-Kontingent an Minuten. Die Tests brauchen pro Lauf nur wenige Minuten.

## Später

- **Übersetzungsskript** (Strings_DE.csv → Englisch), sobald die Texte fertig sind

- **Wöchentlicher Konsistenz-Check** von Prompt, Werten, Texten und Code
