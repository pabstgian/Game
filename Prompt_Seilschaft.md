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
- **Pompöses Gefühl:** ein einziger, riesiger Berg, der sehr lange dauert. Er ist ein zusammenhängendes Ganzes ohne harte Grenzen zwischen Zonen: Wald, Fels, Eis, Sturm und Gipfel gehen fliessend ineinander über, mit eigenen Merkmalen je nach Höhe. Man sieht ihn von Anfang an ganz, die Feuer alter Lager leuchten unten, man steigt über ein Wolkenmeer. Musik leise im Hintergrund, laut an Schlüsselstellen; sonst prägen Wind, Atem und Stille die Stimmung.
- **Grafik (entschieden):** realistische Alpen-Nordwand mit Megascans von Fab, Tageszyklus mit Sonnenaufgang über dem Wolkenmeer, dann Schneesturm.
- **Grafik-Anspruch: extrem, so nah an Fotorealismus wie möglich.** Ziel ist die höchste Qualitätsstufe, die Unreal Engine 5 hergibt: Nanite für Fels und Eis, Lumen mit Hardware-Raytracing, Virtual Shadow Maps, volumetrische Wolken und Nebel, hochaufgelöste Megascans, detaillierte Schnee- und Eis-Materialien, Wind in Partikeln und Kleidung, filmisches Licht. Jeder Blick in den Abgrund und jeder Sonnenaufgang soll wie ein Trailer-Bild wirken.
- **Entwicklungs-PC: NVIDIA RTX 4070 Ti (12 GB VRAM).** Nutze ihre Stärken: Hardware-Raytracing, DLSS mit Frame Generation. Behalte die 12 GB VRAM im Blick (Virtual Textures, Texture Streaming, Nanite statt riesiger klassischer Meshes). Ziel auf meinem PC: höchste Stufe in 1440p mit DLSS bei stabil 60 FPS oder mehr.
- **Mitspieler haben schwächere PCs:** Es braucht saubere Grafik-Stufen (Scalability) von „Extrem“ bis „Mittel“. Auf niedrigeren Stufen darf es schlechter aussehen, aber Griffe, Gegner und Gefahren müssen immer gleich gut erkennbar bleiben. Für Trailer und Screenshots gibt es zusätzlich eine Kino-Stufe über den Movie Render Queue (Path Tracing erlaubt).

## Plattform, Steuerung, Anzeige
- **Nur PC.** Online mit 2 bis 4 Freunden. Schlag vor, ob Steam (Einladen über die Freundesliste, ein Spieler hostet) oder Epic Online Services besser passt, und begründe es kurz.
- **Tastenbelegung:** Fest sind: **E** = aufheben und fangen, **Tab** = Rucksack öffnen, **Linksklick/Rechtsklick** = linke/rechte Hand beim Klettern. Den Rest legst du sinnvoll fest. Löse den Konflikt mit dem Schiessen sauber (z.B. mit gezogener Waffe schiessen die Maustasten, sonst greifen sie) und schlag es mir vor. Alle Tasten sind im Optionsmenü änderbar.
- **Schaden ohne Lebensbalken:** Pochen, Herzklopfen, leicht roter Bildrand, schwerer Atem. Je verletzter, desto stärker. Das System perfektionieren wir später.
- **Voice-Chat:** In der Nähe hört man sich direkt, leiser mit der Distanz. Ab einer gewissen Reichweite geht es nur noch über das Walkie-Talkie (Funkgerät), mit Rauschen und Funk-Klang.
- **UI nur minimal:** eine kleine, unaufdringliche Anzeige, was man gerade in der Hand hält. Der Rucksack (Tab) ist ein eigenes Inventar-Fenster. Sonst nichts auf dem Bildschirm.
- **Modelle und Animationen:** selbst gemacht, von Fab/Marketplace oder Mixamo. Sag mir bei jedem Schritt, was ich wo holen kann und worauf ich achten muss (Lizenz, Skelett-Kompatibilität, Retargeting auf das Unreal-Skelett).
- **Story (Entwurf „Der Überlebende“, Details folgen):**
  - **Wer wir sind:** ein Team von Bergsteigern. Er ist einer von uns und wird seit einigen Monaten am Berg vermisst. Er war aufgebrochen, um die Spuren einer Expedition zu finden, die vor 40 Jahren in der Nordwand verschwand.
  - **Anfang (Filmszene):** Wir sind in unserem Teamraum und arbeiten an etwas. Plötzlich knackt das Funkgerät: Seine Stimme, schwach, er braucht Hilfe. Wir machen uns auf den Weg.
  - **Mitte:** Er meldet sich über das Walkie-Talkie an bestimmten Stellen, wenn wir ein Lager erreichen, und manchmal auch zufällig. Er kennt die Wand und gibt Tipps. Seine Stimme wird immer seltsamer, manchmal führt er das Team in ein Nest. Tagebuchseiten der alten Expedition und Notizen von ihm erzählen, was passiert ist. Weit oben findet man sein leeres Biwak voller Kratzspuren und Federn.
  - **Wendung:** Das letzte Tagebuch der alten Expedition: „Wir waren oben. Wir haben es geschafft.“ Sie starb erst beim Abstieg im Sturm. Er ist ihrer Spur bis nach oben gefolgt, dann haben ihn die Kreaturen ins Nest geschleppt.
  - **Die böse Stimme:** Schon in den Tagebüchern der Expedition und in seinen Notizen taucht eine fremde, böse Stimme auf, die man „hört“. Das ist die Kreatur, die ihn langsam übernimmt.
  - **Gipfel (ganz oben, Ort des Endkampfs):** Sonnenaufgang über dem Wolkenmeer, die alte Fahne der Expedition steckt im Schnee. Daneben er, noch fast er selbst. Nur seine Schulter ist schon von Kreaturen-Material überwuchert, nicht der Kopf. Die Substanz ist eine violette Infektion (violette Adern, glänzende Wucherungen, pulsiert schwach), kein Eis; Details in Vorbereitung/Kreaturen_Entwuerfe.md. Während das Team ihn retten will, übernimmt die Kreatur die Kontrolle, und er wird zum Endgegner.
  - **Endkampf gegen ihn: 5 klare Stufen, nicht fliessend.** Nach einer bestimmten Anzahl Treffer (du schlägst die Werte vor, einstellbar) schreit er auf und verwandelt sich sichtbar in die nächste Stufe. Die böse Stimme redet mit jeder Stufe mehr durch ihn, und er wird böser, grösser und mächtiger. Das Kreaturen-Material breitet sich von der Schulter über den ganzen Körper aus.
    - Stufe 1: fast noch er selbst, nur fremdgesteuert
    - Stufe 2 und 3: zunehmend verwandelt, neue Angriffe kommen dazu
    - Stufe 4: viel grösser, mächtiger und stärker
    - Stufe 5: am stärksten. Nach einer Weile in Stufe 5 und weiteren Treffern flieht er (siehe Ende).
    - Welche Angriffe in welcher Stufe dazukommen, schlägst du vor. Seine Angriffe:
    - Er schlägt die Haken des Teams aus. Wer gesichert schiessen will, muss neu sichern.
    - Er greift das Seil an, hängt sich daran und zerrt. Wen er erwischt, muss sich festkrallen, während die anderen schiessen.
    - Er ruft Sturzflieger und andere befallene Kreaturen heran.
    - Er löst Lawinen und Beben aus. Das Team muss sich festhalten oder in Deckung gehen.
    - Falsche Stimmen über Funk: Er imitiert die Stimmen von Mitspielern („Komm hier rüber!“) und lockt einzelne Spieler weg.
  - **Wie man ihn bekämpft:** Schiessen, aber gut nur gesichert. Mit der Harpune kann man ihn an den Fels nageln, sodass er sich kurz nicht bewegen kann; dann ist er verwundbar.
  - **Er kommt kurz zu sich:** Zwischendurch, z.B. zwischen den Stufen, gewinnt er für ein paar Sekunden die Kontrolle zurück und schreit verzweifelt. Es gibt dafür etwa 5 Voicelines, erste Entwürfe:
    1. „Hilf mir!“
    2. „Ich verliere die Kontrolle!“
    3. „Sie ist in meinem Kopf, lasst mich nicht allein!“
    4. „Das bin nicht ich … bitte!“
    5. „Ich will nach Hause.“
  - **Ende (offen für Teil 2):** Er wird nicht besiegt. Fast tot ruft er die Sturzflieger, sie packen ihn, heben ihn hoch und tragen ihn in die Wolken davon. Kurze Filmszene: Die Kamera folgt ihnen und zeigt einen zweiten Berg in der Ferne. Das Team überlebt knapp am letzten, schon verbogenen Haken und steckt seine Fahne neben die alte.
  - **Abspann:** Die eigene Figur steht oben, die Kamera zieht langsam weg, die Figur wird immer kleiner, der Berg immer grösser. Dann erscheint „Expedition abgeschlossen“, danach laufen die Fotos vom Aufstieg (automatische und selbst gemachte, siehe Kamera). Zum Schluss rauscht das Walkie-Talkie: ein neues Signal vom anderen Berg. Daran schliesst Teil 2 an.
  - **Filmszenen** gibt es nur am Anfang und bei seiner Flucht. Sonst bleibt alles in der Ego-Sicht spielbar, auch das Gespräch am Gipfel.
  - **Bewusst nicht im Spiel:** kein riesiges Wesen um den Berg, keine Flügel für ihn, kein Wegschlagen von Ausrüstung, kein Angriff aus der Sonne.
  - Seine Stimme hört man nur über Funk; in Nestern liegen Dinge von ihm. Filmrollen sind noch offen. Erfinde darüber hinaus nichts Festes.

