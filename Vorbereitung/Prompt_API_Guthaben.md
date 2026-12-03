# Prompt für die lokale Session: Claude programmiert auf GitHub

In die lokale Claude-Session auf dem Haupt-PC einfügen:

```
Richte für mein Repo pabstgian/Game ein, dass Claude auf GitHub für mich programmiert, bezahlt mit meinem API-Guthaben aus der Claude Console (100 Dollar). Das Guthaben ist nicht mein Claude-Abo, mit dem du gerade läufst: Diese Session bleibt auf dem Abo. Falls Claude Code meldet, dass mein Login abläuft, sag es mir, ich mache dann /login.

Ausgangslage:
- Im Repo liegt reine C++17-Logik unter Kollege/ (Seil_Haken, Aufgaben_2 bis 4), jeder Ordner mit run_tests.sh (g++, keine Unreal-Abhängigkeit). Bisher hat das mein Kollege gebaut.
- Hauptbranch: ccr-6b5cba73-4t0icb.
- Regeln und Werte: Prompt_Seilschaft.md, Vorbereitung/Werte/ (CSV-Dateien und README.md), Vorbereitung/Story_Texte.md, Vorbereitung/Texte/, Vorbereitung/Uebergabe_Kollege_*.md.

Ziel: Wenn ich auf GitHub ein Issue anlege (z.B. mit dem Inhalt einer Übergabe-Datei) und @claude darin erwähne, soll Claude:
1. einen eigenen Branch anlegen (nie direkt auf ccr-6b5cba73-4t0icb pushen),
2. die Aufgabe als reine C++17-Logik mit Tests unter Kollege/ umsetzen, so wie bisher (Vorbild: Kollege/Seil_Haken, Kollege/Aufgaben_2 bis 4),
3. alle run_tests.sh laufen lassen und nur weitermachen, wenn sie bestehen,
4. einen Pull Request nach ccr-6b5cba73-4t0icb öffnen, mit einer Rückmeldung wie Kollege/Aufgaben_4/Rueckmeldung.md (Dateien, Tests, Annahmen, offene Fragen).
Ich prüfe und merge selbst. Keine zusätzliche automatische KI-Prüfung.

Umsetzung:
- Nutze die offizielle Claude Code GitHub Action von Anthropic. Lies ihr README und die Doku, rate keine Eingaben oder Optionen. In Claude Code gibt es dafür vermutlich /install-github-app; prüf, ob das passt.
- Lege im Repo eine CLAUDE.md mit den Regeln für Claude auf GitHub an: nur reines C++17 ohne Unreal, Zahlen in CSV oder Konstanten, bestehende Schnittstellen nicht brechen (neue Parameter nur mit Standardwert), nur unter Kollege/ und Vorbereitung/Werte/ ändern, ein Commit pro Teil, Commit-Nachrichten auf Deutsch, Mixamo-/Fab-/Megascans-Dateien nie ins Repo.
- Modell claude-opus-5-5. Kosten begrenzen: maximale Anzahl Runden pro Auftrag. Schätz mir, was eine kleine und eine grosse Übergabe kostet.
- Rechte im Workflow so klein wie nötig.
- Der API-Schlüssel kommt als Repository-Secret ANTHROPIC_API_KEY. Schreib ihn nie in eine Datei. Sag mir genau, wo ich ihn eintragen muss.
- Unreal kann Claude auf GitHub nicht bedienen. Alles, was den Editor braucht, bleibt bei dir in der lokalen Session.

Zum Schluss:
- Teste es mit einem kleinen Issue, z.B. Teil A aus Vorbereitung/Uebergabe_Kollege_5.md, falls mein Kollege den noch nicht gemacht hat.
- Sag mir, was der Lauf gekostet hat (Tokens) und wie viele GitHub-Actions-Minuten er gebraucht hat.
- Liste auf, was ich selbst tun muss.
```

---

## Was du selbst tun musst

1. **Ausgabenlimit:** In der Claude Console unter Settings → Limits ein Monatslimit setzen, zum Beispiel 50 Dollar.
2. **API-Schlüssel:** In der Console einen Schlüssel erstellen und auf GitHub als Secret `ANTHROPIC_API_KEY` eintragen. Die Session sagt dir, wo genau.

## Später

- **Übersetzungsskript** (Strings_DE.csv → Englisch), sobald die Texte fertig sind
- **Wöchentlicher Konsistenz-Check** von Prompt, Werten, Texten und Code
