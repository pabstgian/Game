// RadioDirectorLogic.cpp
// Umsetzung der Funk-Regie. Beschreibung siehe RadioDirectorLogic.h.
#include "RadioDirectorLogic.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace
{
    // Nummer am Ende eines Keys der Form prefix + Ziffern. false, wenn der Key nicht so aussieht.
    bool NumberedKey(const std::string& key, const std::string& prefix, int& number)
    {
        if (key.size() <= prefix.size() || key.compare(0, prefix.size(), prefix) != 0)
        {
            return false;
        }
        const std::string rest = key.substr(prefix.size());
        constexpr std::size_t kMaxDigits = 6; // genug für jede Nummer, kein int-Überlauf
        if (rest.size() > kMaxDigits || !std::all_of(rest.begin(), rest.end(), [](char ch) { return ch >= '0' && ch <= '9'; }))
        {
            return false;
        }
        number = std::stoi(rest);
        return true;
    }

    // Alle Keys mit diesem Präfix und einer Nummer, nach Nummer sortiert (bei gleicher Nummer: Reihenfolge in allKeys)
    std::vector<std::string> NumberedKeys(const std::vector<std::string>& allKeys, const std::string& prefix)
    {
        std::vector<std::pair<int, std::string>> found;
        for (const std::string& key : allKeys)
        {
            int number = 0;
            if (NumberedKey(key, prefix, number))
            {
                found.emplace_back(number, key);
            }
        }
        std::stable_sort(found.begin(), found.end(),
                         [](const auto& a, const auto& b) { return a.first < b.first; });
        std::vector<std::string> keys;
        keys.reserve(found.size());
        for (const auto& entry : found)
        {
            keys.push_back(entry.second);
        }
        return keys;
    }

    int ClampStage(int stage)
    {
        return std::clamp(stage, kFunkFirstStage, kFunkLastStage);
    }

    std::string TwoDigits(int number)
    {
        const std::string digits = std::to_string(number);
        return number < 10 ? "0" + digits : digits;
    }
}

int FunkStage(float altitudeM)
{
    int stage = kFunkFirstStage;
    for (float from : kFunkStageFromM)
    {
        if (altitudeM >= from) // NaN: nie
        {
            ++stage;
        }
    }
    return stage;
}

std::string NextTriggeredLine(int stage, const std::set<std::string>& played, const std::vector<std::string>& allKeys)
{
    const std::string prefix = kTriggeredKeyPrefix + std::to_string(ClampStage(stage)) + "_";
    for (const std::string& key : NumberedKeys(allKeys, prefix))
    {
        if (played.count(key) == 0)
        {
            return key;
        }
    }
    return std::string();
}

std::string CampLine(int camp, const std::set<std::string>& played, const std::vector<std::string>& allKeys)
{
    if (camp < kFunkFirstCamp || camp > kFunkLastCamp)
    {
        return std::string();
    }
    const std::string key = kCampKeyPrefix + TwoDigits(camp);
    if (played.count(key) > 0)
    {
        return std::string();
    }
    if (!allKeys.empty() && std::find(allKeys.begin(), allKeys.end(), key) == allKeys.end())
    {
        return std::string();
    }
    return key;
}

float RandomFunkChance(float checkIntervalS)
{
    if (!(checkIntervalS > 0.0f))
    {
        return 0.0f;
    }
    const double checks = static_cast<double>(checkIntervalS) / static_cast<double>(kRandomFunkIntervalS);
    return static_cast<float>(1.0 - std::pow(1.0 - static_cast<double>(kRandomFunkChance), checks));
}

bool RandomFunkDue(float secondsSinceLastFunk, float random01, float checkIntervalS)
{
    if (!(secondsSinceLastFunk >= kRandomFunkMinPauseS))
    {
        return false;
    }
    return random01 < RandomFunkChance(checkIntervalS); // NaN: false
}

std::string RandomZone(int stage)
{
    const int clamped = ClampStage(stage);
    if (clamped <= 2)
    {
        return kZoneLow;
    }
    return clamped == 3 ? kZoneMiddle : kZoneHigh;
}

std::string RandomLine(int stage, const std::string& lastKey, const std::vector<std::string>& allKeys, float random01)
{
    std::vector<std::string> candidates = NumberedKeys(allKeys, kRandomKeyPrefix + RandomZone(stage) + "_");
    candidates.erase(std::remove(candidates.begin(), candidates.end(), lastKey), candidates.end());
    if (candidates.empty())
    {
        return std::string();
    }
    float r = random01 > 0.0f ? random01 : 0.0f; // NaN zählt als 0
    r = std::min(r, 1.0f);
    const std::size_t count = candidates.size();
    const std::size_t index = std::min(static_cast<std::size_t>(std::floor(static_cast<double>(r) * static_cast<double>(count))),
                                       count - 1);
    return candidates[index];
}
