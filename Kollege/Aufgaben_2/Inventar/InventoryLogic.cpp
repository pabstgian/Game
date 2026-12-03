// InventoryLogic.cpp
// Umsetzung der Inventar-Logik. Beschreibung siehe InventoryLogic.h.
#include "InventoryLogic.h"

#include <algorithm>

float TotalWeight(const std::vector<Item>& items)
{
    float total = 0.0f;
    for (const Item& item : items)
    {
        total += std::max(item.weightKg, 0.0f);
    }
    return total;
}

float StaminaCostMultiplier(float totalWeightKg)
{
    // NaN besteht den Vergleich nicht und ergibt darum keinen Aufschlag
    if (!(totalWeightKg > kFreeWeightKg))
    {
        return kBaseStaminaCostMultiplier;
    }
    return kBaseStaminaCostMultiplier + (totalWeightKg - kFreeWeightKg) * kExtraCostPerKg;
}

bool CanAddItem(int usedSlots, int maxSlots, int itemSlots)
{
    if (usedSlots < 0 || maxSlots < 0 || itemSlots < 0)
    {
        return false;
    }
    // So formuliert, dass keine Summe überlaufen kann
    return usedSlots <= maxSlots && itemSlots <= maxSlots - usedSlots;
}

int UsedSlots(const std::vector<Item>& items)
{
    int used = 0;
    for (const Item& item : items)
    {
        used += std::max(item.slots, 0);
    }
    return used;
}
