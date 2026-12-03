// VoiceLogic.h
// SEILSCHAFT: Voice-Chat und Walkie-Talkie (Schritt 14.4).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// In der Nähe hört man sich direkt, leiser mit der Distanz. Weiter weg nur über das Funkgerät,
// mit Rauschen. Nah und Funk gleichzeitig ist erlaubt (Entscheidung von Gian).
#pragma once

// ---- Einstellbare Werte (Startwerte) ----------------------------------------

constexpr float kDirectFullVolumeM = 5.0f;   // bis hierhin volle Lautstärke
constexpr float kDirectMaxRangeM = 30.0f;    // ab hier direkt nichts mehr hörbar
constexpr float kRadioRangeM = 800.0f;       // Funk-Reichweite auf Normal, mal FunkReichweite der Stufe
constexpr float kRadioNoiseStart = 0.6f;     // Rauschen beginnt ab 60 % der Reichweite
constexpr float kStormNoiseBonus = 0.3f;     // Sturm erhöht das Rauschen um so viel

// Lautstärke eines Funkspruchs innerhalb der Reichweite (die Stimme selbst wird nicht leiser,
// nur das Rauschen nimmt zu)
constexpr float kRadioVolume = 1.0f;

static_assert(kDirectFullVolumeM < kDirectMaxRangeM, "Direkt: volle Lautstärke muss vor der Maximal-Reichweite enden");
static_assert(kRadioNoiseStart >= 0.0f && kRadioNoiseStart < 1.0f, "Rauschen muss vor dem Ende der Reichweite beginnen");

// ---- Typen -----------------------------------------------------------------

struct VoiceResult {
    float directVolume;   // 0..1
    float radioVolume;    // 0..1 (0 = kein Funk)
    float radioNoise;     // 0..1 (nur sinnvoll, wenn radioVolume > 0; sonst immer 0)
};

// ---- Schnittstelle ---------------------------------------------------------

// Was hört der Zuhörer vom Sprecher in dieser Entfernung?
// Direkt: 1.0 bis kDirectFullVolumeM, dann linear bis 0 bei kDirectMaxRangeM.
// Funk: nur, wenn beide ein Funkgerät tragen und der Sprecher die Funk-Taste hält.
//   Reichweite = kRadioRangeM * radioRangeMultiplier. Genau am Ende der Reichweite: kein Funk mehr.
//   Rauschen: 0 bis kRadioNoiseStart der Reichweite, dann linear bis 1.0 am Ende. Sturm: +kStormNoiseBonus,
//   höchstens 1.0.
// Negative Entfernung zählt als 0. NaN als Entfernung ergibt Stille.
VoiceResult EvaluateVoice(float distanceM,
                          bool speakerHasRadio, bool listenerHasRadio, bool radioKeyHeld,
                          bool storm, float radioRangeMultiplier /* aus DT_Schwierigkeit */);
