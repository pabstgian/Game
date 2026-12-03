// CampLogic.cpp
// Umsetzung von Biwakschachteln und Lager-Kiste. Beschreibung siehe CampLogic.h.
#include "CampLogic.h"

#include "../../Aufgaben_3/Schwierigkeit/DifficultyLogic.h"

#include <algorithm>

namespace
{
    // Grundzahl aus DT_Lagerkiste.csv, oben auf die Schutzgrenze begrenzt. Negative bleiben (ScaleCount macht 0 daraus).
    int SafeCrateBase(int base)
    {
        return std::min(base, kMaxCrateItemCount);
    }

    // Faktor auf 0..kMaxCrateFactor begrenzt. NaN, 0 und negative werden 0 (wie in ScaledCratePitons),
    // +unendlich wird kMaxCrateFactor.
    float SafeCrateFactor(float factor)
    {
        if (!(factor > 0.0f))
        {
            return 0.0f;
        }
        return std::min(factor, kMaxCrateFactor);
    }

    DifficultyRow SafeCrateDifficulty(const DifficultyRow& d)
    {
        DifficultyRow safe = d;
        safe.cratePitons = SafeCrateFactor(d.cratePitons);
        safe.crateSupplies = SafeCrateFactor(d.crateSupplies);
        return safe;
    }

    // Nur Einträge mit mindestens 1 Stück kommen in die Kiste
    void AddIfAny(ItemCounts& counts, const char* item, int amount)
    {
        if (amount > 0)
        {
            counts[item] = amount;
        }
    }

    // Verschiebt amount Stück (schon geprüft: genug da, kein Überlauf, from und to verschieden).
    // Der Name wird zuerst kopiert: item könnte der Schlüssel in from sein, der beim Entfernen gelöscht wird.
    void MoveItems(ItemCounts& from, ItemCounts& to, const std::string& item, int amount)
    {
        const std::string key = item;
        const int left = CountOf(from, key) - amount;
        const int total = CountOf(to, key) + amount;
        if (left > 0)
        {
            from[key] = left;
        }
        else
        {
            from.erase(key);
        }
        to[key] = total;
    }
}

bool CanRestInShelter(const std::string& shelterId, const std::set<std::string>& usedByTeam)
{
    return !shelterId.empty() && usedByTeam.count(shelterId) == 0;
}

bool MarkShelterUsed(std::set<std::string>& usedByTeam, const std::string& shelterId)
{
    if (shelterId.empty())
    {
        return false;
    }
    return usedByTeam.insert(shelterId).second;
}

RestResult RestInShelter(float warmth)
{
    const float before = warmth > kMinWarmth ? warmth : kMinWarmth;   // negativ, NaN und -unendlich zählen als 0
    const float after = std::min(before + kShelterRestWarmth, kMaxWarmth);   // +unendlich wird 100
    return RestResult{kShelterRestStamina, after};
}

const CrateRow* CrateRowForCamp(const std::vector<CrateRow>& rows, int camp)
{
    const auto it = std::find_if(rows.begin(), rows.end(), [camp](const CrateRow& row) { return row.camp == camp; });
    return it == rows.end() ? nullptr : &*it;
}

ItemCounts CrateContents(const CrateRow& row, const DifficultyRow& d)
{
    namespace col = csv_columns;
    const DifficultyRow safe = SafeCrateDifficulty(d);
    ItemCounts contents;
    AddIfAny(contents, col::kPitons, ScaledCratePitons(SafeCrateBase(row.pitons), safe));
    AddIfAny(contents, col::kEnergyBars, ScaledCrateSupplies(SafeCrateBase(row.energyBars), safe));
    AddIfAny(contents, col::kBandages, ScaledCrateSupplies(SafeCrateBase(row.bandages), safe));
    AddIfAny(contents, col::kChalk, ScaledCrateSupplies(SafeCrateBase(row.chalk), safe));
    AddIfAny(contents, col::kFixedRopeRolls, ScaledCrateSupplies(SafeCrateBase(row.fixedRopeRolls), safe));
    return contents;
}

std::map<int, ItemCounts> InitialCampCrates(const std::vector<CrateRow>& rows, const DifficultyRow& d)
{
    std::map<int, ItemCounts> crates;
    for (const CrateRow& row : rows)
    {
        if (crates.count(row.camp) == 0)   // doppelte Lager-Nummer: die erste Zeile zählt
        {
            crates[row.camp] = CrateContents(row, d);
        }
    }
    return crates;
}

int MaxTakeFromCrate(const ItemCounts& crate, const ItemCounts& inventory, const std::string& item)
{
    if (item.empty())
    {
        return 0;
    }
    const int inCrate = CountOf(crate, item);
    const int carried = CountOf(inventory, item);   // nie negativ
    int room = std::numeric_limits<int>::max() - carried;
    if (item == csv_columns::kPitons)
    {
        room = std::max(kMaxPitonsPerPerson - carried, 0);
    }
    return std::min(inCrate, room);
}

bool TakeFromCrate(ItemCounts& crate, ItemCounts& inventory, const std::string& item, int amount)
{
    if (&crate == &inventory || amount <= 0 || amount > MaxTakeFromCrate(crate, inventory, item))
    {
        return false;
    }
    MoveItems(crate, inventory, item, amount);
    return true;
}

bool PutIntoCrate(ItemCounts& crate, ItemCounts& inventory, const std::string& item, int amount)
{
    if (&crate == &inventory || amount <= 0 || item.empty() || CountOf(inventory, item) < amount)
    {
        return false;
    }
    if (CountOf(crate, item) > std::numeric_limits<int>::max() - amount)
    {
        return false;   // die Anzahl in der Kiste würde über den int-Bereich steigen
    }
    MoveItems(inventory, crate, item, amount);
    return true;
}
