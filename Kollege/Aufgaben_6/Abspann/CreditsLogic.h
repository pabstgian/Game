// CreditsLogic.h
// SEILSCHAFT: Abspann-Ablauf (Schritt 12.5). Die eigene Figur steht oben, die Kamera zieht weg, "Expedition
// abgeschlossen" erscheint, dann laufen die Fotos vom Aufstieg (automatische und eigene, gemischt nach Zeit), zum
// Schluss das neue Funksignal ABSPANN_01. Diese Datei baut daraus die Liste der Schritte mit ihren Dauern.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Die automatischen Fotos wählt SelectPhotos aus Kollege/Aufgaben_5/Fotos/PhotoLogic.h aus (höchstens 24). Das Spiel
// gibt hier nur das Ergebnis hinein, BuildCredits wählt selbst keine automatischen Fotos aus.
// Die id der automatischen Fotos (CreditsPhoto::id) vergibt das Spiel, z.B. den Index des Bildes beim Aufnehmen:
// PhotoEvent aus Übergabe 5 hat kein id-Feld, und über Typ und Zeit ist ein Foto nicht eindeutig.
#pragma once

#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 6) ---------------------------

// Typ eines Schritts (Text in CreditsStep::type)
constexpr const char* kCreditsStepZoom = "Zoom";     // Kamera zieht von der eigenen Figur weg
constexpr const char* kCreditsStepTitle = "Title";   // "Expedition abgeschlossen"
constexpr const char* kCreditsStepPhoto = "Photo";   // ein Foto (automatisch oder eigenes)
constexpr const char* kCreditsStepRadio = "Radio";   // neues Funksignal vom anderen Berg

// Dauer pro Schritt in Sekunden
constexpr float kCreditsZoomDurationS = 20.0f;
constexpr float kCreditsTitleDurationS = 5.0f;
constexpr float kCreditsPhotoDurationS = 3.0f;       // pro Foto
constexpr float kCreditsRadioDurationS = 10.0f;

// Text-Keys aus Vorbereitung/Texte/Strings_DE.csv. ABSPANN_TITEL legt Gian später an, ABSPANN_01 gibt es schon.
constexpr const char* kCreditsTitleKey = "ABSPANN_TITEL";
constexpr const char* kCreditsRadioKey = "ABSPANN_01";

constexpr int kMaxOwnCreditsPhotos = 30;             // eigene Fotos (Kamera-Item) im Abspann, bei mehr: die letzten 30

// Rückgabe von CreditsStepAt, wenn gerade kein Schritt läuft (Abspann vorbei, leer, Zeit NaN)
constexpr int kNoCreditsStep = -1;

static_assert(kCreditsZoomDurationS > 0.0f && kCreditsTitleDurationS > 0.0f && kCreditsPhotoDurationS > 0.0f &&
                  kCreditsRadioDurationS > 0.0f,
              "Abspann: jeder Schritt muss eine positive Dauer haben");
static_assert(kMaxOwnCreditsPhotos > 0, "Abspann: mindestens ein eigenes Foto muss Platz haben");
static_assert(kNoCreditsStep < 0, "Abspann: kNoCreditsStep darf kein gültiger Index sein");

// ---- Typen -----------------------------------------------------------------

// Ein Foto für den Abspann.
//   time: Sekunden seit Beginn des Aufstiegs (wie PhotoEvent::time aus PhotoLogic.h); bestimmt die Reihenfolge
//   own:  eigenes Foto (Kamera-Item) oder automatisches. Wird von BuildCredits NICHT gelesen: massgeblich ist, in
//         welcher Liste das Foto übergeben wird (siehe BuildCredits). Nur zur Information für das Spiel.
//   id:   womit das Spiel das Bild wiederfindet (z.B. Dateiname oder Index); wird unverändert übernommen
// Die Standardwerte (0, false) sind nur da, damit ein leer angelegtes Foto keinen unbestimmten Wert hat.
struct CreditsPhoto {
    float time = 0.0f;
    bool own = false;
    std::string id;
};