## Systeme (Kurzfassung)
- **Ausdauer:** gering beim normalen Klettern, hoch an Überhängen und beim Springen, sehr hoch beim Einhand-Schiessen, extrem beim Halten eines fallenden Kameraden. Regeneriert auf Vorsprüngen, langsam am Haken. Leer = abrutschen.
- **Haken und Karabiner:** Haken mit dem Hammer einschlagen (Taste halten, 1–2 s, der Klang wird heller, wenn er fest sitzt). Risse gut, kompakter Fels braucht Bohrhaken (laut, lockt Gegner), Eis braucht Eisschrauben, brüchiger Fels hält schlecht. Etwa 8 Haken pro Person. Haken halten 1–3 Stürze und warnen vorher (verbiegen, Funken, Bröckeln). Der Letzte kann Haken ausschlagen. Selbstsicherung = beide Hände frei.
- **Harpune:** Waffe und Werkzeug. Zwei Schüsse spannen eine Leine von max. 30 m: Seilrutsche, Quergang, Brücke, Pendelpunkt, Gegner von der Wand ziehen. Trägt max. 2 Spieler, hält nur in Fels, Seilnager können sie kappen.
- **Nach einem Sturz:** Notfallschirm (einmalig), seltener Gleitschirm. Fixseile (2–3 Rollen à 50 m pro Abschnitt) plus Steigklemme bringen Abgestürzte schnell zurück. Tod = Respawn im letzten Biwak-Lager.
- **Waffen** (erfundene Namen, keine echten Marken): Pistole (einhändig, 17 Schuss), Revolver (6 Schuss, Rückstoss kostet Ausdauer, Nachladen nur gesichert), Sturmgewehr und Scharfschützengewehr (zweihändig, nur gesichert oder auf Vorsprung, das gilt auch fürs Nachladen; beim Scharfschützengewehr kostet Atem anhalten Ausdauer, Rückstoss schwingt ins Seil), Messer (immer dabei, kein Inventarplatz, Nahkampf und Seil kappen), Harpune, Signalpistole. Jede Waffe ausser dem Messer belegt genau einen Inventarplatz.
- **Gegner:** Sturzflieger (packen Spieler und reissen sie von der Wand), Felskrabbler (stossen weg, zerstören Griffe), Seilnager (greifen Seile und Leinen an), Nester (spawnen Gegner, sammeln Glänzendes), Endgegner am Gipfel: der übernommene Überlebende (siehe Story). Umwelt: Steinschlag, Eisbrüche, Windböen mit Warnsignal, Lawinen.
- **Items:** Inventar 4–5 Plätze, Gewicht kostet Ausdauer. Woher: Lager-Kiste (Team teilt auf, Rollen entstehen), verschollene Expedition (erfrorene Bergsteiger mit Rucksäcken, Tagebuchseiten, Filmrollen = Story, Funde immer am selben Ort), Biwakschachteln, riskante Funde abseits der Route, Nester, Weitergeben (am Seil sicher und langsam, Zuwerfen schnell, daneben = verloren).
- **Verbrauchsitems:** Energieriegel, Kreide, Verband, Thermoskanne mit Tee (3 Portionen, wärmt, kann Mitspielern gegeben werden). **Ausrüstung:** Steigeisen, Stirnlampe, Fernglas, Funkgerät, Daunenjacke, Handschuhe, Schneebrille, Kamera (eigene Fotos, die im Abspann vorkommen). **Selten:** Gleitschirm.
- **Automatische Fotos:** Das Spiel macht unterwegs selbst Bilder von wichtigen und lustigen Momenten (Stürze, Rettungen, knappe Momente, Sonnenaufgang). Sie laufen im Abspann.
- **Kälte:** wird mit Höhe, Nacht, Wind, Sturm, Schatten und Nässe stärker. Steife Finger = schneller Ausdauerverlust und unruhiges Zielen, zu lange kalt = Erfrierungen. Wärmen: Lagerfeuer, Biwakschachtel, Sonne, Tee, Jacke und Handschuhe. Unter den Wolken wirken Nacht, Schatten und Nässe nur schwach; der Sturm enthält den Wind. Die Kälte-Stufe 0 bis 3 (warm, frierend, steife Finger, Erfrierung) steuert die sichtbaren Effekte. Logik und Startwerte: Kollege/Aufgaben_3/Kaelte (mit den Korrekturen aus Übergabe 4).
- **Schneeblindheit:** Sonne auf Schnee und Eis überstrahlt das Bild. Die Schneebrille hilft, macht aber nachts und in Höhlen dunkler.
- **Abnutzung:** Steigeisen, Messer, Seil und Waffen nutzen sich sichtbar ab (rutschen, kappen langsamer, reissen eher, Ladehemmungen). Repariert wird nur im Lager, z.B. mit dem Schleifstein. Man findet auch kaputte Ausrüstung und Waffen, die man erst reparieren muss.
- **Herstellen im Lager:** Krabbler-Panzer → Steinschlagschutz, Flieger-Federn → wärmere Jacke, Flieger-Krallen → bessere Steigeisen, Seilnager-Fell → Seilschutz, Altmetall (aus Funden der Expedition und kaputter Ausrüstung) → neue Haken. Teile wiegen und belegen Platz.
- **Nicht im Spiel:** Portaledge, Spezialmunition.

