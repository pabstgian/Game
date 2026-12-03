# Regeln für Claude in diesem Repo (SEILSCHAFT)

Dieses Repo enthält Dokumente, Werte-Tabellen, Texte und reine C++17-Logik für das Koop-Kletterspiel SEILSCHAFT. Das Unreal-Projekt liegt nicht hier, sondern nur auf Gians PC.

## Wenn du über GitHub (@claude) einen Auftrag bekommst

- **Nur reines C++17 ohne Unreal.** Keine Unreal-Typen, kein `UCLASS`, keine Engine-Includes. Die Logik muss mit `g++ -std=c++17` bauen und testbar sein.
- **Ordner:** neuer Code unter `Kollege/<Ordner>/` mit eigenem `run_tests.sh` und Tests. Vorbild: `Kollege/Seil_Haken/`, `Kollege/Aufgaben_2/` bis `Kollege/Aufgaben_4/`. Werte-Tabellen unter `Vorbereitung/Werte/`. Sonst nichts ändern.
- **Bestehende Schnittstellen nicht brechen.** Gian baut die Logik in Unreal ein. Nichts umbenennen, nichts in einen Namensraum verschieben, neue Parameter nur mit Standardwert.
- **Zahlen** als Konstanten oben in der Datei oder in CSV-Dateien unter `Vorbereitung/Werte/`, nie mitten in einer Rechnung. Wo im Prompt (`Prompt_Seilschaft.md`) oder in `Vorbereitung/Werte/README.md` schon ein Wert steht, gilt dieser.
- **Tests:** alle `run_tests.sh` unter `Kollege/` müssen am Ende bestehen, auch die alten.
- **Commits:** ein Commit pro Teil, Commit-Nachricht auf Deutsch.
- **Rückmeldung** als `Rueckmeldung.md` im neuen Ordner (Dateien und Commits, Tests mit Ausgabe, Annahmen, offene Fragen, was nicht geschafft wurde). Vorbild: `Kollege/Aufgaben_4/Rueckmeldung.md`.
- **Nie ins Repo:** Mixamo-, Fab- oder Megascans-Dateien, API-Schlüssel, Passwörter.
- **Sprache:** Bezeichner Englisch, Kommentare und Texte Deutsch (Schweizer Schreibweise, „ss“ statt „ß“).

## Wichtige Dateien

- `Prompt_Seilschaft.md`: das ganze Spiel und alle Entscheidungen
- `Vorbereitung/Werte/`: Werte-Tabellen (CSV) und Regeln (`README.md`)
- `Vorbereitung/Story_Texte.md`, `Vorbereitung/Texte/Strings_DE.csv`: Story und alle Texte mit Keys
- `Vorbereitung/Uebergabe_Kollege_*.md`: bisherige Aufträge
