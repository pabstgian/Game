# Prompts für die lokalen Sessions

---

## Prompt 1 – Haupt-PC: CLAUDE.md auf den neuen Stand bringen

In die lokale Session auf dem Haupt-PC einfügen:

```
Bring die CLAUDE.md dieses Projekts auf den neuesten Stand.

1. Hol das Repo pabstgian/Game (Branch ccr-6b5cba73-4t0icb) in einen eigenen Ordner neben dem Unreal-Projekt (git clone bzw. git pull). Nicht in den Unreal-Projektordner.
2. Vergleiche unsere CLAUDE.md mit Teil A von Prompt_Seilschaft.md und mit den Dateien in Vorbereitung/.
3. Übernimm alles Neue in die CLAUDE.md, ohne meine eigenen Verbesserungen zu überschreiben. Neu sind vor allem:
   - Rastplätze: schon unten eher wenige, natürlich aussehende Vorsprünge, sonst Haken in Rissen/Lücken oder Fixseil; Haken im Lager aus Altmetall herstellbar
   - Ausdauer-Werte und Regeln: Vorbereitung/Werte/DT_Ausdauer.csv und Werte/README.md (Max 100, Zielzeiten 45 s klettern, 20 s Überhang, 6 s Kamerad halten, Erholung Karabiner 5/s, fester Untergrund 10/s)
   - Waffen-Werte und erfundene Namen: Vorbereitung/Werte/DT_Waffen.csv
   - Berg-Plan: Vorbereitung/Berg_Plan.md (eine Nordwand, Höhle, Wolkendecke, Gletscherterrasse, Eiswand, Sturmzone, Gipfel, 4 Lager, Wetter meist sonnig, Schweizer Wegweiser)
   - Story: Vorbereitung/Story_Texte.md (Elias Amrein, Expedition Kälin 1986, Fundorte, Funksprüche, bei denen seine Stimme mitten im Satz kippt)
   - Kreaturen: Vorbereitung/Kreaturen_Entwuerfe.md (nur als Richtung, Aussehen später)
4. Schreib in die CLAUDE.md lieber kurze Verweise auf diese Dateien als alles abzuschreiben, damit sie übersichtlich bleibt.
5. Zeig mir am Ende kurz, was du geändert hast.

Für Schritt 1.6: Nutze Vorbereitung/Werte/DT_Ausdauer.csv als DataTable (Anleitung in Werte/README.md).
```

---

## Prompt 2 – Laptop: Pinnwände und Konzeptbilder per Python

In eine lokale Session auf dem Laptop einfügen, im Ordner, in dem das Repo liegt:

```
Arbeite nur mit Python-Skripten. Steuere weder Maus, Tastatur noch Browser-Fenster.

TEIL A – Pinnwände aus den Referenzbildern
1. Hol den neuesten Stand des Repos pabstgian/Game (git pull). Die Bilder liegen in Referenzbilder/ (Ordner Fels, Gipfel, Eis, Sturm, Wald, Expedition).
2. Prüfe, ob es eine Python-Bibliothek gibt, die PureRef-Dateien (.pur) schreiben kann (z.B. auf GitHub nach "PureRef format python" suchen). Nimm sie nur, wenn sie gepflegt wirkt und mit der aktuellen PureRef-Version funktioniert.
   - Wenn ja: Erstelle pro Ordner eine .pur-Datei (Fels.pur, Gipfel.pur, ...) mit allen Bildern, sauber im Raster angeordnet. Ich öffne danach eine davon in PureRef und sage dir, ob es klappt.
   - Wenn nein oder wenn es nicht klappt: Erstelle mit Pillow pro Ordner eine grosse Übersichts-Collage als PNG (Raster, unter jedem Bild der Dateiname klein). Diese kann ich in PureRef hineinziehen. Sag mir dann, dass ich die Ordner zusätzlich von Hand hineinziehen kann (alle Bilder markieren, in PureRef ziehen, Rechtsklick > Arrange > Optimal).
3. Speichere alles unter Referenzbilder/Pinnwaende/. Keine Datei über 25 MB; wenn nötig Bilder verkleinern.

TEIL B – Erste Konzeptbilder der Kreaturen mit Gemini (per API, nicht über die Webseite)
1. Nutze die offizielle Gemini API mit dem Python-SDK google-genai. Schau in der aktuellen Google-Doku nach, welches Gemini-Modell Bilder erzeugt, und nimm das aktuelle.
2. Den API-Schlüssel hole ich selbst in Microsoft Edge auf aistudio.google.com. Sag mir genau, wie ich ihn als Umgebungsvariable GEMINI_API_KEY setze. Schreib den Schlüssel nie in eine Datei im Repo und gib ihn nie aus.
3. Nimm die Bild-Prompts aus Vorbereitung/Kreaturen_Entwuerfe.md (Abschnitt "Prompts für Bild-KIs"): Sturzflieger, Felskrabbler, Tatzelwurm-Variante, Seilnager, Elias Stufe 1 und Elias Stufe 5.
4. Erzeuge pro Prompt 3 Varianten. Wenn die API nur ein Bild pro Anfrage liefert, mach 3 Anfragen. Warte zwischen Anfragen kurz, damit du nicht ins Limit läufst; wenn ein Limit oder Kosten auftauchen, stopp und frag mich.
5. Speichere unter Referenzbilder/Kreaturen/<Name>/variante_1.png usw. und lege daneben eine prompt.txt mit dem verwendeten Prompt und dem Modellnamen.
6. Erstelle danach (wie in Teil A) auch eine Pinnwand bzw. Collage "Kreaturen".

ZUM SCHLUSS
- Committe und pushe alles neue im Repo (Branch ccr-6b5cba73-4t0icb), Commit-Nachricht auf Deutsch.
- Gib mir eine kurze Zusammenfassung: was erstellt wurde, was nicht ging und warum.
```

### Warum per API und nicht über die Gemini-Webseite in Edge?

Ein Skript, das die Webseite in Edge fernsteuert, ist fehleranfällig. Es bricht bei jeder Änderung der Seite, und automatisierte Zugriffe auf die Weboberfläche verstossen meist gegen die Nutzungsbedingungen. Die API ist der offizielle Weg dafür. In Edge holst du nur einmal den Schlüssel. Ob die Bilderzeugung über die API für dich kostenlos ist, hängt vom aktuellen Angebot von Google ab. Die Session soll darum stoppen und nachfragen, sobald Kosten entstehen.