// Ein Schritt im Abspann.
//   type:     kCreditsStepZoom, kCreditsStepTitle, kCreditsStepPhoto oder kCreditsStepRadio
//   duration: Sekunden
//   key:      Zoom: leer; Title: kCreditsTitleKey; Photo: id des Fotos; Radio: kCreditsRadioKey
//   own:      nur bei Photo: true, wenn das Foto aus der Liste der eigenen Fotos kommt (sonst immer false).
//             Damit findet das Spiel das Bild im richtigen Speicher, auch wenn eine id in beiden Listen vorkommt.
struct CreditsStep {
    std::string type;
    float duration = 0.0f;
    std::string key;
    bool own = false;
};

// ---- Schnittstelle ---------------------------------------------------------

// Baut den ganzen Abspann. Reihenfolge immer: Zoom (20 s), Title (5 s), alle Fotos (je 3 s), Radio (10 s).
// Ohne Fotos also Zoom, Title, Radio = 35 s. Ein Foto-Schritt hat type kCreditsStepPhoto, Dauer 3 s, key = id.
//
// Welche Fotos:
//  - autoPhotos: alle (die Auswahl hat schon SelectPhotos gemacht), auch mehr als 24.
//  - ownPhotos: höchstens kMaxOwnCreditsPhotos (30). Bei mehr die 30 mit der spätesten Zeit, nicht die letzten 30
//    der Liste. Bei genau gleicher Zeit gilt das weiter hinten in der Liste als später.
//  - In beiden Listen fallen Fotos mit NaN- oder unendlicher Zeit weg (vor der Begrenzung auf 30, sie zählen also
//    nicht mit). Negative Zeiten sind normale Zeiten und bleiben.
//  - Ob ein Foto eigenes oder automatisches ist, entscheidet nur die Liste, nicht das Feld own der Eingabe: ein Foto
//    aus ownPhotos ist immer eigenes (Schritt own = true), eines aus autoPhotos immer automatisches (own = false).
//  - id wird unverändert übernommen, auch leer. Doppelte Fotos (gleiche id, auch zwischen den Listen) bleiben alle
//    drin, jedes gibt einen eigenen Schritt.
//
// Reihenfolge der Fotos: gemischt und nach Zeit aufsteigend. Bei genau gleicher Zeit zuerst die automatischen, dann
// die eigenen, innerhalb einer Liste in der Reihenfolge der Eingabe (0.0 und -0.0 sind gleich).
// Leere Listen sind erlaubt.
std::vector<CreditsStep> BuildCredits(const std::vector<CreditsPhoto>& autoPhotos,
                                      const std::vector<CreditsPhoto>& ownPhotos);

// Gesamtdauer in Sekunden: Summe aller Dauern, in der Reihenfolge der Liste. Kaputte Dauern zählen als 0: negativ,
// NaN und ±unendlich (Annahme für +unendlich: sonst würde der Abspann nie enden). Leere Liste: 0.
// Beispiel: 24 automatische und 10 eigene Fotos: 20 + 5 + 34 × 3 + 10 = 137 s.
float TotalDuration(const std::vector<CreditsStep>& steps);

// Welcher Schritt läuft elapsedS Sekunden nach Beginn des Abspanns? Index in steps.
// Schritt i läuft von seinem Start (inklusiv) bis Start + Dauer (exklusiv); der Start ist die Summe der Dauern davor,
// gerechnet wie TotalDuration. Beispiel BuildCredits ohne Fotos: 0 bis unter 20 s → 0 (Zoom), 20 bis unter 25 s → 1
// (Title), 25 bis unter 35 s → 2 (Radio), ab 35 s → kNoCreditsStep.
// Schritte mit Dauer 0 oder kaputter Dauer (negativ, NaN, +unendlich, -unendlich) zählen wie in TotalDuration als 0
// und werden nie geliefert; der nächste Schritt beginnt zur selben Zeit. Auch ein Schritt mit +unendlich wird also
// übersprungen und hält den Abspann nicht für immer an. Beispiel Dauern 20, 0, NaN, +unendlich, -unendlich, -5, 5:
// 0 bis unter 20 s → 0, 20 bis unter 25 s → 6, ab 25 s → kNoCreditsStep (TotalDuration 25 s).
// Negative Zeit (auch -unendlich) zählt als 0. Zeit >= TotalDuration(steps), +unendlich, NaN oder leere Liste:
// kNoCreditsStep (-1). Indizes über dem grössten int werden nie geliefert (so viele Schritte gibt es nicht).
int CreditsStepAt(const std::vector<CreditsStep>& steps, float elapsedS);