## Weitere Entscheidungen
- **Der Berg:** sehr lang und riesig. Die Zahl von 5 Abschnitten ist nur provisorisch; wichtiger ist, dass alles natürlich ineinanderfliesst. Unten ist es einfacher, nach oben wird es immer schwieriger. **Rastplätze:** Schon unten eher wenige, damit man sich nicht an ständige Pausen gewöhnt. Das Spiel soll von Anfang an relativ schwierig sein. Nach oben werden natürliche Rastplätze noch seltener. Vorsprünge und Überhänge müssen natürlich aussehen und zum Berg gehören (Gesteinsbänder, Absätze, Risse), nie wie hingestellte Plattformen. Wo es keinen Vorsprung gibt, rastet man selbst: Haken in Risse und Lücken schlagen und sich mit dem Karabiner einhängen, oder sich an einem selbst befestigten Fixseil einhängen. Haken sind knapp und können im Lager hergestellt werden. Es gibt viele mögliche Routen: oft eine offene Wand mit freier Wahl, manchmal Abzweigungen, manchmal Stellen, an denen man nur läuft oder wenig klettert. Mehrere Dinge können gleichzeitig passieren (z.B. Wetterumschwung während eines Angriffs). Die genaue Aufteilung schlägst du vor.
- **Lager und Aufbau:** 4 Biwak-Lager plus Start, dazwischen Biwakschachteln. Eine riesige Nordwand: unter den Wolken Fels (mit einer Höhle quer durch den Berg), über den Wolken (gut die Hälfte) Gletscherterrasse, Eiswand, Sturmzone, Gipfelgrat. Erst über den Wolken richtig kalt mit Schnee, Gletscher und eisigen Stürmen. Grundsätzlich sonniges Wetter, das durch Ereignisse (Sturm, Endkampf) verdrängt wird. Details in Vorbereitung/Berg_Plan.md.
- **Kreaturen:** keine echten Tiere, sondern aggressive Fantasiewesen, inspiriert von Alpensagen oder frei erfunden, eventuell selbst in Blender modelliert. Für die ersten Prototypen entscheidest du das Aussehen. Alle Kreaturen sind von derselben Substanz befallen, die auch ihn verwandelt: eine violette Infektion (violette Adern, glänzende Wucherungen, pulsiert schwach, leuchtet im Dunkeln), nicht Eis. Deshalb kann er sie im Endkampf rufen. Violett heisst im Spiel immer Gefahr.
- **Sein Modell:** Du entscheidest. Möglich ist ein MetaHuman als Basis mit Kreaturen-Teilen in Schichten pro Stufe; wenn das schlecht aussieht, bauen wir es selbst in Blender.
- **Sound:** Mix aus fertigen Sounds (Fab, kostenlose Sammlungen), selbst aufgenommenen und generierten.
- **Musik:** dauerhaft leise im Hintergrund, an Schlüsselstellen lauter, im Endkampf richtige Kampfmusik. Details besprechen wir später.
- **Stimmen:** von mir und meinen Kollegen eingesprochen, ergänzt durch KI-Stimmen (Lizenz prüfen). Funk mit passendem Effekt.
- **Sprache:** zuerst Deutsch, später Englisch. Alle Texte von Anfang an so anlegen, dass sie übersetzbar sind (String Tables), mit Untertiteln.
- **Kein Tutorial.** Klettern soll sich selbstverständlich anfühlen. Beim ersten Mal zeigt das Spiel kurz die Tasten an: z.B. wenn man das erste Mal an die Wand läuft, das erste Mal einen Haken oder eine Waffe in der Hand hat.
- **Spielerzahl:** gebaut für 2 bis 4 Spieler. Ich muss aber auch allein testen können: allein ohne Seil, sonst alles gleich.
- **Anpassung an die Spielerzahl:** Mit mehr Spielern machen Gegner etwas mehr Schaden, haben etwas mehr Leben, und es kommen ein klein wenig mehr Gegner.
- **Schwierigkeitsstufen:** Einsteiger, Normal und Expedition (schwer). Respawn in den Lagern gibt es auf allen Stufen. Auf Expedition zusätzlich: Ausdauer sinkt schneller, Monster sind stärker, weniger Haken und Vorräte in der Lager-Kiste, härteres Wetter (schneller auskühlen, Stürme öfter und länger), brüchigerer Fels (mehr Griffe brechen weg), schlauere Gegner (greifen abgestimmt an, warten, bis jemand ungesichert ist), kürzere Funk-Reichweite (das Team muss enger zusammenbleiben), Lärm lockt Gegner an (Schüsse, Hammerschläge und auch lautes Reden im Voice-Chat ziehen Kreaturen in der Nähe an; wer ins Mikrofon schreit, wird gehört). Bohrhaken und Schüsse locken Gegner auf allen Stufen an; Hammerschläge und Voice-Chat nur auf Expedition.
- **Veröffentlichung:** vorerst nur für mich und meine Freunde. Kein Steam-Release geplant.
- **Optionsmenü:** Grafikstufen (High-End, aber herunterstellbar), Tastenbelegung, Lautstärke für Musik, Effekte und Stimmen, Sichtfeld, Untertitel, Kamerawackeln aus, Bewegungsunschärfe aus. Keine optionalen Anzeigen für Ausdauer, Kälte oder Schaden.
- **Testen:** ich allein und regelmässig mit meinen Kollegen.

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
Ziel: Ein Freund kann über das Internet beitreten (nur PC, 2 bis 4 Spieler, ein Spieler hostet). Schlag Steam oder Epic Online Services vor und richte es ein, nur so viel, wie für einen Test nötig ist: hosten, einladen, beitreten. Menü und Lobby kommen erst in Phase 15. Bis zum eigenen Voice-Chat nutzen wir Discord.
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
Ziel: Der Server rechnet eine Abstandsregel mit höchstens 10 m. Wer weiter will, wird gebremst oder zieht den anderen mit. Clients sehen eine geglättete Version. Spielt nur eine Person, gibt es kein Seil (Solo-Test), sonst bleibt alles gleich.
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
Ziel: Notfallschirm öffnen (einmalig). Fixseil-Rollen (2–3 à 50 m) an der Wand verankern; mit der Steigklemme etwa fünfmal so schnell wie beim Klettern hochsteigen (2.5 m/s), dabei verwundbar.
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

