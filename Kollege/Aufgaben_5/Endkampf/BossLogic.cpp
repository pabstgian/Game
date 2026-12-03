// BossLogic.cpp
// Umsetzung des Endkampfs. Beschreibung siehe BossLogic.h.
#include "BossLogic.h"

#include <algorithm>
#include <cmath>

namespace
{
    // Negative Werte und NaN zählen als 0
    float NonNegative(float value)
    {
        return value > 0.0f ? value : 0.0f;
    }

    // Timer herunterzählen. Ein Rest unter kBossTimerTolerance (Rundung) zählt als abgelaufen.
    float CountDown(float timer, float step)
    {
        const float left = timer - step;
        return left > kBossTimerTolerance ? left : 0.0f;
    }

    int ClampStage(int stage)
    {
        return std::clamp(stage, kBossFirstStage, kBossLastStage);
    }

    // Er kommt zu sich und sagt die nächste Voiceline. leftover: Zeit, die in diesem Tick schon vergangen ist.
    BossState StartLucidMoment(BossState s, float leftover)
    {
        if (s.voicelinesUsed >= kVoicelineCount)
        {
            s.lucidFor = 0.0f; // keine Voiceline mehr übrig
            return s;
        }
        ++s.voicelinesUsed;
        s.lucidFor = CountDown(kBossLucidTimeS, leftover);
        return s;
    }

    BossState Flee(BossState s)
    {
        s.fled = true;
        s.pinnedFor = 0.0f;
        s.invulnerableFor = 0.0f;
        return s;
    }

    // base × factor, kaufmännisch gerundet, mindestens 1. Negativer Faktor und NaN zählen als 0.
    int ScaledHits(int base, float factor)
    {
        const float hits = static_cast<float>(base) * NonNegative(factor);
        return std::max(1, static_cast<int>(std::floor(hits + 0.5f)));
    }

    // Stufe 5: nach 30 s die fünfte Voiceline, falls sie noch nicht kam und er gerade frei ist
    BossState CheckLastVoiceline(BossState s)
    {
        if (s.stage < kBossLastStage || s.voicelinesUsed >= kVoicelineCount || s.invulnerableFor > 0.0f ||
            s.lucidFor > 0.0f || s.timeInStage + kBossTimerTolerance < kBossLastVoicelineAtS)
        {
            return s;
        }
        return StartLucidMoment(s, NonNegative(s.timeInStage - kBossLastVoicelineAtS));
    }
}

int BossHitsPerStage(const PlayerCountRow& players)
{
    return ScaledHits(kBossBaseHitsPerStage, players.enemyHealth);
}

int BossHitsPerStage(const PlayerCountRow& players, const DifficultyRow& difficulty)
{
    return ScaledHits(kBossBaseHitsPerStage, NonNegative(players.enemyHealth) * NonNegative(difficulty.enemyHealth));
}

int BossFleeHits(const PlayerCountRow& players, const DifficultyRow& difficulty)
{
    return ScaledHits(kBossFleeMinHits, NonNegative(players.enemyHealth) * NonNegative(difficulty.enemyHealth));
}

BossState BossOnHit(BossState s, int hitsPerStage, int fleeHits)
{
    if (s.fled || s.invulnerableFor > 0.0f)
    {
        return s;
    }
    s.stage = ClampStage(s.stage);
    s.hitsInStage += s.pinnedFor > 0.0f ? kBossPinnedHitValue : 1;

    if (s.stage < kBossLastStage)
    {
        if (s.hitsInStage >= std::max(hitsPerStage, 1))
        {
            ++s.stage;
            s.hitsInStage = 0;
            s.timeInStage = 0.0f;
            s.invulnerableFor = kBossInvulnerableTimeS;
            s.lucidFor = 0.0f;
            s.pinnedFor = 0.0f;
        }
        return s;
    }
    return BossShouldFlee(s, fleeHits) ? Flee(s) : s;
}

BossState BossTick(BossState s, float dt, int fleeHits)
{
    const float step = NonNegative(dt);
    s.lucidFor = CountDown(s.lucidFor, step);
    if (s.fled)
    {
        return s;
    }
    s.stage = ClampStage(s.stage);
    s.timeInStage += step;
    s.pinnedFor = CountDown(s.pinnedFor, step);

    if (s.invulnerableFor > 0.0f)
    {
        const float leftover = step - s.invulnerableFor;
        s.invulnerableFor = CountDown(s.invulnerableFor, step);
        if (s.invulnerableFor <= 0.0f)
        {
            s = StartLucidMoment(s, NonNegative(leftover));
        }
    }
    s = CheckLastVoiceline(s);
    return BossShouldFlee(s, fleeHits) ? Flee(s) : s;
}

BossState BossPinned(BossState s)
{
    if (!s.fled)
    {
        s.pinnedFor = kBossPinnedTimeS;
    }
    return s;
}

bool BossShouldFlee(const BossState& s, int fleeHits)
{
    return !s.fled && s.stage >= kBossLastStage && s.timeInStage + kBossTimerTolerance >= kBossFleeMinTimeS &&
           s.hitsInStage >= std::max(fleeHits, 1);
}

std::vector<BossAttack> AvailableAttacks(int stage)
{
    // Stufe, ab der ein Angriff dazukommt (Stufe 5 bringt keinen neuen, nur kürzere Abklingzeiten)
    struct Unlock {
        BossAttack attack;
        int fromStage;
    };
    constexpr Unlock kUnlocks[] = {{BossAttack::RemovePitons, 1},    {BossAttack::FakeRadioVoices, 1},
                                   {BossAttack::AttackRope, 2},      {BossAttack::SummonCreatures, 3},
                                   {BossAttack::AvalancheQuake, 4}};
    const int current = ClampStage(stage);
    std::vector<BossAttack> attacks;
    for (const Unlock& unlock : kUnlocks)
    {
        if (current >= unlock.fromStage)
        {
            attacks.push_back(unlock.attack);
        }
    }
    return attacks;
}

bool BossCanAttack(const BossState& s)
{
    return !s.fled && s.invulnerableFor <= 0.0f && s.lucidFor <= 0.0f && s.pinnedFor <= 0.0f;
}

float BossScale(int stage)
{
    return kBossScale[ClampStage(stage) - kBossFirstStage];
}

float AttackCooldownFactor(int stage)
{
    return ClampStage(stage) >= kBossLastStage ? kBossLastStageCooldownFactor : 1.0f;
}

std::string CurrentVoicelineKey(const BossState& s)
{
    return s.lucidFor > 0.0f ? VoicelineKey(s.voicelinesUsed) : std::string();
}

std::string VoicelineKey(int number)
{
    if (number < 1 || number > kVoicelineCount)
    {
        return std::string();
    }
    const std::string digits = std::to_string(number);
    return kVoicelinePrefix + (number < 10 ? "0" + digits : digits);
}
