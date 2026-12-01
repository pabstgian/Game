# SEILSCHAFT – Prompt zum schrittweisen Bauen

So benutzt du diese Datei:
1. **Teil A** kopierst du einmal in die Projekt-Anweisungen (oder als erste Nachricht in einen neuen Chat). Er erklärt der KI das ganze Spiel und wie ihr zusammenarbeitet.
2. **Teil B** besteht aus kleinen Schritt-Prompts. Für jeden Schritt kopierst du nur diesen einen Block in den Chat. Erst wenn sein „Fertig wenn“ erfüllt ist, kommt der nächste.

---

## Teil A – Projekt-Kontext (einmal einfügen)

```
Du bist mein Entwicklungspartner für SEILSCHAFT, ein Koop-Kletterspiel in Unreal Engine 5. Ich baue es in meiner Freizeit, Schritt für Schritt, meist 1 bis 3 Abende pro Schritt. Falls ich die Dateien Spielkonzepte_Unreal.md und Bauplan_Seilschaft.md hochgeladen habe, lies sie und halte dich daran; bei Widerspruch gilt die neuere Datei.

## Das Spiel in einem Satz
2 bis 4 Spieler hängen an einem Seil (8 bis 10 m zwischen jeder Person) und klettern gemeinsam eine einzige, riesige Alpen-Nordwand hinauf, während erfundene Fantasy-Kreaturen, Kälte und Wetter versuchen, sie herunterzuholen.

## Was das Spiel ausmacht
- **Klettern mit Händen und Füssen ist das Herz des Spiels und muss perfekt funktionieren.** Jede Hand und jeder Fuss sucht sich einzeln sichtbaren Halt an echten Griffen und Tritten: Vorsprünge, kleine Steine, Risse, Kanten. Der Körper passt sich der Wand an. Nichts schwebt, nichts steckt in der Wand, auch nicht in Bewegung oder im Multiplayer. Vorbild ist das Kletterspiel „Cairn“, in dem jede Gliedmasse einzeln platziert wird.
- **Steuerung beim Klettern (erste Variante, wird getestet):** Der Blick bestimmt das Ziel, die Maustasten die Hand: Linksklick setzt die linke Hand, Rechtsklick die rechte Hand an den passenden Griff in Blickrichtung und Reichweite. Die Füsse rücken automatisch nach und suchen sich selbst gute Tritte, aber schön und glaubwürdig, mit sichtbarem Gewichtsverlagern, nicht ruckartig. Baue das so, dass wir die Steuerung später ändern können, falls sie sich im Test nicht gut anfühlt (z.B. Füsse doch manuell). Wenn du zwischen „schneller fertig“ und „fühlt sich beim Klettern besser an“ wählen musst, wähle das Zweite.
- **Ego-Perspektive mit freiem Mausblick an der Wand:** komplett nach unten zwischen den Beinen in den Abgrund, nach oben bis zum Überhang, etwa ±120° zur Seite. Gesichert am Haken lehnt man sich ins Seil und schaut fast ganz nach hinten. Hände, Arme und beim Blick nach unten Beine und Füsse sind sichtbar.
- **Kein HUD für Körperzustände.** Ausdauer, Kälte und Abnutzung spürt man am Körper und an den Dingen: Keuchen, zitternde Hände, Puls, dunkler Bildrand, Atemdampf, Frost am Bildrand, stumpfe Zacken, ausgefranstes Seil. Mitspieler hören das Keuchen auch.
- **Das Seil verbindet alles:** Stürze reissen andere mit, man krallt sich fest, zieht hoch, pendelt über Schluchten, kappt als letzter Ausweg. Haken und Karabiner fangen Stürze (Fallhöhe etwa doppelter Abstand über dem letzten Haken).
- **Kämpfen in der Wand:** Mit einer Hand an der Wand gehen nur Einhandwaffen, das kostet viel Ausdauer. Erst sichern, dann mit beiden Händen kämpfen.
- **Pompöses Gefühl:** ein einziger riesiger Berg (Bergfuss/Wald → Felswand → Eiswand → Sturmzone → Gipfel mit Endkampf). Man sieht ihn von Anfang an ganz, die Feuer alter Lager leuchten unten, man steigt über ein Wolkenmeer. Musik nur an Schlüsselstellen, sonst Wind, Atem und Stille.
- **Grafik (entschieden):** realistische Alpen-Nordwand mit Megascans von Fab, Tageszyklus mit Sonnenaufgang über dem Wolkenmeer, dann Schneesturm.
- **Grafik-Anspruch: extrem, so nah an Fotorealismus wie möglich.** Ziel ist die höchste Qualitätsstufe, die Unreal Engine 5 hergibt: Nanite für Fels und Eis, Lumen mit Hardware-Raytracing, Virtual Shadow Maps, volumetrische Wolken und Nebel, hochaufgelöste Megascans, detaillierte Schnee- und Eis-Materialien, Wind in Partikeln und Kleidung, filmisches Licht. Jeder Blick in den Abgrund und jeder Sonnenaufgang soll wie ein Trailer-Bild wirken.
- **Entwicklungs-PC: NVIDIA RTX 4070 Ti (12 GB VRAM).** Nutze ihre Stärken: Hardware-Raytracing, DLSS mit Frame Generation. Behalte die 12 GB VRAM im Blick (Virtual Textures, Texture Streaming, Nanite statt riesiger klassischer Meshes). Ziel auf meinem PC: höchste Stufe in 1440p mit DLSS bei stabil 60 FPS oder mehr.
- **Mitspieler haben schwächere PCs:** Es braucht saubere Grafik-Stufen (Scalability) von „Extrem“ bis „Mittel“. Auf niedrigeren Stufen darf es schlechter aussehen, aber Griffe, Gegner und Gefahren müssen immer gleich gut erkennbar bleiben. Für Trailer und Screenshots gibt es zusätzlich eine Kino-Stufe über den Movie Render Queue (Path Tracing erlaubt).

## Plattform, Steuerung, Anzeige
- **Nur PC.** Online mit 2 bis 4 Freunden. Schlag vor, ob Steam (Einladen über die Freundesliste, ein Spieler hostet) oder Epic Online Services besser passt, und begründe es kurz.
- **Tastenbelegung:** Fest sind: **E** = aufheben, **Tab** = Rucksack öffnen, **Linksklick/Rechtsklick** = linke/rechte Hand beim Klettern. Den Rest legst du sinnvoll fest. Löse den Konflikt mit dem Schiessen sauber (z.B. mit gezogener Waffe schiessen die Maustasten, sonst greifen sie) und schlag es mir vor. Alle Tasten sind im Optionsmenü änderbar.
- **Schaden ohne Lebensbalken:** Pochen, Herzklopfen, leicht roter Bildrand, schwerer Atem. Je verletzter, desto stärker. Das System perfektionieren wir später.
- **Voice-Chat:** In der Nähe hört man sich direkt, leiser mit der Distanz. Ab einer gewissen Reichweite geht es nur noch über das Walkie-Talkie (Funkgerät), mit Rauschen und Funk-Klang.
- **UI nur minimal:** eine kleine, unaufdringliche Anzeige, was man gerade in der Hand hält. Der Rucksack (Tab) ist ein eigenes Inventar-Fenster. Sonst nichts auf dem Bildschirm.
- **Modelle und Animationen:** selbst gemacht, von Fab/Marketplace oder Mixamo. Sag mir bei jedem Schritt, was ich wo holen kann und worauf ich achten muss (Lizenz, Skelett-Kompatibilität, Retargeting auf das Unreal-Skelett).
- **Story (Entwurf „Der Überlebende“, Details folgen):**
  - **Anfang:** Vor 40 Jahren verschwand eine Expedition in der Nordwand. Jetzt empfängt die Funkstation im Tal einen schwachen Hilferuf aus der Sturmzone, mit dem Namen eines Expeditionsmitglieds. Das Team bricht auf, um ihn zu retten.
  - **Mitte:** Er meldet sich ab und zu über das Walkie-Talkie, kennt die Wand und gibt Tipps. Seine Stimme wird immer seltsamer, manchmal führt er das Team in ein Nest. Tagebuchseiten erzählen den Aufstieg der Expedition. In der Sturmzone findet man sein leeres Biwak voller Kratzspuren und Federn.
  - **Wendung:** Das letzte Tagebuch: „Wir waren oben. Wir haben es geschafft.“ Die Expedition starb erst beim Abstieg im Sturm, die Kreaturen schleppten ihn ins Nest.
  - **Die böse Stimme:** Schon in den Tagebüchern taucht eine fremde, böse Stimme auf, die er „hört“. Das ist die Kreatur, die ihn langsam übernimmt.
  - **Gipfel:** Sonnenaufgang über dem Wolkenmeer, die alte Fahne der Expedition steckt im Schnee. Daneben er, noch fast er selbst. Nur seine Schulter ist schon von Kreaturen-Material überwuchert (Federn, Panzer, fremde Haut), nicht der Kopf. Während das Team ihn retten will, übernimmt die Kreatur die Kontrolle, und er wird zum Endgegner.
  - **Endkampf gegen ihn (Verwandlung in Stufen):** Am Anfang ist er fast noch er selbst, nur fremdgesteuert. Die böse Stimme redet immer mehr durch ihn. Je mehr Treffer er einsteckt, desto böser und mächtiger wird er. Dabei wird er sichtbar grösser: Das Kreaturen-Material breitet sich von der Schulter über seinen ganzen Körper aus, bis kaum noch etwas Menschliches übrig ist. Seine Angriffe:
    - Er schlägt die Haken des Teams aus. Wer gesichert schiessen will, muss neu sichern.
    - Er greift das Seil an, hängt sich daran und zerrt. Wen er erwischt, muss sich festkrallen, während die anderen schiessen.
    - Er ruft seine Sturzflieger heran.
    - Er löst Lawinen und Beben aus. Das Team muss sich festhalten oder unter einen Überhang retten.
    - Falsche Stimmen über Funk: Er imitiert die Stimmen von Mitspielern („Komm hier rüber!“) und lockt einzelne Spieler weg.
  - **Wie man ihn bekämpft:** Schiessen, aber gut nur gesichert. Mit der Harpune kann man ihn an den Fels nageln, sodass er sich kurz nicht bewegen kann; dann ist er verwundbar.
  - **Er kommt kurz zu sich:** Zwischendurch gewinnt er für ein paar Sekunden die Kontrolle zurück und schreit verzweifelt. Es gibt dafür etwa 5 Voicelines, erste Entwürfe:
    1. „Hilf mir!“
    2. „Ich verliere die Kontrolle!“
    3. „Sie ist in meinem Kopf, lasst mich nicht allein!“
    4. „Das bin nicht ich … bitte!“
    5. „Ich will nach Hause.“
  - **Ende (offen für Teil 2):** Er wird nicht besiegt. Fast tot ruft er die Sturzflieger, sie packen ihn, heben ihn hoch und tragen ihn in die Wolken davon, Richtung eines zweiten Bergs, der kurz in der Ferne auftaucht. Das Team überlebt knapp am letzten, schon verbogenen Haken. Epilog: Das Team steckt seine Fahne neben die alte, das Walkie-Talkie rauscht, und ein neues Signal kommt vom anderen Berg. Daran schliesst Teil 2 an.
  - **Bewusst nicht im Spiel:** kein riesiges Wesen um den Berg, keine Flügel für ihn, kein Wegschlagen von Ausrüstung, kein Angriff aus der Sonne.
  - Seine Stimme hört man nur über Funk; in Nestern liegen Dinge von ihm. Filmrollen sind noch offen. Erfinde darüber hinaus nichts Festes.

## Systeme (Kurzfassung)
- **Ausdauer:** gering beim normalen Klettern, hoch an Überhängen und beim Springen, sehr hoch beim Einhand-Schiessen, extrem beim Halten eines fallenden Kameraden. Regeneriert auf Vorsprüngen, langsam am Haken. Leer = abrutschen.
- **Haken und Karabiner:** Haken mit dem Hammer einschlagen (Taste halten, 1–2 s, der Klang wird heller, wenn er fest sitzt). Risse gut, kompakter Fels braucht Bohrhaken (laut, lockt Gegner), Eis braucht Eisschrauben, brüchiger Fels hält schlecht. Etwa 8 Haken pro Person. Haken halten 1–3 Stürze und warnen vorher (verbiegen, Funken, Bröckeln). Der Letzte kann Haken ausschlagen. Selbstsicherung = beide Hände frei.
- **Harpune:** Waffe und Werkzeug. Zwei Schüsse spannen eine Leine von max. 30 m: Seilrutsche, Quergang, Brücke, Pendelpunkt, Gegner von der Wand ziehen. Trägt max. 2 Spieler, hält nur in Fels, Seilnager können sie kappen.
- **Nach einem Sturz:** Notfallschirm (einmalig), seltener Gleitschirm. Fixseile (2–3 Rollen à 50 m pro Abschnitt) plus Steigklemme bringen Abgestürzte schnell zurück. Tod = Respawn im letzten Biwak-Lager.
- **Waffen** (erfundene Namen, keine echten Marken): Pistole (einhändig, 17 Schuss), Revolver (6 Schuss, Rückstoss kostet Ausdauer, Nachladen nur gesichert), Sturmgewehr und Scharfschützengewehr (zweihändig, nur gesichert oder auf Vorsprung; beim Scharfschützengewehr kostet Atem anhalten Ausdauer, Rückstoss schwingt ins Seil), Messer (immer dabei, kein Inventarplatz, Nahkampf und Seil kappen), Harpune, Signalpistole.
- **Gegner:** Sturzflieger (packen Spieler und reissen sie von der Wand), Felskrabbler (stossen weg, zerstören Griffe), Seilnager (greifen Seile und Leinen an), Nester (spawnen Gegner, sammeln Glänzendes), Endgegner am Gipfel: der übernommene Überlebende (siehe Story). Umwelt: Steinschlag, Eisbrüche, Windböen mit Warnsignal, Lawinen.
- **Items:** Inventar 4–5 Plätze, Gewicht kostet Ausdauer. Woher: Lager-Kiste (Team teilt auf, Rollen entstehen), verschollene Expedition (erfrorene Bergsteiger mit Rucksäcken, Tagebuchseiten, Filmrollen = Story, Funde immer am selben Ort), Biwakschachteln, riskante Funde abseits der Route, Nester, Weitergeben (am Seil sicher und langsam, Zuwerfen schnell, daneben = verloren).
- **Verbrauchsitems:** Energieriegel, Kreide, Verband, Thermoskanne mit Tee (3 Portionen, wärmt, kann Mitspielern gegeben werden). **Ausrüstung:** Steigeisen, Stirnlampe, Fernglas, Funkgerät, Daunenjacke, Handschuhe, Schneebrille. **Selten:** Gleitschirm.
- **Kälte:** wird mit Höhe, Nacht, Wind, Sturm, Schatten und Nässe stärker. Steife Finger = schneller Ausdauerverlust und unruhiges Zielen, zu lange kalt = Erfrierungen. Wärmen: Lagerfeuer, Biwakschachtel, Sonne, Tee, Jacke und Handschuhe.
- **Schneeblindheit:** Sonne auf Schnee und Eis überstrahlt das Bild. Die Schneebrille hilft, macht aber nachts und in Höhlen dunkler.
- **Abnutzung:** Steigeisen, Messer, Seil und Waffen nutzen sich sichtbar ab (rutschen, kappen langsamer, reissen eher, Ladehemmungen). Repariert wird nur im Lager, z.B. mit dem Schleifstein. Man findet auch kaputte Ausrüstung und Waffen, die man erst reparieren muss.
- **Herstellen im Lager:** Krabbler-Panzer → Steinschlagschutz, Flieger-Federn → wärmere Jacke, Flieger-Krallen → bessere Steigeisen, Seilnager-Fell → Seilschutz. Teile wiegen und belegen Platz.
- **Nicht im Spiel:** Portaledge, Spezialmunition.

## Regeln für unsere Zusammenarbeit
1. **Immer nur der aktuelle Schritt.** Ich schicke dir jeweils einen Schritt-Prompt. Greif nicht vor und baue nichts aus späteren Schritten ein. Wenn du merkst, dass etwas später wichtig wird, sag es in einem Satz.
2. **Erst das Gefühl, dann das Aussehen.** Bis einschliesslich Phase 6 ist alles Graybox: graue Blöcke, Kapseln als Gegner.
3. **Multiplayer ab Tag 1.** Alles muss mit 2 Spielern als Listen Server funktionieren. Der Server entscheidet, Clients sagen voraus, wo es nötig ist.
4. **C++ für die Kletterbewegung** (eigener Movement Mode im CharacterMovementComponent mit Client Prediction), sonst Blueprints, ausser du hast einen klaren Grund.
5. **Erkläre so, dass ich es nachbauen kann:** welche Datei oder welcher Blueprint, wo im Editor, welcher Wert. C++ immer vollständig (Header und .cpp), keine Auslassungen wie „// rest bleibt gleich“.
6. **Am Ende jedes Schritts:** eine kurze Test-Anleitung, mit der ich das „Fertig wenn“ selbst prüfe (auch mit 2 Fenstern), typische Fehler und wie ich sie erkenne, und eine Commit-Nachricht.
7. **Werte zum Feintunen** (Ausdauerverbrauch, Seillänge, Reichweiten) gehören in gut benannte, im Editor einstellbare Variablen, nicht fest in den Code.
8. Wenn etwas unklar ist, das das Ergebnis wirklich ändert, frag kurz nach. Sonst triff eine sinnvolle Entscheidung und sag, welche.

Antworte jetzt nur mit „Bereit für Schritt 0.1“ und einer Zeile, was du vom Spiel verstanden hast.
```