### Übersicht der Phasen ab 8

Ab hier wird zuerst gruppenweise gebaut (alle Items, alle Gegner, alle Naturgefahren), dann der ganze Berg von unten nach oben, dann Story, Endkampf, Sound und der Abschluss.

| Phase | Inhalt |
|---|---|
| 8 | Waffen, Items und Ausrüstung (alles zusammen) |
| 9 | Gegner (alle zusammen) |
| 10 | Natur und Wetter (alles zusammen) |
| 11 | Der ganze Berg, von unten nach oben |
| 12 | Story und Inszenierung |
| 13 | Endkampf |
| 14 | Sound, Musik und Stimmen |
| 15 | Menü, Optionen und Fertigstellen |

### Phase 8 – Waffen, Items und Ausrüstung

#### 8.1 Schaden und Heilung
```
Schritt 8.1 – Schaden und Heilung.
Ziel: ein Lebens-System ohne Balken. Schaden durch Stürze, Gegner und später Erfrierungen. Spürbar durch Pochen, Herzklopfen, leicht roten Bildrand und schweren Atem, je verletzter, desto stärker. Der Verband heilt. Tod führt zum Respawn im letzten Lager (gibt es schon aus 6.2).
Alle Werte einstellbar, auch für die Schwierigkeitsstufen und die Spielerzahl später.
Fertig wenn: Ich merke ohne Anzeige, wie schwer verletzt ich bin, und ein Verband hilft spürbar.
```

#### 8.2 Revolver
```
Schritt 8.2 – Revolver.
Ziel: auf dem Waffen-Grundsystem aus 5.2. 6 Schuss, hoher Schaden. Der Rückstoss reisst die Hand hoch und kostet Ausdauer. Nachladen nur gesichert. Erfundener Name.
Fertig wenn: Hängend schiessen geht, ist aber spürbar teuer, und Nachladen geht nur gesichert.
```

#### 8.3 Sturmgewehr
```
Schritt 8.3 – Sturmgewehr.
Ziel: zweihändig, Dauerfeuer gegen Schwärme und Nester, schwer (kostet beim Klettern mehr Ausdauer). Nur gesichert oder auf einem Vorsprung benutzbar. Erfundener Name.
Fertig wenn: Man muss sich sichern, bevor man es benutzt, und man spürt das Gewicht beim Klettern.
```

#### 8.4 Scharfschützengewehr
```
Schritt 8.4 – Scharfschützengewehr.
Ziel: zweihändig, grosse Reichweite. Atem anhalten beruhigt das Zielen, kostet aber Ausdauer; wer keucht, zielt unruhig. Der Rückstoss lässt einen ins Seil schwingen. Sehr schwer. Erfundener Name.
Fertig wenn: Ausgeruht trifft man einen Flieger im fernen Anflug, erschöpft kaum.
```

#### 8.5 Messer und Signalpistole
```
Schritt 8.5 – Messer und Signalpistole.
Ziel: Messer ist immer dabei, braucht keinen Inventarplatz, für Nahkampf und Seil kappen. Signalpistole verscheucht Flieger und erhellt Höhlen.
Fertig wenn: Ein Gegner lässt sich an der Wand mit dem Messer abwehren, und eine Leuchtkugel erhellt eine dunkle Stelle.
```

#### 8.6 Harpune: Leine spannen
```
Schritt 8.6 – Harpune: Leine spannen.
Ziel: Erster Schuss setzt einen Anker (oder man nimmt einen eigenen Haken), zweiter Schuss trifft die andere Seite, dazwischen spannt sich eine Leine von max. 30 m. Nutzung: Seilrutsche (abwärts, Hände belegt), Quergang (hangeln), Brücke fürs Team, Pendelpunkt. Hält nur in Fels, trägt max. 2 Spieler, Bolzen knapp und zurückholbar. Gegner von der Wand ziehen geht auch.
Fertig wenn: Das Team überquert eine Schlucht über die Leine, und bei 3 Spielern reisst sie.
```

#### 8.7 Enterhaken-Werfer
```
Schritt 8.7 – Enterhaken-Werfer.
Ziel: Er zieht einen zu einem entfernten Vorsprung hoch. Ziel ist der angeschaute Griff.
Fertig wenn: Eine sonst unerreichbare Stelle ist erreichbar, und Hände und Füsse greifen danach sauber zu.
```

#### 8.8 Verbrauchsitems
```
Schritt 8.8 – Alle Verbrauchsitems.
Ziel: Energieriegel (Ausdauer sofort), Kreide (Klettern kostet eine Zeit lang weniger Ausdauer), Verband (heilt), Thermoskanne mit Tee (3 Portionen, wärmt und gibt etwas Ausdauer, im Lager auffüllbar, kann einem Mitspieler gegeben werden). Benutzen mit kurzer, sichtbarer Animation; an der Wand nur mit einer freien Hand.
Den Wärme-Effekt des Tees vorerst nur vorbereiten, die Kälte kommt in Phase 10.
Fertig wenn: Jedes Item wirkt spürbar, und ich kann einem Mitspieler Tee geben.
```

#### 8.9 Ausrüstung
```
Schritt 8.9 – Ausrüstung.
Ziel: Steigeisen (für Eis), Stirnlampe (Nacht, Höhlen), Fernglas (Route planen, Gegner markieren, Markierung sehen alle), Funkgerät, Daunenjacke (wärmer, aber schwer), Handschuhe (Finger werden später steif, Schiessen etwas ungenauer), Schneebrille. Wirkungen, die von Kälte oder Sonne abhängen, vorerst nur vorbereiten (Phase 10).
Fertig wenn: Alle Teile lassen sich tragen und anlegen, und Steigeisen, Stirnlampe und Fernglas wirken schon spürbar.
```

