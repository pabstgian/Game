// PhotoLogic.h
// SEILSCHAFT: Automatische Fotos (Schritt 8.10). Das Spiel macht unterwegs selbst Fotos von wichtigen und lustigen
// Momenten. Am Ende werden die besten ausgewählt und laufen im Abspann zusammen mit den eigenen Fotos (Kamera-Item).
// Eigene Fotos zählen hier nicht mit und bleiben immer.
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
#pragma once

#include <string>
#include <vector>

// ---- Einstellbare Werte (Startwerte, Übergabe 5) ---------------------------

constexpr int kMaxAutoPhotos = 24;           // pro Aufstieg
constexpr int kMaxPhotosPerType = 3;         // höchstens 3 vom gleichen Ereignis (ausser Lager)
constexpr int kMaxCampPhotos = 4;            // Lager-Fotos: jedes Lager (1 bis 4) einmal (Entscheid nach Übergabe 5)
constexpr float kMinPhotoSpacingS = 30.0f;   // Mindestabstand zwischen zwei Fotos ...
constexpr int kAlwaysKeepScore = 90;         // ... ausser das Foto hat 90 Punkte oder mehr
constexpr float kLastSecondStamina = 10.0f;  // Rettung in letzter Sekunde: mit unter 10 Ausdauer gehalten

// Ereignisse (Typ = Text, den das Spiel in PhotoEvent::type schreibt) und ihre Punkte
constexpr const char* kPhotoRopeCut = "SeilGekappt";
constexpr const char* kPhotoSummit = "GipfelErreicht";
constexpr const char* kPhotoLastSecondRescue = "RettungLetzteSekunde";
constexpr const char* kPhotoCloudBreak = "Wolkendurchbruch";
constexpr const char* kPhotoDiverGrab = "SturzfliegerPackt";
constexpr const char* kPhotoSunrise = "Sonnenaufgang";
constexpr const char* kPhotoItemLost = "ItemFaelltInTiefe";
constexpr const char* kPhotoCrawlerPush = "FelskrabblerStoesst";
constexpr const char* kPhotoCampReached = "LagerErreicht";

struct PhotoScoreEntry {
    const char* type;
    int score;
};

constexpr PhotoScoreEntry kPhotoScores[] = {
    {kPhotoRopeCut, 100},      {kPhotoSummit, 100},  {kPhotoLastSecondRescue, 95},
    {kPhotoCloudBreak, 85},    {kPhotoDiverGrab, 80}, {kPhotoSunrise, 70},
    {kPhotoItemLost, 60},      {kPhotoCrawlerPush, 50}, {kPhotoCampReached, 40},
};

// ---- Typen -----------------------------------------------------------------

struct PhotoEvent {
    std::string type;   // z.B. kPhotoSummit
    float time;         // Sekunden seit Beginn des Aufstiegs
    int score;          // Punkte, meist PhotoScore(type)
};

// ---- Schnittstelle ---------------------------------------------------------

// Punkte eines Ereignisses aus kPhotoScores. Unbekannter Typ: 0.
int PhotoScore(const std::string& type);

// Ereignis mit den Punkten aus kPhotoScores
PhotoEvent MakePhotoEvent(const std::string& type, float time);

// Zählt ein Festkrallen als Rettung in letzter Sekunde? Gehalten mit unter 10 Ausdauer (staminaLeft < 10).
bool IsLastSecondRescue(float staminaLeft);

// Auswahl für den Abspann: höchstens maxCount Fotos, die mit den meisten Punkten (bei gleichen Punkten das frühere).
// Höchstens 3 vom gleichen Typ, Lager-Fotos (kPhotoCampReached) bis zu 4: das Spiel meldet jedes Lager einmal. Ein Foto unter 90 Punkten braucht mindestens 30 s Abstand zu allen schon gewählten
// Fotos, eines mit 90 oder mehr nicht. Ergebnis nach Zeit sortiert. Ereignisse mit NaN oder unendlicher Zeit fallen weg.
// maxCount <= 0: leer.
std::vector<PhotoEvent> SelectPhotos(const std::vector<PhotoEvent>& events, int maxCount = kMaxAutoPhotos);