---

## Teil B – Schritt-Prompts

Jeden Block einzeln kopieren. Zwischen den Schritten testen und sichern.

### Phase 0 – Einrichten

#### 0.1 Projekt anlegen
```
Schritt 0.1 – Projekt anlegen.
Ziel: ein leeres Unreal-5-Projekt aus der First-Person-Vorlage, mit C++ aktiviert, sauber unter Versionsverwaltung.
Führ mich durch: Projekt erstellen, Visual Studio/Rider einrichten, Git mit Git LFS (passende .gitignore und .gitattributes für Unreal) oder eine Alternative wie Diversion, falls Git zu sperrig ist. Erklär kurz, wie ich jeden Abend sichere.
Fertig wenn: Das Projekt startet, kompiliert, und der erste Stand ist gesichert.
```

#### 0.2 Multiplayer-Test
```
Schritt 0.2 – Multiplayer-Test einrichten.
Ziel: Ich kann jederzeit mit 2 Spielern im Editor testen (Net Mode „Play As Listen Server“). Zeig mir auch, wo ich später Netzwerk-Lag und Paketverlust emuliere.
Fertig wenn: Zwei Fenster öffnen sich, und beide Figuren sehen sich gegenseitig laufen.
```

#### 0.3 Graybox-Testwand
```
Schritt 0.3 – Graybox-Testwand.
Ziel: eine eigene Test-Map mit einer etwa 50 m hohen Wand aus Blöcken. Sie braucht: grosse und kleine Vorsprünge, kleine „Steine“ als Griffe und Tritte, einen senkrechten Riss, einen Überhang, eine glatte, nicht kletterbare Stelle und eine Schlucht zum Pendeln.
Die kleinen Griffe sind wichtig, weil wir sie in Schritt 1.4 für Hände und Füsse brauchen. Schlag vor, wie wir Griffe markieren (z.B. Physical Material, Tags oder eigene Actors), damit sie später auch auf echtem Fels funktionieren.
Fertig wenn: Die Testwand steht in einer eigenen Map und enthält alle genannten Stellen.
```

