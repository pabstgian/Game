// FindLogic.cpp
// Umsetzung der Funde der Expedition. Beschreibung siehe FindLogic.h.
#include "FindLogic.h"

#include <algorithm>
#include <array>
#include <cstddef>

namespace
{
    // Ein Inhalt-Platz einer Zeile (Inhalt und Menge)
    struct FindContent
    {
        const std::string* item;
        int amount;
    };

    using FindContents = std::array<FindContent, static_cast<std::size_t>(kFindContentSlots)>;

    // Inhalt1 bis Inhalt3 in CSV-Reihenfolge
    FindContents Contents(const FindRow& find)
    {
        return FindContents{{{&find.item1, find.amount1}, {&find.item2, find.amount2}, {&find.item3, find.amount3}}};
    }

    // Zählt der Platz als Item? Name nicht leer und Menge mindestens kMinFoundAmount.
    bool IsRealContent(const FindContent& content)
    {
        return !content.item->empty() && content.amount >= kMinFoundAmount;
    }

    // Erste Abnutzungszeile mit genau diesem Namen, oder nullptr
    const WearRow* WearRowByName(const std::vector<WearRow>& wearRows, const std::string& name)
    {
        const auto it = std::find_if(wearRows.begin(), wearRows.end(),
                                     [&](const WearRow& row) { return row.name == name; });
        return it != wearRows.end() ? &*it : nullptr;
    }

    // Abnutzungszeile für ein Item: eigene Zeile, sonst die Zeile "Waffe" für Waffen, sonst keine (nullptr)
    const WearRow* WearRowFor(const std::string& item, const std::vector<WearRow>& wearRows,
                              const std::vector<std::string>& weaponNames)
    {
        if (const WearRow* own = WearRowByName(wearRows, item))
        {
            return own;
        }
        const bool isWeapon = std::find(weaponNames.begin(), weaponNames.end(), item) != weaponNames.end();
        return isWeapon ? WearRowByName(wearRows, kWeaponWearRowName) : nullptr;
    }

    FoundItem MakeFoundItem(const FindContent& content, bool brokenFind, const std::vector<WearRow>& wearRows,
                            const std::vector<std::string>& weaponNames)
    {
        FoundItem found{*content.item, content.amount, false, kNormalFoundWear};
        if (!brokenFind)
        {
            return found;
        }
        if (const WearRow* row = WearRowFor(found.item, wearRows, weaponNames))
        {
            found.broken = true;
            found.wear = BrokenFindWear(*row);
        }
        return found;
    }
}

FindResult OpenFind(const FindRow& find, const std::set<std::string>& openedByTeam,
                    const std::vector<WearRow>& wearRows, const std::vector<std::string>& weaponNames)
{
    FindResult result{false, {}, ""};
    if (find.name.empty() || IsFindOpened(openedByTeam, find))
    {
        return result; // ungültig oder schon geöffnet: leer
    }

    result.firstTime = true;
    result.textKey = find.textKey;
    for (const FindContent& content : Contents(find))
    {
        if (IsRealContent(content))
        {
            result.items.push_back(MakeFoundItem(content, find.broken, wearRows, weaponNames));
        }
    }
    return result;
}

bool MarkFindOpened(std::set<std::string>& openedByTeam, const FindRow& find)
{
    if (find.name.empty())
    {
        return false;
    }
    return openedByTeam.insert(find.name).second;
}

bool IsFindOpened(const std::set<std::string>& openedByTeam, const FindRow& find)
{
    return !find.name.empty() && openedByTeam.count(find.name) > 0;
}

bool IsRiskyFind(const FindRow& find)
{
    return find.risky;
}

std::vector<std::string> FindItemNames(const FindRow& find)
{
    std::vector<std::string> names;
    for (const FindContent& content : Contents(find))
    {
        if (IsRealContent(content))
        {
            names.push_back(*content.item);
        }
    }
    return names;
}
