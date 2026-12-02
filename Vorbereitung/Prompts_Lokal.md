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

## Prompt 2 – Laptop: Pinnwände in PureRef (PC-Steuerung erlaubt)

In eine lokale Session auf dem Laptop einfügen (Claude-App mit Computer-Steuerung):

```
Erstelle mir in PureRef Pinnwände aus den Referenzbildern. Du darfst dafür meinen PC steuern (Maus, Tastatur, Fenster).

Vorbereitung
1. Hol den neuesten Stand des Repos pabstgian/Game (Branch ccr-6b5cba73-4t0icb) per git pull. Die Bilder liegen in Referenzbilder/: Fels, Gipfel, Eis, Sturm, Wald, Expedition und, falls vorhanden, Kreaturen.
2. Prüfe, ob PureRef installiert ist. Wenn nicht, sag es mir, ich installiere es selbst von pureref.com.

Pro Ordner eine Pinnwand
3. Versuche zuerst den schnellen Weg: PureRef mit allen Bildern des Ordners als Argumente starten (PureRef.exe bild1.jpg bild2.jpg ...). Wenn das nicht geht, nimm den Weg über die Oberfläche:
   - PureRef öffnen (leere Pinnwand)
   - im Explorer den Ordner öffnen, alle Bilder markieren (nur .jpg/.png, keine QUELLEN.md) und in das PureRef-Fenster ziehen
4. Alles markieren (Ctrl+A), Rechtsklick > Arrange > Optimal.
5. Oben links eine Textnotiz mit dem Ordnernamen hinzufügen (Rechtsklick > Text), z.B. "FELS".
6. Speichern als Referenzbilder/Pinnwaende/<Ordner>.pur (z.B. Fels.pur).
7. Für den nächsten Ordner eine neue, leere Pinnwand öffnen und wiederholen.

Regeln
- Nur PureRef, den Explorer und das Terminal benutzen. Keine anderen Programme, keine Browser-Logins, nichts löschen.
- Wenn ein Dialog auftaucht, den du nicht verstehst, stopp und frag mich.
- Keine .pur-Datei über 25 MB. Wenn eine grösser wird, sag es mir, dann teilen wir sie auf.

Zum Schluss
- Prüf, dass jede .pur-Datei sich wieder öffnen lässt.
- Committe und pushe Referenzbilder/Pinnwaende/ ins Repo (Commit-Nachricht auf Deutsch).
- Gib mir eine kurze Zusammenfassung.
```

Die Konzeptbilder der Kreaturen erstellt die Cloud-Session und legt sie unter `Referenzbilder/Kreaturen/` ab. Sind sie schon im Repo, baut dieser Prompt die Pinnwand „Kreaturen“ gleich mit.

---

## Prompt 3 – Laptop: Konzeptbilder mit Gemini über den Browser von Claude

In die Claude-Desktop-App auf dem Laptop einfügen. Am besten nutzt du den eingebauten Browser der App, alternativ Claude in Chrome:

```
Erstelle mit Gemini (gemini.google.com) erste Konzeptbilder für die Kreaturen meines Spiels. Benutze dafür den Browser (eingebauter Browser der App oder Claude in Chrome).

1. Öffne gemini.google.com. Falls ich nicht angemeldet bin, warte, bis ich mich selbst anmelde. Gib nie selbst Passwörter ein.
2. Hol den neuesten Stand des Repos pabstgian/Game (git pull). Die Bild-Prompts stehen in Vorbereitung/Kreaturen_Entwuerfe.md im Abschnitt "Prompts für Bild-KIs": Sturzflieger, Felskrabbler, Tatzelwurm-Variante, Seilnager, Elias Stufe 1, Elias Stufe 5.
3. Für jeden Prompt: in einem neuen Chat eingeben, auf das Bild warten, das Bild herunterladen. Danach im selben Chat "Mach noch eine Variante mit anderer Pose und anderem Licht" schreiben und auch diese herunterladen. Also 2 Bilder pro Kreatur.
4. Arbeite in normalem Tempo, ein Prompt nach dem anderen. Wenn Gemini ein Limit meldet oder etwas verweigert, stopp und sag es mir.
5. Verschiebe die Bilder nach Referenzbilder/Kreaturen/<Name>/ (z.B. Sturzflieger/variante_1.png) und lege daneben eine prompt.txt mit dem Prompt.
6. Committe und pushe ins Repo (Branch ccr-6b5cba73-4t0icb, Commit-Nachricht auf Deutsch).
7. Gib mir eine kurze Zusammenfassung und zeig mir die Bilder.
```

Danach kann Prompt 2 die Pinnwand „Kreaturen“ aus diesen Bildern bauen.