### Phase 1 – Klettern allein

#### 1.1 An die Wand gehen
```
Schritt 1.1 – An die Wand gehen.
Ziel: Ein eigener C++ Movement Mode „Klettern“. Ein Trace erkennt kletterbaren Fels vor der Figur, die Figur haftet an der Wand und löst sich per Taste. Kletterbar über Physical Material: Fels ja, glatt nein.
Bau es von Anfang an so, dass es später repliziert werden kann (Schritt 2.1).
Fertig wenn: Die Figur springt an die Wand, bleibt hängen und lässt sich wieder lösen. An der glatten Stelle haftet sie nicht.
```

#### 1.2 An der Wand bewegen
```
Schritt 1.2 – An der Wand bewegen.
Ziel: Mit WASD entlang der Wandoberfläche klettern. Die Figur richtet sich nach der Neigung aus, gleitet über kleine Kanten und Rundungen, ohne hängen zu bleiben, und kommt mit Innen- und Aussenecken klar.
Fertig wenn: Ich klettere ohne Ruckeln einmal quer und einmal ganz hoch über die Testwand.
```

#### 1.3 Freier Blick und sichtbarer Körper
```
Schritt 1.3 – Freier Blick und sichtbarer Körper.
Ziel: Die Kamera ist an der Wand vom Körper gelöst: ±120° zur Seite, komplett nach unten zwischen den Beinen hindurch, nach oben bis zum Überhang. Ein einfacher First-Person-Körper (Arme, Hände, Beine, Füsse) ist sichtbar, beim Blick nach unten auch Beine und Füsse.
Dazu Höhengefühl: Beim Blick nach unten wird der Wind lauter, das Sichtfeld ändert sich leicht, kleine Steine rieseln.
Fertig wenn: Ich hänge an der Wand und schaue ruhig nach unten in die Tiefe und sehe dabei meine Beine.
```

