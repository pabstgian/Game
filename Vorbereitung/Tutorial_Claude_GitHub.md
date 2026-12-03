# Tutorial: Claude programmiert auf GitHub (mit dem Console-Guthaben)

So läuft es danach: Du schreibst auf GitHub ein Issue mit `@claude` und einem Auftrag. Claude baut die Logik auf einem eigenen Branch, lässt die Tests laufen und meldet sich im Issue. Du schaust es an und mergst. Deine lokale Session holt es mit `git pull`.

Bereits erledigt (im Repo):
- `.github/workflows/claude.yml`: startet Claude, sobald `@claude` in einem Issue oder Kommentar steht
- `CLAUDE.md`: die Regeln, an die sich Claude auf GitHub hält

---

## Schritt 1: API-Schlüssel und Limit in der Claude Console

1. Öffne **platform.claude.com** und melde dich an.
2. **Limit setzen:** Settings → Limits → Monatslimit, zum Beispiel **40 Dollar** für den ersten Test. Dann kann nichts ausser Kontrolle geraten.
3. **Schlüssel erstellen:** API Keys → Create Key, Name zum Beispiel `github-seilschaft`. Kopier den Schlüssel. Er wird nur einmal angezeigt.

## Schritt 2: Claude-App auf GitHub installieren

1. Öffne **github.com/apps/claude** und klick auf **Install**.
2. Wähle **Only select repositories** und dann **pabstgian/Game**.
3. Bestätigen.

## Schritt 3: Schlüssel als Secret eintragen

1. Öffne **github.com/pabstgian/Game**, dann **Settings**.
2. Links: **Secrets and variables → Actions**.
3. **New repository secret**:
   - Name: `ANTHROPIC_API_KEY`
   - Secret: den Schlüssel aus Schritt 1 einfügen
4. **Add secret**.

Der Schlüssel steht damit nur verschlüsselt auf GitHub, nicht im Code.

## Schritt 4: Actions erlauben

1. Im Repo: **Settings → Actions → General**.
2. Unter **Actions permissions**: „Allow all actions and reusable workflows“ (meist schon so).
3. Ganz unten unter **Workflow permissions**:
   - **Read and write permissions** wählen
   - Häkchen bei **Allow GitHub Actions to create and approve pull requests**
4. **Save**.

## Schritt 5: Auftrag geben

1. Im Repo auf **Issues → New issue**.
2. Titel und Text aus `Vorbereitung/Auftrag_Claude_GitHub_1.md` einfügen. Im Text muss **@claude** stehen.
3. **Submit new issue**.
4. Unter dem Reiter **Actions** siehst du den Lauf. Claude schreibt im Issue einen Kommentar und aktualisiert ihn, während er arbeitet.

Ein grosser Auftrag kann 30 bis 90 Minuten dauern. Du musst nicht dabei bleiben.

## Schritt 6: Ergebnis übernehmen

1. Wenn Claude fertig ist, steht im Issue-Kommentar ein Link zum neuen Branch und meist ein Link **Create PR**.
2. Klick darauf und erstelle den Pull Request nach `ccr-6b5cba73-4t0icb`.
3. Schau dir die `Rueckmeldung.md` und die Änderungen an. Du kannst auch mir hier den Branch-Namen schicken, dann prüfe ich die Tests wie bisher.
4. Wenn alles passt: **Merge pull request**.
5. Deine lokale Session holt den Stand mit `git pull`.

**Nachbessern:** Schreib im Issue oder im Pull Request einen Kommentar mit `@claude` und was geändert werden soll. Claude arbeitet dann auf demselben Branch weiter.

## Schritt 7: Kosten prüfen

- In der Console unter **Usage** siehst du, was der Lauf gekostet hat.
- In `.github/workflows/claude.yml` begrenzt `--max-turns 120` die Länge eines Laufs. Für kleine Aufträge kannst du das senken, zum Beispiel auf 40.

---

## Wenn etwas nicht klappt

| Problem | Lösung |
|---|---|
| Unter Actions passiert nichts | Steht **@claude** im Issue? Ist die App installiert (Schritt 2)? |
| Lauf bricht mit Fehler zum Schlüssel ab | Secret-Name genau `ANTHROPIC_API_KEY`? Guthaben vorhanden? |
| Claude kann nicht pushen | Schritt 4: „Read and write permissions“ |
| Claude darf die Tests nicht starten | In `claude.yml` die Zeile `--allowedTools` prüfen, den Fehler aus dem Log mir oder der lokalen Session schicken |
| Lauf bricht nach vielen Runden ab | `--max-turns` erreicht. Im Issue `@claude mach weiter` schreiben, oder den Auftrag kleiner machen |

Die Einstellung `--allowedTools "Bash(sh:*),Bash(g++:*)"` ist aus der offiziellen Anleitung abgeleitet, aber noch nicht getestet. Beim ersten Lauf im Log nachsehen, ob die Tests laufen durften.