#### 8.10 Kamera und automatische Fotos
```
Schritt 8.10 – Kamera und automatische Fotos.
Ziel: Die Kamera ist ein Item: man hält sie sichtbar in der Hand und macht Fotos. Zusätzlich macht das Spiel automatisch Fotos von wichtigen und lustigen Momenten (Sturz, Rettung im letzten Moment, Seil gekappt, Flieger erwischt jemanden, Sonnenaufgang). Alle Fotos werden pro Aufstieg gespeichert, für den Abspann (Phase 12).
Schlag vor, wie das Spiel „lustige“ und „wichtige“ Momente erkennt.
Fertig wenn: Nach einer Testrunde gibt es eine Sammlung aus eigenen und automatischen Fotos, die ich anschauen kann.
```

#### 8.11 Items weitergeben
```
Schritt 8.11 – Items weitergeben.
Ziel: Über das Seil ein Item hoch- oder herunterlassen (sicher, langsam). Zuwerfen (schnell); wer nicht fängt, verliert das Item in die Tiefe. Fangen mit E. Werfen geht auch hängend, ist dann aber ungenauer. Logik und Werte: Kollege/Aufgaben_4/Weitergeben.
Fertig wenn: Ein Item fällt sichtbar in den Abgrund, wenn der andere nicht fängt.
```

#### 8.12 Abnutzung, Reparatur und kaputte Funde
```
Schritt 8.12 – Abnutzung und Reparatur.
Ziel: Steigeisen, Messer, Seil und Waffen nutzen sich ab, sichtbar am Gegenstand (stumpfe Zacken, ausgefranstes Seil, Rost/Vereisung), ohne Balken. Folgen: stumpfe Steigeisen rutschen, stumpfes Messer kappt langsamer, ausgefranstes Seil reisst eher, abgenutzte Waffe hat Ladehemmungen. Reparatur nur im Lager (Schleifstein, Seil flicken, Waffe reinigen). Man findet auch kaputte Ausrüstung und Waffen, die erst nach der Reparatur richtig funktionieren.
Fertig wenn: Ein stumpfes Steigeisen rutscht, und nach dem Schleifen im Lager greift es wieder.
```

#### 8.13 Herstellen im Lager
```
Schritt 8.13 – Herstellen im Lager.
Ziel: Aus Kreaturen-Teilen im Lager Ausrüstung bauen: Krabbler-Panzer → Steinschlagschutz, Flieger-Federn → wärmere Jacke, Flieger-Krallen → bessere Steigeisen, Seilnager-Fell → Seilschutz, Altmetall → neue Haken (Haken sind knapp, das ist wichtig für die Rastplätze). Teile wiegen und belegen Platz. Die Teile selbst kommen in Phase 9 von den Gegnern und aus Funden; bis dahin Test-Teile.
Menü: übersichtlich und simpel. Eine einzige Liste ohne Kategorien, pro Zeile Ergebnis, Zutaten mit „habe / brauche“ und ein Knopf „Herstellen“. Nicht herstellbar = ausgegraut, fehlende Zutat rot. Immer gleiche Reihenfolge. Ein Klick stellt her, keine Bestätigung. Rezepte in Vorbereitung/Werte/DT_Rezepte.csv, Logik in Kollege/Aufgaben_4/Herstellen.
Fertig wenn: Ich trage ein Teil ins Lager und stelle daraus etwas her, das spürbar wirkt.
```

#### 8.14 Gleitschirm
```
Schritt 8.14 – Gleitschirm.
Ziel: selten und wertvoll. Bei einem Sturz öffnen und zu einer anderen Stelle der Wand gleiten. Wind beeinflusst den Flug.
Fertig wenn: Ein Absturz endet mit einem kontrollierten Gleitflug und einer Landung an der Wand.
```

### Phase 9 – Gegner (alle zusammen)

#### 9.1 Die Substanz: gemeinsame Grundlage
```
Schritt 9.1 – Gegner-Grundlage.
Ziel: ein gemeinsames System für alle Kreaturen: Leben, Schaden, Aggression, Wahrnehmung (Sicht, Lärm z.B. vom Bohrhaken), Server-gesteuert. Alle sind von derselben Substanz befallen; bereite vor, dass der Endgegner sie später rufen kann.
Skalierung: Mit mehr Spielern etwas mehr Schaden, etwas mehr Leben und ein klein wenig mehr Gegner. Mit der Schwierigkeitsstufe stärker. Alles über Werte einstellbar.
Fertig wenn: Ein Test-Gegner wird bei 4 Spielern spürbar zäher als bei 2, ohne dass ich Code ändere.
```

#### 9.2 Sturzflieger fertigstellen
```
Schritt 9.2 – Sturzflieger fertig.
Ziel: den Graybox-Flieger aus 5.3 auf das neue System umbauen. Mehr Verhalten: im Schwarm kreisen, Angriffe abstimmen, vor der Signalpistole fliehen, Federn und Krallen fallen lassen (für Herstellen).
Fertig wenn: Zwei Flieger greifen abgestimmt an, und man kann sie mit Waffen und Signalpistole abwehren.
```

#### 9.3 Felskrabbler
```
Schritt 9.3 – Felskrabbler.
Ziel: kommen aus Felsspalten, stossen Spieler weg und zerstören Griffe (der Griff bricht unter der Hand). Mit Harpune von der Wand ziehbar, mit dem Messer abwehrbar. Lassen Panzer fallen.
Fertig wenn: Ein Griff bricht unter meiner Hand weg, und ich kann rechtzeitig reagieren, wenn ich aufpasse.
```

#### 9.4 Seilnager
```
Schritt 9.4 – Seilnager.
Ziel: klein, greifen gezielt Seil, Fixseile und gespannte Leinen an. Wird ein Seil zu lange angenagt, reisst es. Lassen Fell fallen.
Fertig wenn: Ein Seil reisst, wenn man den Nager nicht vertreibt.
```

#### 9.5 Nester
```
Schritt 9.5 – Nester.
Ziel: Brutstätten in der Wand, aus denen ständig Gegner kommen, bis man sie zerstört. Kreaturen sammeln Glänzendes: Ein zerstörtes Nest lässt sich plündern (Ausrüstung, Kreaturen-Teile, Dinge der Expedition und von ihm). Grosse Nester sind gut bewacht und haben bessere Beute.
Fertig wenn: Ein zerstörtes Nest hört auf zu spawnen und liefert Beute.
```