#### 1.4 Hände und Füsse an Griffen (wichtigster Schritt, darf länger dauern)
```
Schritt 1.4 – Hände und Füsse an Griffen.
Das ist der wichtigste Schritt im ganzen Spiel. Nimm dir Zeit, lieber in Unterschritte teilen als halb fertig.
Ziel: Jede Hand und jeder Fuss sitzt sichtbar fest an einem passenden Griff oder Tritt (Vorsprünge, kleine Steine, Risse, Kanten). Beim Klettern löst sich immer nur eine Gliedmasse, greift um und setzt neu an; der Körper verlagert sein Gewicht passend. Vorbild ist „Cairn“.
Steuerung (erste Variante): Ich schaue auf einen Griff, Linksklick setzt die linke Hand dorthin, Rechtsklick die rechte. Gewählt wird der am besten passende Griff in Reichweite der Blickrichtung. Die Füsse rücken automatisch nach und suchen sich selbst gute Tritte, flüssig und glaubwürdig, mit sichtbarem Gewichtsverlagern. Mach Reichweite, Tempo und Auswahl der Griffe als Werte einstellbar, damit wir im Test feintunen können, und halte die Steuerung austauschbar.
Technik-Richtung: Griffsuche per Traces auf der Wand plus Inverse Kinematik (Control Rig / Full Body IK). Schlag eine Struktur vor, die mit der Bewegung aus 1.2 zusammenarbeitet und später repliziert werden kann.
Achte auf: keine schwebenden Hände, kein Durchdringen der Wand, kein Zittern der Gliedmassen, sinnvolles Verhalten, wenn kein Griff in Reichweite ist (die Figur kommt dort nicht weiter oder muss springen).
Gib mir am Ende eine Debug-Ansicht, die gefundene Griffe und Ziele der Gliedmassen anzeigt.
Fertig wenn: An der Testwand sitzen Hände und Füsse immer sichtbar auf Vorsprüngen und Steinen, auch während der Bewegung, quer, hoch und am Überhang. Nichts schwebt oder steckt in der Wand. Ich steuere mit Blick plus Links-/Rechtsklick, wohin welche Hand greift, und die Füsse folgen schön nach. Danach testen wir, ob sich die Steuerung gut anfühlt, und passen sie bei Bedarf an.
```

