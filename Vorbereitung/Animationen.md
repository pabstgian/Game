# SEILSCHAFT – Animationen für das Klettern

## Grundsatz: Die Arme bleiben frei

Das Klettern ist frei und prozedural: Du schaust auf einen Griff, Linksklick oder Rechtsklick setzt die Hand dorthin, die Füsse folgen automatisch. **Wo Hände und Füsse sind, bestimmt allein die IK (Inverse Kinematik), nie eine Animation.**

Fertige Kletter-Animationen (z.B. „Climbing Up Wall“ als Schleife) können das Klettern deshalb **nicht steuern**. Sie liefern nur:
- die **Grundhaltung** des Körpers (Becken, Rücken, Kopf), auf die die IK die Hände und Füsse setzt,
- **Übergänge**, die man nicht prozedural bauen will: Hochziehen auf eine Kante, Sprung zu einem Griff, Loslassen, Fallen.

Cairn macht es genauso: Laut seinem Creative Director wird die Figur mit IK-Rigs und prozeduraler Animation bewegt, ohne von Hand erstellte Kletter-Animationen ([Game Developer](https://gamedeveloper.com/design/cairn-s-manual-climbing-system-is-like-a-vertical-death-stranding-)).

---

## Was sich lohnt

Die Mixamo-Namen stammen aus Suchergebnissen und Listen, weil Mixamo ein Login braucht. Sicherheit: **hoch** = mehrere Quellen, **mittel** = 1–2 Quellen, **unbestätigt**.

| Zweck | Mixamo (Sicherheit) | Fab-Alternative |
|---|---|---|
| Grundpose Hängen | „Hanging Idle“ (hoch), „Braced Hang“-Varianten (mittel) | Action Adventure Ledge Climbing Pack |
| Hochziehen auf eine Kante | „Braced Hang To Crouch“ (hoch), „Freehang Climb“ (mittel–hoch), „Climbing To Top“ (mittel) | Game Animation Sample Project, Ultimate Traversal Anims |
| Sprung zum Griff | „Braced Hang Hop Up“ (hoch), „Jump To Hang“ (unbestätigt) | Action Adventure Ledge Pack, Jumping Animations Pack #01 |
| Loslassen, Fallen | „Freehang Drop“, „Braced Hang Drop“ (mittel), „Falling Idle“ (unbestätigt) | Game Animation Sample Project |
| Nur als Referenz für die Körperbewegung | „Climbing Up Wall“, „Climbing Down Wall“ (mittel) | – |
| Ins Seil fallen, im Gurt hängen, Haken einschlagen | **nichts gefunden** | **nichts gefunden** → selbst bauen: Pose plus Physik-Überblendung, Hammerschlag als Arm-Animation obendrauf |

„Freehang“ heisst: Füsse hängen frei. „Braced“ heisst: Füsse an der Wand.

**Fab:**
- **Game Animation Sample Project** von Epic: gratis, über 500 Animationen, darf auch einzeln verwendet und umgerechnet werden ([Epic Blog](https://www.unrealengine.com/blog/game-animation-sample), [Doku](https://dev.epicgames.com/documentation/en-us/unreal-engine/game-animation-sample-project-in-unreal-engine)). Ob eigene Kanten-Animationen dabei sind, ist nicht bestätigt.
- **Action Adventure Ledge Climbing Animation Pack:** kostenpflichtig, 94 Animationen, Bewertung nur 2.8/5 ([Listing](https://www.unrealengine.com/marketplace/en-US/product/action-adventure-ledge-climbing-animation-pack)).
- **[Ultimate Traversal Anims](https://www.fab.com/listings/0c2604d2-fdee-40a1-b5f7-f5d70d319643?lang=en)** und **[Ultimate Adventure Animation Pack](https://www.fab.com/listings/b7093101-59a5-4e1a-9c1b-d05a87b73665?lang=en)**: Preis nicht geprüft.

---

## Lizenzen

- **Mixamo:** laut Adobe-FAQ kostenlos für private und kommerzielle Projekte, auch Spiele. Nicht erlaubt: die Dateien einzeln weitergeben. **Mixamo-Dateien darum nicht in ein öffentliches Git-Repo hochladen.** ([Adobe FAQ](https://helpx.adobe.com/ca/creative-cloud/faq/mixamo-faq.html))
- **Fab Standard License:** kommerzielle Nutzung erlaubt, keine Weitergabe der Dateien. Für Hobby gilt die Stufe „Personal“ ([Fab-Doku](https://dev.epicgames.com/documentation/en-us/fab/licenses-and-pricing-in-fab)).

---

## So passt es zusammen (für die lokale Session)

1. **Schichten im Animation Blueprint:** Grundpose (Hanging Idle, je nach Körperneigung überblendet) → Atmen und Zittern obendrauf → **IK ganz zuletzt**, damit Hände und Füsse sicher auf den Griffen bleiben.
2. **IK an Armen und Beinen:** zuerst **Two Bone IK** pro Arm und Bein, Ziel ist der Griff aus dem C++-Klettermodus ([Doku](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-blueprint-two-bone-ik-in-unreal-engine)). Später **Full Body IK** im Control Rig, damit ein Arm das Becken mitzieht ([Doku](https://dev.epicgames.com/documentation/en-us/unreal-engine/control-rig-full-body-ik-in-unreal-engine)).
3. **Freier Griff mit Blick und Klick:** Die Hand fährt in etwa 0.2–0.4 s auf einem leichten Bogen zum Griff, zuerst kurz von der Wand weg, dann hin. Das Becken verlagert sich leicht mit. Danach suchen die Füsse nacheinander neue Tritte, nach demselben Prinzip.
4. **Motion Warping** für Hochziehen und Sprung: Die Animation wird so verbogen, dass sie genau am anvisierten Griff endet ([Doku](https://dev.epicgames.com/documentation/en-us/unreal-engine/motion-warping-in-unreal-engine)). Danach übernimmt wieder die IK.
5. **Mixamo auf das Unreal-Skelett:** mit dem IK Retargeter ([Doku](https://dev.epicgames.com/documentation/en-us/unreal-engine/ik-rig-animation-retargeting-in-unreal-engine)), seit UE 5.4 auch automatisch ([Tutorial](https://forums.unrealengine.com/t/community-tutorial-automatic-animation-retargeting-with-optimized-mixamo-characters-in-unreal-engine-5-4/2111974)). Fertige Rigs: [mixamo2unreal auf GitHub](https://github.com/arbitrarygames/mixamo2unreal). Achtung: Root Motion von Mixamo-Kletteranimationen kommt oft gedreht an.

---

## Download-Liste

**Jetzt (Schritt 1.4, Hände und Füsse an Griffen):**
- [ ] Game Animation Sample Project von Fab (gratis)
- [ ] Mixamo: „Hanging Idle“ und eine „Braced Hang“-Grundpose
- [ ] Mixamo: „Climbing Up Wall“, nur als Referenz für die Körperbewegung
- [ ] IK Retargeter Mixamo → Unreal (automatisch oder mixamo2unreal)

**Danach (Schritt 1.5, Hochziehen und Sprung):**
- [ ] Mixamo: „Braced Hang To Crouch“, „Freehang Climb“, „Climbing To Top“
- [ ] Mixamo: „Braced Hang Hop Up“, „Freehang Drop“
- [ ] Motion-Warping-Plugin in Unreal aktivieren
- [ ] Seil, Gurt und Haken: als eigene Posen einplanen

Bei Mixamo jeweils beide Varianten laden: „In Place“ und mit Bewegung.

Hinweis: Die Links stammen aus Suchergebnissen. Einige Seiten (Adobe, Fab, Epic-Doku) waren für die Recherche nicht direkt erreichbar. Lizenztexte vor einer Veröffentlichung selbst nachlesen.
