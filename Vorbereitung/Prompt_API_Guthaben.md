# Prompt für die lokale Session: API-Guthaben aus der Claude Console nutzen

In die lokale Claude-Session auf dem Haupt-PC einfügen:

```
Ich habe 100 Dollar API-Guthaben in der Claude Console (platform.claude.com). Das ist etwas anderes als mein Claude-Abo, mit dem du gerade läufst: Das Guthaben bezahlt API-Aufrufe aus Skripten und GitHub, nicht diese Session.

Wichtig zur Sicherheit:
- Nutze für diese Session weiter mein Abo. Falls Claude Code meldet, dass mein Login abläuft, sag es mir, ich mache dann /login. Diese Session soll nicht über das Console-Guthaben laufen.
- Schreib den API-Schlüssel nie in eine Datei, ins Repo oder ins Spiel. Auf diesem PC melde ich mich mit "ant auth login" an (oder setze ANTHROPIC_API_KEY selbst als Umgebungsvariable). Für GitHub kommt der Schlüssel als Repository-Secret.
- Bevor etwas Geld kostet: Schätz die Kosten mit Token-Zählung ab und frag mich, wenn ein Lauf mehr als 1 Dollar kostet.
- Ich setze in der Console ein Monatslimit (Settings > Limits).

Lies für den Code die offizielle Anthropic-Doku bzw. das Python-SDK "anthropic" (falls du einen Skill für die Claude API hast, nutze ihn). Nimm das Modell claude-opus-5-5. Rate keine SDK-Funktionen.

AUFGABE 1 (zuerst): Übersetzungsskript Deutsch -> Englisch (Schritt 15.6)
1. Hol den neuesten Stand des Repos pabstgian/Game (Branch ccr-6b5cba73-4t0icb).
2. Quelle: Vorbereitung/Texte/Strings_DE.csv (Spalten Key, Deutsch, Englisch, Sprecher, Stimmung, Hoehe, Regie, Quelle).
   Strings_DE.csv NICHT verändern: ein Test prüft, dass die Spalte Englisch dort leer bleibt.
3. Lege zuerst eine Wortliste Vorbereitung/Texte/Glossar.csv an (Deutsch, Englisch) mit Begriffen, die immer gleich übersetzt werden: z.B. Seilschaft, "Seilschaft eins" (Elias' Funk-Rufname), Basis, Lager, Biwak, Biwakschachtel, Fixseil, Steigklemme, Haken, Karabiner, die Stimme, Sturzflieger, Felskrabbler, Seilnager, Tatzelwurm, Expedition Kälin, Wegweiser-Texte. Schlag mir die Übersetzungen vor und warte auf mein OK, bevor du übersetzt.
4. Schreib ein Python-Skript (Kollege/Werkzeuge/translate_strings.py oder ähnlich), das:
   - alle Zeilen übersetzt und dabei Sprecher, Stimmung, Regie und das Glossar als Kontext mitgibt (Ton und Stimmung sollen erhalten bleiben: Elias warm und müde, die böse Stimme ruhig und unheimlich, Tagebuch 1986 nüchtern),
   - Satzzeichen wie „…“ und Gedankenstriche sinnvoll ins Englische überträgt,
   - die Antwort als strukturiertes JSON (Key -> Englisch) anfordert, nicht als freien Text,
   - nur Zeilen übersetzt, die neu sind oder deren deutscher Text sich geändert hat (z.B. über einen Hash), damit spätere Läufe fast nichts kosten,
   - zwei Dateien schreibt: Vorbereitung/Texte/Strings_EN.csv (Key, English, Sprecher, Stimmung, Hoehe) und Vorbereitung/Texte/Strings_EN_Unreal.csv (Key, SourceString) für den String-Table-Import in Unreal,
   - vor dem Lauf die geschätzten Kosten ausgibt und nach dem Lauf die tatsächlichen Tokens.
5. Ein kleiner Test: gleiche Keys wie in Strings_DE.csv, keine leeren Übersetzungen, keine Regie-Zeichen [ ] * ( ) im englischen Text.
6. Zeig mir 10 Beispielzeilen, bevor du committest. Dann commit und push.

AUFGABE 2 (danach): Automatische Prüfung des Kollegen-Codes auf GitHub
- Mein Kollege pusht reine C++-Logik unter Kollege/ auf den Branch claude/hopeful-clarke-pvqbc2. Ich merge danach in ccr-6b5cba73-4t0icb.
- Richte ein, dass bei jedem Push auf diesen Branch auf GitHub:
  1. alle run_tests.sh unter Kollege/ laufen (das geht ohne KI, kostet nichts),
  2. danach Claude die Änderungen prüft und einen kurzen Bericht schreibt: Was ist neu, laufen die Tests, gibt es Fehler oder Widersprüche zu Vorbereitung/Werte/ und zum Prompt.
- Nutze dafür die offizielle Claude Code GitHub Action (in Claude Code gibt es dafür /install-github-app, prüf das in der Doku). Der API-Schlüssel kommt als Secret ANTHROPIC_API_KEY ins Repo, nicht in eine Datei.
- Begrenze die Kosten pro Lauf (z.B. maximale Anzahl Runden) und sag mir, was ein Lauf ungefähr kostet.
- Erst Aufgabe 1 fertig machen.

NICHT bauen: Claude direkt im Spiel (z.B. live antwortender Elias). Der Schlüssel wäre im Spiel auslesbar, und jede Runde würde Geld kosten.

Am Ende: kurze Zusammenfassung, was gebaut ist, was es gekostet hat und was ich noch selbst tun muss (z.B. Secret auf GitHub eintragen).
```

---

## Was das Guthaben sonst noch kann (später)

- **Testbögen auswerten:** ausgefüllte Testbögen der Kollegen zusammenfassen lassen.
- **Weitere Texte:** Varianten für zufällige Funksprüche, Item-Beschreibungen, zusätzliche Tagebuchseiten, immer von dir geprüft.
- **Günstig bei grossen Mengen:** Die Batch-API kostet die Hälfte und eignet sich für alles, was nicht sofort fertig sein muss.