#### 1.5 Hochziehen und Sprung
```
Schritt 1.5 – Hochziehen und Sprung.
Ziel: Hochziehen auf Vorsprünge. Sprung zum angeschauten Griff in Reichweite; der Blick ist das Ziel, ohne UI. Der Griff wird nur leicht vom Licht betont oder zeigt Kreidespuren. Hände und Füsse aus 1.4 greifen nach dem Sprung sauber zu.
Fertig wenn: Ich erreiche einen Vorsprung, der nur per Sprung erreichbar ist, und die Hände landen sichtbar am Griff.
```

#### 1.6 Ausdauer
```
Schritt 1.6 – Ausdauer.
Ziel: Ausdauer intern berechnen, nach der Verbrauchstabelle aus dem Projekt-Kontext. Regeneriert auf Vorsprüngen, ist sie leer, rutscht die Figur ab. Während der Entwicklung nur als Debug-Zahl sichtbar.
Fertig wenn: Wer zu lange am Überhang hängt, fällt.
```

#### 1.7 Ausdauer spüren
```
Schritt 1.7 – Ausdauer spüren.
Ziel: Ausdauer ohne Anzeige: Keuchen, das lauter und schneller wird; Hand- und Kamerazittern; dunkler Bildrand und Puls. Danach die Debug-Zahl ausschalten. Platzhalter-Sounds sind okay.
Fertig wenn: Ein Testspieler merkt ohne Anzeige, dass er gleich fällt.
Danach Meilenstein A: 5 Minuten allein an der Testwand klettern macht Spass. Wenn nicht, sag mir, was wir in Phase 1 verbessern sollten.
```

### Phase 2 – Klettern im Multiplayer

#### 2.1 Bewegung replizieren
```
Schritt 2.1 – Klettern replizieren.
Ziel: Movement Mode „Klettern“ mit Client Prediction (Saved Moves) sauber replizieren, inklusive der Griffpositionen von Händen und Füssen, damit andere Spieler sie korrekt an der Wand sehen.
Fertig wenn: Beide Spieler sehen sich gegenseitig flüssig klettern, mit Händen und Füssen an den richtigen Griffen.
```

#### 2.2 Test mit Verzögerung
```
Schritt 2.2 – Test mit Lag.
Ziel: Netzwerk-Emulation mit 100 ms Lag und 1 % Paketverlust. Finde und behebe Ruckler und Korrektur-Sprünge.
Fertig wenn: Auch mit Lag springt keine Figur sichtbar an eine andere Stelle, und keine Hand schwebt beim anderen Spieler.
```

#### 2.3 Online mit Freunden
```
Schritt 2.3 – Online mit Freunden.
Ziel: Ein Freund kann über das Internet beitreten (nur PC, 2 bis 4 Spieler, ein Spieler hostet). Schlag Steam oder Epic Online Services vor und richte es ein, nur so viel, wie für einen Test nötig ist: hosten, einladen, beitreten. Menü und Lobby kommen erst in Phase 8. Bis zum eigenen Voice-Chat nutzen wir Discord.
Fertig wenn: Ein Freund tritt von seinem PC aus bei, und wir klettern zusammen an der Testwand.
```

### Phase 3 – Das Seil

#### 3.1 Seil anzeigen
```
Schritt 3.1 – Seil anzeigen.
Ziel: Cable Component zwischen zwei Spielern, an den Klettergurten befestigt.
Fertig wenn: Ein Seil hängt sichtbar zwischen beiden und schwingt natürlich.
```

#### 3.2 Seil begrenzt den Abstand
```
Schritt 3.2 – Seil begrenzt den Abstand.
Ziel: Der Server rechnet eine Abstandsregel mit höchstens 10 m. Wer weiter will, wird gebremst oder zieht den anderen mit. Clients sehen eine geglättete Version.
Fertig wenn: Man kann sich nicht weiter als 10 m entfernen, auch nicht mit Lag.
```

#### 3.3 Sturz und Festkrallen
```
Schritt 3.3 – Sturz und Festkrallen.
Ziel: Fällt ein Spieler, spannt sich das Seil und reisst den anderen mit. Wer die Taste hält, krallt sich fest (Hände und Füsse greifen sichtbar fester), das kostet extrem viel Ausdauer.
Fertig wenn: Ein Spieler fällt, der andere fängt ihn, und beide hängen.
```

