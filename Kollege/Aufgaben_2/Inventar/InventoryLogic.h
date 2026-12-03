// InventoryLogic.h
// SEILSCHAFT: Inventar-Logik für Schritt 6.3 (Plätze und Gewicht).
// Reines C++17 ohne Unreal-Abhängigkeit. Alle Funktionen sind ohne Zustand.
//
// Gewicht und Plätze der Waffen stehen in DT_Waffen.csv (Gewicht, Inventarplaetze) und werden
// nicht hier eingetragen. Ein Item lässt sich daraus bauen: Item{row.weight, row.inventorySlots}.
#pragma once

#include <vector>

// ---- Einstellbare Werte ----------------------------------------------------

constexpr int kMinSlots = 4;             // Inventar mit 4 bis 5 Plätzen (Schritt 6.3)
constexpr int kMaxSlots = 5;
constexpr float kFreeWeightKg = 8.0f;    // bis hierhin keine Mehrkosten (Werte/README.md)
constexpr float kExtraCostPerKg = 0.04f; // 4 % pro kg darüber

// Faktor ohne Mehrkosten (Verbrauch bleibt wie in DT_Ausdauer.csv)
constexpr float kBaseStaminaCostMultiplier = 1.0f;

static_assert(kMinSlots > 0 && kMinSlots <= kMaxSlots, "Inventar: kMinSlots muss zwischen 1 und kMaxSlots liegen");

// ---- Typen -----------------------------------------------------------------

struct Item {
    float weightKg;
    int slots;               // Inventarplätze, die das Item braucht (Messer: 0)
};

// ---- Schnittstelle ---------------------------------------------------------

// Gesamtgewicht aller Items. Negative Gewichte zählen als 0.
float TotalWeight(const std::vector<Item>& items);

// Faktor für den Ausdauerverbrauch beim Klettern.
// 1.0 bis 8 kg, danach +4 % pro kg darüber. Beispiel: 10 kg ergibt 1.08.
// Linear, nicht aufgezinst: 20 kg ergibt 1.48. Negative Werte und NaN ergeben 1.0.
float StaminaCostMultiplier(float totalWeightKg);

// Passt ein Item noch in das Inventar? (usedSlots + itemSlots <= maxSlots)
// maxSlots wird nicht auf kMinSlots..kMaxSlots begrenzt, damit später z.B. ein grösserer
// Rucksack möglich bleibt. Negative Werte sind ungültig und liefern false.
// Ein Item mit 0 Plätzen (Messer) passt immer, solange das Inventar nicht überfüllt ist.
bool CanAddItem(int usedSlots, int maxSlots, int itemSlots);

// Gesamtzahl der belegten Plätze. Negative Platzzahlen zählen als 0.
int UsedSlots(const std::vector<Item>& items);
