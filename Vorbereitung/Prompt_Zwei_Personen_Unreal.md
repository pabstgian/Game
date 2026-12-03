# Prompt für die lokale Session: Unreal-Projekt zu zweit

In die lokale Claude-Session auf Gians Haupt-PC einfügen:

```
Mein Kollege soll ab jetzt auf seinem Desktop-PC zu Hause im Unreal-Projekt mitarbeiten, parallel zu mir. Richte das Projekt dafür ein. Frag mich vor jedem Schritt, der etwas Grosses hochlädt oder Geld kosten könnte.

1. VERSIONSVERWALTUNG FÜR UNREAL
- Das Unreal-Projekt ist (falls noch nicht) in eine Versionsverwaltung zu bringen, die grosse Binärdateien (.uasset, .umap) und Datei-Sperren (Locking) kann. Unreal-Dateien lassen sich nicht zusammenführen, darum muss man sie sperren können.
- Vergleiche kurz mit aktuellen Infos aus dem Netz: GitHub mit Git LFS (Achtung: kleines Gratis-Kontingent für LFS-Speicher und Download), Azure DevOps Repos mit Git LFS, Diversion, Perforce/Helix Core. Kriterien: kostenlos oder günstig für 2 Personen, genug Platz für ein grosses Unreal-Projekt (später mit Megascans), Datei-Sperren, einfach für Schüler. Empfiehl eine Variante und warte auf mein OK.
- Eigenes, privates Repo nur für das Unreal-Projekt (nicht pabstgian/Game, das bleibt für Dokumente und Logik).
- Passende .gitignore für Unreal (Binaries, Intermediate, Saved, DerivedDataCache usw.) und Einstellungen für grosse Dateien und Sperren (bei Git: .gitattributes mit LFS und lockable).
- Prüf, ob wir Fab-/Megascans-Inhalte in einem privaten Team-Repo teilen dürfen (Fab-Lizenz) oder ob jeder sie selbst über sein Konto holen muss.

2. AUFTEILUNG, DAMIT WIR UNS NICHT IN DIE QUERE KOMMEN
- Ich (Gian): Klettern, Seil, Haken, Spielfigur, der Berg.
- Kollege: Menü, Lobby und Online (Phase 15), Gegner (Phase 9), Naturgefahren und Wetter (Phase 10), Rucksack- und Herstellen-Menü.
- Lege Ordner im Content-Bereich an, z.B. Content/Seilschaft/Klettern (ich), Content/Seilschaft/Menue, /Gegner, /Natur, /UI (Kollege), und je eine eigene Test-Map pro Person.
- Gemeinsame Dateien (z.B. GameMode, Spielfigur, Projekteinstellungen, DefaultEngine.ini): nur nach Absprache und mit Sperre.
- C++ unter Source/: beide dürfen, aber in getrennten Dateien. Vor der Arbeit holen, kleine Commits, sauber kompilieren vor dem Hochladen.
- Schreib diese Regeln in die CLAUDE.md des Unreal-Projekts, damit auch die Claude-Session meines Kollegen sie kennt.

3. EINSTIEG FÜR MEINEN KOLLEGEN
Schreib eine kurze Anleitung (Datei im Projekt), was er auf seinem Desktop tun muss:
- genau dieselbe Unreal-Version installieren (Version nennen),
- Visual Studio oder Rider mit den nötigen C++-Teilen,
- Zugang zum Repo, Klonen inkl. grosser Dateien, Projekt öffnen und kompilieren,
- wie Sperren funktionieren (Datei sperren, bearbeiten, hochladen, freigeben),
- was er aus Fab/Megascans selbst holen muss,
- seine reine C++-Logik aus pabstgian/Game (Kollege/...) ist schon teilweise eingebaut: zeig ihm, wo.

4. TEST
- Zum Schluss: Mein Kollege klont das Projekt, kompiliert, und wir verbinden uns online (Schritt 2.3), damit wir Meilenstein B (15 Minuten zusammen an der Testwand) machen können.

Am Ende: kurze Zusammenfassung, was eingerichtet ist und was ich und mein Kollege noch selbst tun müssen.
```