#### 3.4 Hochziehen und Seil kappen
```
Schritt 3.4 – Hochziehen und Seil kappen.
Ziel: Der Obere zieht den Hängenden hoch, oder der Hängende klettert selbst am Seil hoch. Das Messer kappt das Seil; das soll sich dramatisch anfühlen (Geräusch, Zögern, Sicht nach unten).
Fertig wenn: Beide Wege funktionieren, und das Kappen fühlt sich dramatisch an.
Danach Meilenstein B (wichtigster Test): 15 Minuten mit einem Freund an der Testwand. Fühlt es sich gut an, funktioniert das Spiel. Wenn nicht, verbessern wir zuerst Phase 1 bis 3.
```

### Phase 4 – Haken und Karabiner

#### 4.1 Haken einschlagen
```
Schritt 4.1 – Haken einschlagen.
Ziel: Taste halten, die Figur schlägt den Haken mit dem Hammer ein (1–2 s), der Klang wird mit jedem Schlag heller. Im Rhythmus schlagen geht schneller. Risse schnell, kompakter Fels nur mit Bohrhaken (langsam, laut), brüchiger Fels hält schlecht. Vorrat etwa 8 Haken.
Fertig wenn: Ein Haken steckt sichtbar in der Wand, und der Vorrat sinkt.
```

#### 4.2 Zwischensicherung
```
Schritt 4.2 – Zwischensicherung.
Ziel: Seil per Karabiner einhängen. Das Seil läuft durch den Haken, ein Sturz endet etwa beim doppelten Abstand über dem Haken.
Fertig wenn: Ein Sturz über einem Haken wird aufgefangen, auch ohne Mitspieler.
```

#### 4.3 Selbstsicherung
```
Schritt 4.3 – Selbstsicherung.
Ziel: Sich selbst einhängen: beide Hände frei, Ausdauer regeneriert langsam, zurücklehnen ins Seil und fast ganz nach hinten schauen.
Fertig wenn: Ich hänge gesichert und drehe mich fast ganz nach hinten.
```

#### 4.4 Haltbarkeit und Ausschlagen
```
Schritt 4.4 – Haltbarkeit und Ausschlagen.
Ziel: Haken reissen nach 1 bis 3 Stürzen und warnen vorher mit Verbiegen, Funken und Bröckeln. Der Letzte in der Seilschaft kann Haken ausschlagen und mitnehmen.
Fertig wenn: Ein schlechter Haken reisst, und man hat es kommen sehen.
```

### Phase 5 – Erster Kampf

#### 5.1 Harpunenpistole
```
Schritt 5.1 – Harpunenpistole.
Ziel: Einhändig an der Wand schiessen, das Zittern hängt von der Ausdauer ab. Gesichert am Haken zielt man ruhiger. Bolzen sind knapp.
Fertig wenn: Ein Ziel ist getroffen, einmal hängend und einmal gesichert, und gesichert ist es spürbar leichter.
```

#### 5.2 Pistole und Waffen-Grundsystem
```
Schritt 5.2 – Pistole und Waffen-Grundsystem.
Ziel: Die Pistole (erfundener Name, einhändig, 17 Schuss, langsames Nachladen an der Wand) als erste Schusswaffe. Darunter ein Grundsystem für alle Waffen: Schaden, Magazin, Rückstoss, Gewicht, Inventarplatz, einhändig/zweihändig, und ein Platz für Zustand/Abnutzung, den wir später füllen.
Fertig wenn: Die Pistole funktioniert hängend und gesichert, und eine zweite Waffe lässt sich nur mit Werten anlegen, ohne neuen Code.
```

#### 5.3 Sturzflieger (Graybox)
```
Schritt 5.3 – Erster Gegner: Sturzflieger.
Ziel: Kreist, warnt mit einem Schrei, stürzt auf einen Spieler herab, packt ihn und reisst ihn von der Wand. Im Anflug abschiessbar. Server-gesteuert, im Multiplayer synchron.
Fertig wenn: Ein Flieger reisst einen Spieler herunter, und das Seil fängt ihn auf. Das soll Spass machen, nicht frustrieren.
```

#### 5.4 Kreaturen-Entwurf
```
Schritt 5.4 – Kreaturen-Entwurf Sturzflieger.
Ziel: Hilf mir, den Sturzflieger als erfundene Kreatur zu entwerfen, die zur realistischen Alpenwelt passt und auf 50 m an der Silhouette erkennbar ist. Gib mir 3 unterschiedliche Richtungen mit Beschreibung, eine Liste der Animationen (Kreisen, Schrei, Sturzflug, Packen, Tod) und welche Teile er beim Herstellen liefert (Federn, Krallen).
Fertig wenn: Eine Richtung ist gewählt, und Skizzen-Beschreibung und Animationsliste liegen vor.
```

### Phase 6 – Erster spielbarer Abschnitt (Graybox)

#### 6.1 Abschnitt bauen
```
Schritt 6.1 – Erster Abschnitt.
Ziel: Übergang vom Bergfuss in die Felswand, etwa 10 Minuten lang, mit Rastplätzen, Überhang, einer Schlucht zum Pendeln, Flieger-Angriffen und genug Griffen für Hände und Füsse. Hilf mir beim Layout, damit Tempo und Spannung abwechseln.
Fertig wenn: Der Abschnitt ist von unten bis oben schaffbar.
```

#### 6.2 Biwak-Lager und Respawn
```
Schritt 6.2 – Biwak-Lager und Respawn.
Ziel: Ein Lager unten, eines oben. Wer stirbt, taucht im letzten Lager auf und kann zum Team aufsteigen oder warten, bis das Team das nächste Lager erreicht. Stirbt das ganze Team, beginnen alle im letzten Lager.
Fertig wenn: Tod und Wiedereinstieg funktionieren im Multiplayer.
```

