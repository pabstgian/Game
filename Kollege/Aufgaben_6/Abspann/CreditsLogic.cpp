// CreditsLogic.cpp
// Umsetzung des Abspann-Ablaufs. Beschreibung siehe CreditsLogic.h.
#include "CreditsLogic.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>

namespace
{
    // Foto mit der Liste, aus der es kommt (massgeblich statt CreditsPhoto::own)
    struct SourcedPhoto {
        CreditsPhoto photo;
        bool own;
    };

    bool EarlierTime(const SourcedPhoto& a, const SourcedPhoto& b)
    {
        return a.photo.time < b.photo.time;
    }

    // Fotos mit endlicher Zeit, in der Reihenfolge der Eingabe
    std::vector<SourcedPhoto> FinitePhotos(const std::vector<CreditsPhoto>& photos, bool own)
    {
        std::vector<SourcedPhoto> result;
        result.reserve(photos.size());
        for (const CreditsPhoto& photo : photos)
        {
            if (std::isfinite(photo.time))
            {
                result.push_back(SourcedPhoto{photo, own});
            }
        }
        return result;
    }

    // Dauer, wie sie zählt: negativ, NaN und ±unendlich werden 0
    float UsableDuration(float durationS)
    {
        return std::isfinite(durationS) && durationS > 0.0f ? durationS : 0.0f;
    }

    CreditsStep MakeStep(const char* type, float durationS, const std::string& key, bool own = false)
    {
        return CreditsStep{type, durationS, key, own};
    }
}

std::vector<CreditsStep> BuildCredits(const std::vector<CreditsPhoto>& autoPhotos,
                                      const std::vector<CreditsPhoto>& ownPhotos)
{
    // Eigene Fotos: nach Zeit (stabil, gleiche Zeit bleibt in Eingabereihenfolge), dann die spätesten 30 behalten
    std::vector<SourcedPhoto> own = FinitePhotos(ownPhotos, true);
    std::stable_sort(own.begin(), own.end(), EarlierTime);
    const std::size_t maxOwn = static_cast<std::size_t>(kMaxOwnCreditsPhotos);
    if (own.size() > maxOwn)
    {
        own.erase(own.begin(), own.end() - static_cast<std::ptrdiff_t>(maxOwn));
    }

    // Automatische zuerst, dann eigene: das stabile Sortieren nach Zeit lässt bei Gleichstand die automatischen vorne
    std::vector<SourcedPhoto> photos = FinitePhotos(autoPhotos, false);
    photos.insert(photos.end(), own.begin(), own.end());
    std::stable_sort(photos.begin(), photos.end(), EarlierTime);

    std::vector<CreditsStep> steps;
    steps.push_back(MakeStep(kCreditsStepZoom, kCreditsZoomDurationS, std::string()));
    steps.push_back(MakeStep(kCreditsStepTitle, kCreditsTitleDurationS, kCreditsTitleKey));
    for (const SourcedPhoto& sourced : photos)
    {
        steps.push_back(MakeStep(kCreditsStepPhoto, kCreditsPhotoDurationS, sourced.photo.id, sourced.own));
    }
    steps.push_back(MakeStep(kCreditsStepRadio, kCreditsRadioDurationS, kCreditsRadioKey));
    return steps;
}

float TotalDuration(const std::vector<CreditsStep>& steps)
{
    float total = 0.0f;
    for (const CreditsStep& step : steps)
    {
        total += UsableDuration(step.duration);
    }
    return total;
}

int CreditsStepAt(const std::vector<CreditsStep>& steps, float elapsedS)
{
    if (std::isnan(elapsedS))
    {
        return kNoCreditsStep;
    }
    const float elapsed = elapsedS > 0.0f ? elapsedS : 0.0f; // negativ und -unendlich zählen als 0
    const std::size_t maxIndex = static_cast<std::size_t>(std::numeric_limits<int>::max());
    float end = 0.0f;
    for (std::size_t i = 0; i < steps.size() && i <= maxIndex; ++i)
    {
        end += UsableDuration(steps[i].duration); // gleich gerechnet wie TotalDuration
        if (elapsed < end)
        {
            return static_cast<int>(i);
        }
    }
    return kNoCreditsStep;
}
