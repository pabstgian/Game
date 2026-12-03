// VoiceLogic.cpp
// Umsetzung von Voice-Chat und Walkie-Talkie. Beschreibung siehe VoiceLogic.h.
#include "VoiceLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Lautstärke der direkten Stimme: voll, dann linear leiser
    float DirectVolume(float distance)
    {
        if (distance <= kDirectFullVolumeM)
        {
            return 1.0f;
        }
        if (distance >= kDirectMaxRangeM)
        {
            return 0.0f;
        }
        return (kDirectMaxRangeM - distance) / (kDirectMaxRangeM - kDirectFullVolumeM);
    }

    // Rauschen innerhalb der Reichweite (ohne Sturm)
    float RangeNoise(float distance, float range)
    {
        const float noiseStartM = range * kRadioNoiseStart;
        if (distance <= noiseStartM)
        {
            return 0.0f;
        }
        return std::min((distance - noiseStartM) / (range - noiseStartM), 1.0f);
    }
}

VoiceResult EvaluateVoice(float distanceM,
                          bool speakerHasRadio, bool listenerHasRadio, bool radioKeyHeld,
                          bool storm, float radioRangeMultiplier)
{
    VoiceResult result{0.0f, 0.0f, 0.0f};
    if (std::isnan(distanceM))
    {
        return result;
    }
    const float distance = std::max(distanceM, 0.0f);

    result.directVolume = DirectVolume(distance);

    const bool radioOn = speakerHasRadio && listenerHasRadio && radioKeyHeld;
    const float range = kRadioRangeM * std::max(radioRangeMultiplier, 0.0f);
    if (radioOn && distance < range)
    {
        result.radioVolume = kRadioVolume;
        const float noise = RangeNoise(distance, range) + (storm ? kStormNoiseBonus : 0.0f);
        result.radioNoise = std::min(noise, 1.0f);
    }
    return result;
}