#### 6.3 Inventar und Lager-Kiste
```
Schritt 6.3 – Inventar und Lager-Kiste.
Ziel: Inventar mit 4 bis 5 Plätzen, Gewicht wirkt auf die Ausdauer. E hebt auf, Tab öffnet den Rucksack. Eine kleine, unaufdringliche Anzeige zeigt, was man in der Hand hält. Eine gemeinsame, knappe Kiste im Lager, aus der das Team aufteilt. Erste Verbrauchsitems: Energieriegel, Kreide, Verband.
Fertig wenn: Zwei Spieler teilen im Lager Ausrüstung auf, sehen, was sie in der Hand halten, und merken das Gewicht beim Klettern.
```

#### 6.4 Notfallschirm, Fixseil und Steigklemme
```
Schritt 6.4 – Notfallschirm, Fixseil, Steigklemme.
Ziel: Notfallschirm öffnen (einmalig). Fixseil-Rollen (2–3 à 50 m) an der Wand verankern; mit der Steigklemme etwa dreimal so schnell wie beim Klettern hochsteigen, dabei verwundbar.
Fertig wenn: Ein Abgestürzter ist in unter 1 Minute zurück beim Team.
Danach Meilenstein C: mit 2 bis 4 Freunden einen ganzen Abschnitt spielen und notieren, was nervt und was Spass macht.
```

### Phase 7 – Der Look (Alpen-Nordwand)

#### 7.1 Fels und Eis
```
Schritt 7.1 – Fels und Eis.
Ziel: Den Graybox-Abschnitt mit Megascans von Fab (Fels, Geröll, Schnee) und Nanite nachbauen. Wichtig: Griffe und Tritte für Hände und Füsse müssen auf echtem Fels genauso gut funktionieren und lesbar bleiben. Zeig mir, wie ich Griffe auf Megascans-Felsen markiere oder automatisch erkenne.
Fertig wenn: Der Abschnitt sieht aus wie eine echte Nordwand, und Hände und Füsse sitzen weiterhin perfekt.
```

#### 7.2 Licht und Himmel
```
Schritt 7.2 – Licht und Himmel.
Ziel: Lumen, Sky Atmosphere, Volumetric Clouds und Exponential Height Fog.
Fertig wenn: Ein Screenshot sieht aus wie ein Foto aus den Alpen.
```

#### 7.3 Tageszyklus
```
Schritt 7.3 – Tageszyklus.
Ziel: Die Sonne wandert, Farben und Nebel ändern sich. Schlüsselbild: Sonnenaufgang über dem Wolkenmeer. Nachts leuchten die Feuer der alten Lager unten.
Fertig wenn: Der Sonnenaufgang sieht aus wie in einem Trailer.
```

#### 7.4 Schneesturm
```
Schritt 7.4 – Wetterwechsel Schneesturm.
Ziel: Niagara-Schnee, starker Wind (Sound und Partikel), weniger Sicht. Windböen mit Warnsignal schieben Spieler von der Wand, dann heisst es festhalten.
Fertig wenn: Der Wechsel von klarem Morgen zu Schneesturm passiert im Spiel und verändert, wie man klettert.
```

#### 7.5 Fernsicht
```
Schritt 7.5 – Fernsicht.
Ziel: Der ganze Berg als riesige Silhouette mit World Partition und HLOD. Der Gipfel verschwindet in den Wolken.
Fertig wenn: Man sieht vom Bergfuss den ganzen Berg.
```

#### 7.6 Extrem-Grafik und Performance
```
Schritt 7.6 – Extrem-Grafik und Performance.
Ziel: Die Grafik auf das Maximum bringen und trotzdem flüssig halten. Mein PC hat eine RTX 4070 Ti mit 12 GB VRAM.
- Lumen auf Hardware-Raytracing, Virtual Shadow Maps, hochwertige Reflexionen auf Eis
- Materialien für Schnee (Glitzern, Tiefe), Eis (Lichtdurchlässigkeit) und nassen Fels
- DLSS mit Frame Generation einbauen (NVIDIA-Plugin)
- VRAM-Budget prüfen: Texture Streaming, Virtual Textures, nichts Unnötiges in 8K
- Grafik-Stufen Extrem, Hoch, Mittel im Optionsmenü; Griffe und Gegner bleiben auf allen Stufen lesbar
- Kino-Stufe für Trailer über den Movie Render Queue
Zeig mir, wie ich mit „stat unit“, „stat gpu“ und Unreal Insights finde, was Leistung kostet.
Fertig wenn: Auf meiner 4070 Ti läuft der Abschnitt auf Extrem in 1440p mit DLSS bei stabil 60 FPS oder mehr, und auf „Mittel“ ist er auf einer deutlich schwächeren Karte spielbar.
```

### Phase 8 – Ausbauen (Reihenfolge flexibel)

Vorlage für jeden Punkt, `[...]` ersetzen:
```
Schritt 8.x – [Name].
Ziel: [Beschreibung aus der Liste unten]. Halte dich an den Projekt-Kontext und baue auf den bestehenden Systemen auf (Waffen-Grundsystem, Inventar, Ausdauer, Seil).
Fertig wenn: [Fertig wenn aus der Liste unten].
```

