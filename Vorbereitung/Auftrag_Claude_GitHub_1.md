# Auftrag 1 für Claude auf GitHub (etwa 30 Dollar)

Als neues Issue auf GitHub anlegen. Titel und Text kopieren.

**Titel:**
```
@claude Übergabe 5, Teile E bis H: Gegner, Endkampf, Funk-Regie, Fotos
```

**Text:**
```
@claude

Bitte setz aus Vorbereitung/Uebergabe_Kollege_5.md die Teile E, F, G und H um:
- E: Gegner (DT_Gegner.csv, Verhalten von Sturzflieger, Felskrabbler, Seilnager und Nest, Beute)
- F: Endkampf (5 Stufen, Treffer, Unverwundbarkeit, Voicelines, Festnageln, Flucht, Angriffe pro Stufe)
- G: Funk-Regie (Funk-Höhe aus der Höhe, Auslöser, Lager, Zufall; Keys aus Vorbereitung/Texte/Strings_DE.csv lesen)
- H: Automatische Fotos (Punkte, höchstens 24, höchstens 3 vom gleichen Ereignis, 30 s Abstand)

Die Teile A bis D und I macht jemand anders. Fass sie nicht an.

Halte dich an CLAUDE.md und an die Regeln in Abschnitt 0 der Übergabe:
- reines C++17 ohne Unreal, alles unter Kollege/Aufgaben_5/<Teil>/ mit eigenem run_tests.sh
- bestehende Schnittstellen nicht brechen, Schwierigkeit und Spielerzahl über die vorhandene DifficultyLogic (Kollege/Aufgaben_3/Schwierigkeit) skalieren, nicht neu bauen
- Beutenamen müssen in Vorbereitung/Werte/DT_Items.csv stehen (Test dafür)
- alle Testfälle aus den Tabellen der Übergabe, dazu sinnvolle Randfälle
- ein Commit pro Teil, Commit-Nachricht auf Deutsch
- am Ende müssen alle run_tests.sh unter Kollege/ bestehen, auch die alten

Reihenfolge: E, F, G, H. Wenn das Budget knapp wird, mach lieber E und F sauber fertig und beschreib den Rest als offen.

Zum Schluss: Kollege/Aufgaben_5/Rueckmeldung.md mit Dateien und Commits, Testergebnissen, Annahmen, offenen Fragen und was nicht geschafft wurde. Dann einen Pull Request nach ccr-6b5cba73-4t0icb vorbereiten.
```

---

**Kosten:** Das ist eine grobe Schätzung. Vier grosse Teile mit Tests ergeben voraussichtlich etwa 15 bis 40 Dollar. Genau weiss man es erst nach dem ersten Lauf (Console → Usage). Setz vorher das Monatslimit.

**Wichtig für deinen Kollegen:** Er soll aus Übergabe 5 nur noch die Teile **A bis D** (und optional I) machen. Sonst bauen beide dasselbe.