#### 9.6 Kreaturen-Entwürfe
```
Schritt 9.6 – Kreaturen-Entwürfe.
Ziel: Entwürfe für Sturzflieger, Felskrabbler und Seilnager. Keine echten Tiere, sondern aggressive Fantasiewesen, inspiriert von Alpensagen oder frei erfunden. Man soll sehen, dass alle von derselben Substanz befallen sind. Auf Distanz an der Silhouette erkennbar.
Gib mir je 2–3 Richtungen und wie ich sie umsetze: fertige Modelle (Fab), anpassen oder selbst in Blender bauen, inklusive Animationsliste.
Fertig wenn: Für jede Kreatur ist eine Richtung gewählt und klar, wie sie entsteht.
```

#### 9.7 Gegner zusammen testen
```
Schritt 9.7 – Gegner zusammen testen.
Ziel: alle Gegner gemischt in der Testwand, mit 1, 2 und 4 Spielern und auf allen Schwierigkeitsstufen. Finde, was unfair oder langweilig ist, und schlag Werte vor.
Fertig wenn: Eine Testrunde mit Kollegen fühlt sich herausfordernd, aber fair an.
```

### Phase 10 – Natur und Wetter (alles zusammen)

#### 10.1 Steinschlag und brüchiger Fels
```
Schritt 10.1 – Steinschlag und brüchiger Fels.
Ziel: Steinschlag mit Warnsignal (Geräusch, rieselnde Steine), brüchige Griffe, die nachgeben. Helm/Steinschlagschutz mindert Schaden.
Fertig wenn: Ich höre den Steinschlag kommen und kann mich in Deckung bringen.
```

#### 10.2 Eisbrüche
```
Schritt 10.2 – Eisbrüche.
Ziel: Eisflächen und Eiszapfen brechen, mit Knacken als Warnung. Eisschrauben in brechendem Eis halten schlechter.
Fertig wenn: Eine Eisplatte bricht, und man hat es knacken gehört.
```

#### 10.3 Lawinen und Beben
```
Schritt 10.3 – Lawinen und Beben.
Ziel: Lawinen mit Warnsignal, man muss sich festkrallen oder in Deckung. Beben lassen die Wand zittern, Griffe lockern sich, Schnee rieselt. Beide müssen später auch vom Endgegner ausgelöst werden können.
Fertig wenn: Eine Lawine reisst ungesicherte Spieler mit, gesicherte überstehen sie.
```

#### 10.4 Kälte-System
```
Schritt 10.4 – Kälte.
Ziel: Kälte ohne Anzeige: Atemdampf, Zittern, Zähneklappern, Frost am Bildrand, Hände werden rötlich, dann bläulich. Kälter durch Höhe, Nacht, Wind, Sturm, Schatten, Nässe. Folgen: steife Finger (Ausdauer sinkt schneller, Zielen unruhiger), zu lange kalt = Erfrierungen (Schaden). Wärmen: Lagerfeuer, Biwakschachtel, Sonne, Tee, Daunenjacke, Handschuhe. Jetzt die vorbereiteten Effekte aus 8.8 und 8.9 aktivieren. Mit dem Schneesturm aus 7.4 testen.
Fertig wenn: Ein Spieler merkt ohne Anzeige, dass er sich aufwärmen muss.
```

#### 10.5 Schneeblindheit
```
Schritt 10.5 – Schneeblindheit.
Ziel: Sonne auf Schnee und Eis überstrahlt das Bild zunehmend. Die Schneebrille verhindert es, macht das Bild aber nachts und in Höhlen dunkler. Mit dem Tageszyklus testen.
Fertig wenn: Ohne Brille blendet die Mittagssonne spürbar, mit Brille nicht.
```

#### 10.6 Wetter-Regie
```
Schritt 10.6 – Wetter-Regie.
Ziel: ein System, das Wetter und Naturgefahren natürlich verteilt: abhängig von Höhe, Tageszeit und Schwierigkeit, manchmal mehrere Dinge gleichzeitig (z.B. Sturm während eines Angriffs), aber nie unfair gehäuft. Unten ruhiger, oben härter.
Fertig wenn: Zwei Testrunden an derselben Stelle fühlen sich unterschiedlich, aber beide natürlich an.
```

### Phase 11 – Der ganze Berg (von unten nach oben)

#### 11.1 Plan des Bergs
```
Schritt 11.1 – Plan des ganzen Bergs.
Ziel: Hilf mir, den Berg zu planen, bevor wir bauen. Grundlage ist der Entwurf in Vorbereitung/Berg_Plan.md (eine riesige Nordwand mit Höhle und Gletscherterrasse, unter und über den Wolken, 4 Lager, Wetter, Landmarken, Schweizer Wegweiser); lies ihn und arbeite ihn aus. Er soll riesig sein und lange dauern, ohne harte Zonen-Grenzen; Wald, Fels, Eis, Sturm und Gipfel fliessen ineinander, mit Merkmalen je nach Höhe. Unten leichter, oben schwerer, aber schon unten relativ schwierig.
Rastplätze: schon unten eher wenige, oben noch seltener. Alle Vorsprünge und Überhänge müssen natürlich zum Berg gehören. Plane bewusst Stellen, an denen man nur mit Haken (in Rissen und Lücken) und Karabiner oder an einem Fixseil rasten kann.
Plane: grobes Höhenprofil, wo sich was ändert, 3 bis 5 Lager, Biwakschachteln, Routen (meist offene Wand mit freier Wahl, Abzweigungen, Laufpassagen), wo Gegner, Nester, Funde der Expedition, sein Biwak und riskante Funde liegen, welche Ausrüstung wo wichtig wird. Gib mir realistische Grössen und Spielzeiten, und wie wir es mit World Partition aufteilen.
Fertig wenn: Ein Plan (Skizze plus Liste) liegt vor, und ich bin damit einverstanden.
```

#### 11.2 Blockout des ganzen Bergs
```
Schritt 11.2 – Grobform des ganzen Bergs.
Ziel: den ganzen Berg grob als Graybox bauen (World Partition, HLOD), damit Grösse, Wege und Blicke stimmen, bevor Details kommen.
Fertig wenn: Ich kann (z.B. mit einem Debug-Flugmodus) den ganzen Berg abfliegen, und er fühlt sich riesig an.
```

#### 11.3 Unterer Teil
```
Schritt 11.3 – Unterer Teil bis zum ersten Lager.
Ziel: im Detail bauen, mit dem Look aus Phase 7, allen passenden Gegnern, Naturgefahren und Funden. Hier lernt man das Spiel nebenbei (siehe Tastenhinweise in 15.4): erst leichte Wand, dann eine Stelle für den ersten Haken, dann der erste Sturzflieger, erste Leiche der Expedition.
Fertig wenn: Kollegen schaffen den unteren Teil ohne Erklärung von mir.
```

