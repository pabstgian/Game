// PhotoLogic.cpp
// Umsetzung der automatischen Fotos. Beschreibung siehe PhotoLogic.h.
#include "PhotoLogic.h"

#include <algorithm>
#include <cmath>
#include <map>

int PhotoScore(const std::string& type)
{
    for (const PhotoScoreEntry& entry : kPhotoScores)
    {
        if (type == entry.type)
        {
            return entry.score;
        }
    }
    return 0;
}

PhotoEvent MakePhotoEvent(const std::string& type, float time)
{
    return PhotoEvent{type, time, PhotoScore(type)};
}

bool IsLastSecondRescue(float staminaLeft)
{
    return staminaLeft < kLastSecondStamina; // NaN: false
}

std::vector<PhotoEvent> SelectPhotos(const std::vector<PhotoEvent>& events, int maxCount)
{
    std::vector<PhotoEvent> selected;
    if (maxCount <= 0)
    {
        return selected;
    }

    // Kandidaten: nach Zeit, dann stabil nach Punkten absteigend (gleiche Punkte: das frühere zuerst)
    std::vector<PhotoEvent> candidates;
    candidates.reserve(events.size());
    for (const PhotoEvent& event : events)
    {
        if (std::isfinite(event.time))
        {
            candidates.push_back(event);
        }
    }
    std::stable_sort(candidates.begin(), candidates.end(),
                     [](const PhotoEvent& a, const PhotoEvent& b) { return a.time < b.time; });
    std::stable_sort(candidates.begin(), candidates.end(),
                     [](const PhotoEvent& a, const PhotoEvent& b) { return a.score > b.score; });

    std::map<std::string, int> perType;
    for (const PhotoEvent& candidate : candidates)
    {
        if (static_cast<int>(selected.size()) >= maxCount)
        {
            break;
        }
        const int typeLimit = candidate.type == kPhotoCampReached ? kMaxCampPhotos : kMaxPhotosPerType;
        if (perType[candidate.type] >= typeLimit)
        {
            continue;
        }
        if (candidate.score < kAlwaysKeepScore)
        {
            const bool tooClose = std::any_of(selected.begin(), selected.end(), [&](const PhotoEvent& chosen) {
                return std::fabs(chosen.time - candidate.time) < kMinPhotoSpacingS;
            });
            if (tooClose)
            {
                continue;
            }
        }
        selected.push_back(candidate);
        ++perType[candidate.type];
    }

    std::stable_sort(selected.begin(), selected.end(),
                     [](const PhotoEvent& a, const PhotoEvent& b) { return a.time < b.time; });
    return selected;
}