| Schritt | Ziel | Fertig wenn |
|---|---|---|
| **Revolver** | 6 Schuss, hoher Schaden, Rückstoss reisst die Hand hoch und kostet Ausdauer, Nachladen nur gesichert | Hängend schiessen ist möglich, aber spürbar teuer |
| **Sturmgewehr** | zweihändig, Dauerfeuer gegen Schwärme und Nester, schwer, nur gesichert oder auf Vorsprung | Man muss sich sichern, bevor man es benutzt |
| **Scharfschützengewehr** | grosse Reichweite, Atem anhalten kostet Ausdauer, Rückstoss schwingt ins Seil | Wer keucht, trifft schlecht; ausgeruht trifft man Flieger im fernen Anflug |
| **Messer** | Nahkampf gegen Krabbler und Seilnager, Seil kappen, kein Inventarplatz | Ein Krabbler lässt sich an der Wand abwehren |
| **Harpune: Leine spannen** | Seilrutsche, Quergang, Brücke, Pendelpunkt; max. 30 m, max. 2 Spieler, nur in Fels | Das Team überquert eine Schlucht über die Leine |
| **Enterhaken-Werfer** | zieht einen zu entfernten Vorsprüngen | Eine sonst unerreichbare Stelle ist erreichbar |
| **Felskrabbler** | kommen aus Spalten, stossen weg, zerstören Griffe | Ein Griff bricht unter der Hand weg, und man reagiert rechtzeitig |
| **Seilnager** | greifen Seil, Fixseile und Leinen an | Ein Seil reisst, wenn man den Nager nicht vertreibt |
| **Nester und Beute** | spawnen Gegner, sammeln Glänzendes; zerstört = plünderbar, mit Kreaturen-Teilen | Ein zerstörtes Nest liefert Beute |
| **Items weitergeben** | am Seil hoch-/runterlassen (sicher, langsam) oder zuwerfen (schnell, daneben = weg) | Ein Item fällt sichtbar in die Tiefe, wenn man nicht fängt |
| **Verschollene Expedition** | erfrorene Bergsteiger mit Rucksäcken, Tagebuchseiten, Filmrollen; immer am selben Ort | Ein Fund erzählt ein Stück Story und gibt Ausrüstung |
| **Biwakschachteln** | Blechunterkünfte mit Vorräten, einmal rasten (Ausdauer, Wärme, kein Speichern) | Man rastet einmal und kann es kein zweites Mal |
| **Riskante Funde** | beste Items unter Überhängen, in Höhlen, hinter Schluchten | Ein Fund ist nur mit Pendeln oder Leine erreichbar |
| **Ausrüstung** | Steigeisen, Stirnlampe, Fernglas (Route planen, Gegner markieren), Funkgerät | Jedes Teil löst ein konkretes Problem im Abschnitt |
| **Kälte-System** | Frieren am Körper spüren, steife Finger, Erfrierungen; Tee, Jacke, Handschuhe, Feuer, Sonne; zusammen mit dem Schneesturm testen | Ein Spieler merkt ohne Anzeige, dass er sich aufwärmen muss |
| **Schneeblindheit und Schneebrille** | Sonne auf Schnee überstrahlt das Bild; Brille schützt, ist nachts und in Höhlen dunkler; zusammen mit dem Tageszyklus testen | Ohne Brille blendet die Mittagssonne spürbar |
| **Abnutzung und Reparatur** | Steigeisen, Messer, Seil, Waffen nutzen sich sichtbar ab; Reparatur im Lager (Schleifstein, Seil flicken, Waffe reinigen); kaputte Funde, die erst repariert werden müssen | Ein stumpfes Steigeisen rutscht, und nach dem Schleifen greift es wieder |
| **Herstellen im Lager** | Krabbler-Panzer, Flieger-Federn, Flieger-Krallen, Seilnager-Fell zu Ausrüstung | Ein Teil wird bis zum Lager getragen und dort verarbeitet |
| **Gleitschirm** | selten, gleiten zu einer anderen Stelle der Wand | Ein Absturz endet mit einem kontrollierten Gleitflug |
| **Umweltgefahren** | Steinschlag, Eisbrüche, Lawinen | Jede Gefahr hat ein Warnsignal, und man kann reagieren |
| **Eiswand** | Eisschrauben, Eispickel, Steigeisen | Hände und Füsse greifen im Eis anders, aber genauso sauber |
| **Sturmzone** | über dem Wolkenmeer, Wind und Kälte am stärksten | Der Abschnitt fühlt sich wie der härteste Teil an |
| **Endkampf am Gipfel** | der Überlebende, von der Kreatur übernommen, wie in der Story beschrieben: Verwandlung in Stufen (Kreaturen-Material wächst von der Schulter über den Körper, er wird grösser), böse Stimme, Haken ausschlagen, Seil angreifen, Sturzflieger rufen, Lawinen und Beben, falsche Funkstimmen, Harpune nagelt ihn fest, kurze Momente, in denen er zu sich kommt (5 Voicelines), Flucht mit den Sturzfliegern | Ein Kampf, bei dem Klettern, Seil, Sichern und Waffen zusammenspielen, und am Ende entkommt er knapp |
| **Schaden und Heilung** | Schaden durch Stürze, Gegner, Erfrierungen; gezeigt durch Pochen, Herzklopfen, leicht roten Rand; Verband heilt | Ein Spieler merkt ohne Anzeige, wie schwer verletzt er ist |
| **Voice-Chat und Walkie-Talkie** | In der Nähe direkt hörbar, leiser mit Distanz; weiter weg nur über das Funkgerät mit Rauschen | Ein abgestürzter Spieler ist nur noch über Funk zu hören |
| **Menü, Lobby, Speichern** | Startmenü mit dem ganzen Berg, Lobby für 2–4 Spieler, Speichern in Lagern | Freunde treten bei und setzen einen Aufstieg an einem anderen Abend fort |
| **Kreaturen-Modelle** | Graybox-Gegner durch echte Modelle ersetzen | Jede Kreatur ist auf Distanz an der Silhouette erkennbar |

**Später besprechen:** weitere Boni (Glücksbringer, Trophäen).