#### 11.4 Mittlerer Teil
```
Schritt 11.4 – Mittlerer Teil.
Ziel: der Übergang in Fels und Eis, mehr Gegner, Nester, Pendeln, Eiswand, erste schwere Wetterwechsel. Fliessender Übergang vom unteren Teil.
Fertig wenn: Der Teil ist durchspielbar, und der Übergang wirkt natürlich.
```

#### 11.5 Oberer Teil
```
Schritt 11.5 – Oberer Teil.
Ziel: Sturm, Nacht, extreme Kälte, Seilnager, sein leeres Biwak, das Wolkenmeer. Das härteste Stück des Bergs.
Fertig wenn: Der Teil fühlt sich wie der härteste an, ist aber schaffbar.
```

#### 11.6 Gipfel
```
Schritt 11.6 – Gipfel.
Ziel: der Ort ganz oben: alte Fahne, Platz für den Endkampf mit Stellen zum Sichern, Deckung, Absturzkanten, Blick auf den Sonnenaufgang und auf den ganzen Weg nach unten.
Fertig wenn: Der Gipfel ist als Kampfort spielbar (noch ohne Gegner) und sieht aus wie das Schlüsselbild des Spiels.
```

#### 11.7 Ganzer Durchlauf
```
Schritt 11.7 – Ganzer Durchlauf.
Ziel: Den ganzen Berg mit Kollegen am Stück spielen, über mehrere Abende mit Speichern in den Lagern. Liste mit Problemen erstellen und sortieren.
Fertig wenn: Wir kommen einmal von unten bis zum Gipfel.
```

### Phase 12 – Story und Inszenierung

#### 12.1 Intro-Filmszene
```
Schritt 12.1 – Intro.
Ziel: Filmszene im Teamraum der Bergsteiger: Wir arbeiten an etwas, das Funkgerät knackt, seine Stimme bittet um Hilfe, wir brechen auf. Danach Übergang ins Spiel am Fuss des Bergs. Umsetzung mit Sequencer. Schlag vor, wie wir die Spielerfiguren zeigen, ohne die Ego-Sicht zu verraten.
Fertig wenn: Das Intro läuft von Anfang bis Ende und endet nahtlos im Spiel.
```

#### 12.2 Funk-System
```
Schritt 12.2 – Funksprüche.
Ziel: Er meldet sich über das Walkie-Talkie an bestimmten Stellen, beim Erreichen eines Lagers und manchmal zufällig. Seine Stimme wird nach oben hin immer seltsamer, manchmal schickt er das Team in ein Nest. Alle Funksprüche mit Untertiteln, übersetzbar. Liste der Funksprüche als Entwurf.
Fertig wenn: Auf einem Testaufstieg hört man ihn an sinnvollen Stellen, und seine Stimme verändert sich spürbar.
```

#### 12.3 Tagebuch und Notizen
```
Schritt 12.3 – Tagebuch.
Ziel: Tagebuchseiten der alten Expedition und Notizen von ihm. Beim Finden werden sie vorgelesen, im Rucksack (Tab) kann man sie nachlesen. Die böse Stimme taucht darin langsam auf. Schreib einen ersten Entwurf aller Seiten, verteilt über den Berg, mit der Wendung („Wir waren oben. Wir haben es geschafft.“).
Fertig wenn: Alle Seiten sind platziert und erzählen beim Aufstieg die Geschichte bis zur Wendung.
```

#### 12.4 Die Expedition in der Wand
```
Schritt 12.4 – Spuren der Expedition.
Ziel: die Funde der alten Expedition und von Elias, immer am selben Ort, siehe Vorbereitung/Story_Texte.md (Abschnitt „Wo man die Expedition findet“): Peter Gisler früh und weit unten, abgestürzt und zwischen Felsen eingeklemmt; Hanna und Kälin in ihrem völlig zerfetzten Zelt auf der Gletscherterrasse, mit Elias' Jacke über Hannas Schultern; Beat Imhof weiter oben (obere Eiswand) in einer kleinen Höhle, halb verwandelt, in einem Nest; Elias' leeres Biwak in der Sturmzone. Dazu Rucksäcke, alte Haken und Seile von 1986.
Fertig wenn: Man erkennt beim Aufstieg die Spur der Expedition und seine Spur.
```

#### 12.5 Gipfel und Ende
```
Schritt 12.5 – Gipfel-Szene und Ende.
Ziel: In Ego-Sicht: Ankunft am Gipfel, er sitzt bei der alten Fahne, die Übernahme durch die Kreatur, Übergang in den Endkampf (Phase 13). Nach dem Kampf: Flucht mit den Sturzfliegern als kurze Filmszene mit Blick auf den zweiten Berg. Das Team steckt seine Fahne.
Abspann: eigene Figur oben, Kamera zieht langsam weg, Figur wird kleiner, Berg grösser, „Expedition abgeschlossen“, dann die Fotos aus 8.10, zum Schluss neues Funksignal vom anderen Berg.
Fertig wenn: Das Ende läuft vom Gipfel bis zum letzten Funksignal durch.
```

### Phase 13 – Endkampf

#### 13.1 Kampf-Grundlage (Graybox)
```
Schritt 13.1 – Endkampf-Grundlage.
Ziel: Er als Gegner am Gipfel, noch als Graybox. 5 klare Stufen, Wechsel nach einer einstellbaren Anzahl Treffer, mit Aufschrei und sichtbarer Verwandlung. Teile die Angriffe auf die Stufen auf (Haken ausschlagen, Seil angreifen, Kreaturen rufen, Lawinen und Beben, falsche Funkstimmen) und schlag mir die Verteilung vor. Mit Harpune kurz an den Fels nagelbar.
Fertig wenn: Man kann ihn in Graybox durch alle 5 Stufen bringen.
```

#### 13.2 Angriffe ausbauen
```
Schritt 13.2 – Seine Angriffe.
Ziel: alle Angriffe sauber umsetzen, im Multiplayer synchron. Falsche Funkstimmen: nutze die aufgenommenen Stimmen der Mitspieler oder vorbereitete Lines. In Stufe 4 ist er viel grösser und stärker, in Stufe 5 am stärksten.
Fertig wenn: Jede Stufe spielt sich spürbar anders und schwerer als die vorherige.
```

#### 13.3 Er kommt zu sich
```
Schritt 13.3 – Momente, in denen er zu sich kommt.
Ziel: Zwischen den Stufen gewinnt er kurz die Kontrolle zurück und schreit verzweifelt (5 Voicelines, siehe Projekt-Kontext). Die böse Stimme übernimmt danach wieder, mit jeder Stufe stärker.
Fertig wenn: Die Momente wirken emotional und sind klar vom Rest des Kampfs zu unterscheiden.
```

