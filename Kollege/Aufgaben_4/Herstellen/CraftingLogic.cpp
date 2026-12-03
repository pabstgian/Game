// CraftingLogic.cpp
// Umsetzung von Herstellen im Lager. Beschreibung siehe CraftingLogic.h.
#include "CraftingLogic.h"

#include <algorithm>
#include <utility>

namespace
{
    // Zutaten mit Menge > 0, in CSV-Reihenfolge
    std::vector<Ingredient> IngredientsOf(const RecipeRow& recipe, const ItemCounts& inventory)
    {
        std::vector<Ingredient> out;
        const std::pair<const std::string*, int> slots[] = {{&recipe.ingredient1, recipe.amount1},
                                                            {&recipe.ingredient2, recipe.amount2}};
        for (const auto& [item, need] : slots)
        {
            if (need <= 0 || item->empty())
            {
                continue;
            }
            const int have = CountOf(inventory, *item);
            out.push_back(Ingredient{*item, have, need, have >= need});
        }
        return out;
    }

    // "Es fehlen 1 Flieger-Federn" bzw. "Es fehlen 4 Flieger-Federn und 1 Daunenjacke", leer wenn nichts fehlt
    std::string MissingText(const std::vector<Ingredient>& ingredients)
    {
        std::string parts;
        for (const Ingredient& ingredient : ingredients)
        {
            if (ingredient.enough)
            {
                continue;
            }
            if (!parts.empty())
            {
                parts += kReasonAnd;
            }
            parts += std::to_string(ingredient.need - ingredient.have) + " " + ingredient.item;
        }
        return parts.empty() ? parts : kReasonMissing + parts;
    }
}

int CountOf(const ItemCounts& inventory, const std::string& item)
{
    const auto it = inventory.find(item);
    return it == inventory.end() ? 0 : std::max(it->second, 0);
}

RecipeStatus GetRecipeStatus(const RecipeRow& recipe, const ItemCounts& inventory, bool inCamp)
{
    RecipeStatus status{recipe.name, recipe.result, IngredientsOf(recipe, inventory), false, ""};

    const std::string missing = MissingText(status.ingredients);
    if (!inCamp)
    {
        status.reason = kReasonOnlyInCamp;
    }
    else
    {
        status.reason = missing;
    }
    status.canCraft = inCamp && missing.empty();
    return status;
}

std::vector<RecipeStatus> AllRecipeStatus(const std::vector<RecipeRow>& recipes, const ItemCounts& inventory, bool inCamp)
{
    std::vector<RecipeStatus> all;
    all.reserve(recipes.size());
    for (const RecipeRow& recipe : recipes)
    {
        all.push_back(GetRecipeStatus(recipe, inventory, inCamp));
    }
    return all;
}

std::string FormatIngredient(const Ingredient& ingredient)
{
    return ingredient.item + " " + std::to_string(ingredient.have) + "/" + std::to_string(ingredient.need);
}

bool Craft(const RecipeRow& recipe, ItemCounts& inventory, bool inCamp)
{
    const RecipeStatus status = GetRecipeStatus(recipe, inventory, inCamp);
    if (!status.canCraft || recipe.result.empty())
    {
        return false;
    }

    // Gesamtbedarf pro Item, falls Zutat1 und Zutat2 einmal dasselbe Item wären
    std::map<std::string, int> totalNeed;
    for (const Ingredient& ingredient : status.ingredients)
    {
        totalNeed[ingredient.item] += ingredient.need;
    }
    for (const auto& [item, need] : totalNeed)
    {
        if (CountOf(inventory, item) < need)
        {
            return false;
        }
    }

    // Ab hier geht es sicher: abziehen, dann Ergebnis dazu
    for (const auto& [item, need] : totalNeed)
    {
        const int left = CountOf(inventory, item) - need;
        if (left > 0)
        {
            inventory[item] = left;
        }
        else
        {
            inventory.erase(item);
        }
    }
    inventory[recipe.result] = CountOf(inventory, recipe.result) + kCraftResultAmount;
    return true;
}

int SlotsForStack(const ItemRow& item, int count)
{
    if (count <= 0 || item.inventorySlots <= 0)
    {
        return 0;
    }
    const int perSlot = item.perSlot > 0 ? item.perSlot : 1;
    const int stacks = (count + perSlot - 1) / perSlot;
    return stacks * item.inventorySlots;
}

CraftTarget ChooseCraftTarget(int usedSlots, int maxSlots, int resultSlots)
{
    if (resultSlots <= 0)
    {
        return CraftTarget::Backpack;
    }
    const int used = usedSlots > 0 ? usedSlots : 0;
    return used + resultSlots <= maxSlots ? CraftTarget::Backpack : CraftTarget::CampCrate;
}