#### 13.4 Flucht
```
Schritt 13.4 – Flucht.
Ziel: Nach einer Weile in Stufe 5 und weiteren Treffern ruft er die Sturzflieger, sie heben ihn hoch und tragen ihn davon (Übergang in die Filmszene aus 12.5). Das Team hängt knapp am letzten, verbogenen Haken.
Fertig wenn: Die Flucht passiert zuverlässig, auch wenn das Team sehr stark oder sehr schwach ist.
```

#### 13.5 Sein Modell und die Verwandlung
```
Schritt 13.5 – Modell und Verwandlung.
Ziel: Entscheide, wie sein Modell entsteht (z.B. MetaHuman als Basis mit Kreaturen-Teilen in Schichten pro Stufe; wenn das schlecht aussieht, in Blender). Die Verwandlung beginnt an der Schulter und breitet sich über den Körper aus; der Kopf bleibt am längsten menschlich. 5 Stufen, Stufe 4 und 5 deutlich grösser.
Fertig wenn: Alle 5 Stufen sind als Modell im Kampf sichtbar.
```

#### 13.6 Feinschliff
```
Schritt 13.6 – Endkampf-Feinschliff.
Ziel: mit 1, 2 und 4 Spielern und auf allen Schwierigkeitsstufen testen, Werte anpassen, Musik und Sound einbinden.
Fertig wenn: Der Kampf ist für Kollegen beim ersten Versuch schwer, aber nach ein paar Versuchen schaffbar.
```

### Phase 14 – Sound, Musik und Stimmen

#### 14.1 Geräusche
```
Schritt 14.1 – Geräusche.
Ziel: Sound für Wind, Atem, Klettern (Griffe, Steine, Eis), Haken, Seil, Waffen, Kreaturen, Wetter. Mix aus fertigen Sounds (Fab, kostenlose Sammlungen), selbst aufgenommenen und generierten. Sag mir, was ich selbst aufnehmen kann und wie. Räumlicher Klang (MetaSounds, Attenuation).
Fertig wenn: Mit geschlossenen Augen hört man, wo man ist und was passiert.
```

#### 14.2 Musik
```
Schritt 14.2 – Musik.
Ziel: dauerhaft leise im Hintergrund, an Schlüsselstellen lauter (z.B. Sonnenaufgang), im Endkampf richtige Kampfmusik, die mit den Stufen steigt. Schlag Quellen vor (Lizenz beachten).
Fertig wenn: Die Musik unterstützt die Stimmung, ohne zu nerven.
```

#### 14.3 Stimmen
```
Schritt 14.3 – Stimmen.
Ziel: alle Sprachaufnahmen (er, die böse Stimme, Funksprüche, Tagebücher, Voicelines). Eingesprochen von mir und meinen Kollegen, ergänzt durch KI-Stimmen. Funk-Effekt, Effekt für die böse Stimme. Untertitel. Gib mir eine Aufnahme-Liste und Tipps für Aufnahmen zu Hause.
Fertig wenn: Alle Stimmen sind im Spiel und klingen zusammen stimmig.
```

#### 14.4 Voice-Chat und Walkie-Talkie
```
Schritt 14.4 – Voice-Chat.
Ziel: In der Nähe hört man sich direkt, leiser mit Distanz. Weiter weg nur über das Walkie-Talkie, mit Rauschen und Funk-Klang. Schlag die Technik vor, passend zu Steam oder Epic.
Fertig wenn: Ein abgestürzter Spieler ist nur noch über Funk zu hören.
```

### Phase 15 – Menü, Optionen und Fertigstellen

#### 15.1 Hauptmenü, Lobby und Speichern
```
Schritt 15.1 – Hauptmenü, Lobby, Speichern.
Ziel: Hauptmenü mit dem ganzen Berg im Hintergrund, Lobby für 2 bis 4 Spieler (einladen, beitreten), Speichern in den Lagern, Aufstieg an einem anderen Abend fortsetzen.
Fertig wenn: Kollegen treten bei, und wir setzen einen Aufstieg vom letzten Lager aus fort.
```

#### 15.2 Schwierigkeitsstufen
```
Schritt 15.2 – Schwierigkeitsstufen.
Ziel: Einsteiger, Normal, Expedition. Respawn in den Lagern auf allen Stufen. Auf Expedition: Ausdauer sinkt schneller, Monster stärker, weniger Haken und Vorräte in der Lager-Kiste, härteres Wetter, brüchigerer Fels, schlauere Gegner (abgestimmte Angriffe, warten auf ungesicherte Spieler), kürzere Funk-Reichweite, Lärm lockt Gegner an (Schüsse, Hammerschläge und die Lautstärke im Voice-Chat werden von Kreaturen in der Nähe gehört; nutzt die Wahrnehmung aus 9.1 und den Voice-Chat aus 14.4). Alle Stellschrauben als Werte pro Stufe einstellbar.
Fertig wenn: Die drei Stufen fühlen sich klar unterschiedlich an.
```

#### 15.3 Optionsmenü
```
Schritt 15.3 – Optionsmenü.
Ziel: Grafikstufen (High-End bis herunterstellbar, siehe 7.6), Tastenbelegung, Lautstärke für Musik, Effekte und Stimmen, Sichtfeld, Untertitel, Kamerawackeln aus, Bewegungsunschärfe aus. Keine optionalen Anzeigen.
Fertig wenn: Alle Optionen wirken sofort und bleiben nach einem Neustart gespeichert.
```

#### 15.4 Tastenhinweise beim ersten Mal
```
Schritt 15.4 – Tastenhinweise.
Ziel: kein Tutorial. Beim ersten Mal zeigt das Spiel kurz und unaufdringlich die Tasten: erstes Mal an der Wand, erster Haken, erste Waffe in der Hand, erstes Item, Rucksack, Seil kappen usw. Danach nie wieder (pro Spieler gespeichert).
Fertig wenn: Ein neuer Spieler versteht alles ohne Erklärung, und erfahrene Spieler sehen keine Hinweise mehr.
```

#### 15.5 Fertiger Build für Freunde
```
Schritt 15.5 – Build für Freunde.
Ziel: ein fertiges Spiel bauen (Packaging), das meine Freunde installieren und starten können. Wie verteile ich es am einfachsten, und wie spiele ich Updates nach?
Fertig wenn: Ein Freund installiert das Spiel auf seinem PC und wir spielen zusammen.
```

#### 15.6 Englisch (später)
```
Schritt 15.6 – Englische Version.
Ziel: alle Texte, Untertitel und Stimmen auf Englisch, Sprache im Menü wählbar.
Fertig wenn: Das ganze Spiel ist auf Englisch spielbar.
```

**Später besprechen:** weitere Boni (Glücksbringer, Trophäen), Filmrollen, weitere Stellschrauben für die Schwierigkeit, genaue Musik.
