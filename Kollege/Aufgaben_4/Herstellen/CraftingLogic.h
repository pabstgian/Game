// CraftingLogic.h
// SEILSCHAFT: Herstellen im Lager (Schritt 8.13). Aus Kreaturen-Teilen im Lager Ausrüstung bauen.
// Reines C++17 ohne Unreal-Abhängigkeit. Ohne Zustand, ausser Craft: es ändert das Inventar
// (die einzige erlaubte Ausnahme, Übergabe 4).
//
// Die Rezepte stehen in Vorbereitung/Werte/DT_Rezepte.csv und werden mit ParseRecipeRow aus
// Kollege/Seil_Haken/CsvRows.h gelesen. RecipeRow ist dort definiert.
//
// Für das Menü (baut Gian in Unreal): AllRecipeStatus liefert eine einzige Liste in CSV-Reihenfolge.
// Pro Zeile: Ergebnis, Zutaten mit habe / brauche (enough = false → Zutat rot), canCraft (false → Zeile
// ausgegraut) und reason (kurzer Text, warum nicht). Ein Klick auf „Herstellen“ ruft Craft auf.
#pragma once

#include "../../Seil_Haken/CsvRows.h"

#include <map>
#include <string>
#include <vector>

// ---- Einstellbare Werte ----------------------------------------------------

constexpr int kCraftResultAmount = 1;   // Ergebnis immer 1 Stück

// Texte für reason
constexpr const char* kReasonOnlyInCamp = "Nur im Lager";
constexpr const char* kReasonMissing = "Es fehlen ";     // danach z.B. "1 Flieger-Federn"
constexpr const char* kReasonAnd = " und ";              // zwischen zwei fehlenden Zutaten

// ---- Typen -----------------------------------------------------------------

using ItemCounts = std::map<std::string, int>;   // Item-Name -> Anzahl im Inventar

// Wohin kommt ein hergestelltes Item? In den Rucksack, wenn es passt, sonst in die Lager-Kiste.
enum class CraftTarget { Backpack, CampCrate };

struct Ingredient {
    std::string item;
    int have;
    int need;
    bool enough;
};

struct RecipeStatus {
    std::string name;
    std::string result;
    std::vector<Ingredient> ingredients;   // in CSV-Reihenfolge, nur Zutaten mit Menge > 0
    bool canCraft;                         // alle Zutaten reichen UND im Lager
    std::string reason;                    // leer, sonst z.B. "Nur im Lager" oder "Es fehlen 1 Flieger-Federn"
};

// ---- Schnittstelle ---------------------------------------------------------

// Anzahl eines Items im Inventar. 0, wenn es fehlt (negative Werte zählen als 0).
int CountOf(const ItemCounts& inventory, const std::string& item);

// Status eines Rezepts. reason: zuerst "Nur im Lager" (ausserhalb des Lagers), sonst die fehlenden
// Zutaten, z.B. "Es fehlen 1 Flieger-Federn" oder "Es fehlen 4 Flieger-Federn und 1 Daunenjacke".
RecipeStatus GetRecipeStatus(const RecipeRow& recipe, const ItemCounts& inventory, bool inCamp);

// Für das Menü: alle Rezepte in CSV-Reihenfolge, mit Status
std::vector<RecipeStatus> AllRecipeStatus(const std::vector<RecipeRow>& recipes,
                                          const ItemCounts& inventory, bool inCamp);

// Text für eine Zutat im Menü, z.B. "Flieger-Federn 3/4" (habe / brauche)
std::string FormatIngredient(const Ingredient& ingredient);

// Herstellen: zieht die Zutaten ab und fügt das Ergebnis hinzu (1 Stück).
// Gibt false zurück und ändert nichts, wenn es nicht geht. Items, die auf 0 fallen, werden aus
// inventory entfernt. Platz und Gewicht im Rucksack prüft Craft nicht (siehe README).
bool Craft(const RecipeRow& recipe, ItemCounts& inventory, bool inCamp);

// Plätze für count Stück eines Items: aufgerundet count / ProPlatz Stapel, mal Inventarplaetze.
// Items mit 0 Plätzen (am Körper oder Gurt) brauchen nie Platz. count <= 0 braucht 0.
int SlotsForStack(const ItemRow& item, int count);

// Rucksack, wenn usedSlots + resultSlots <= maxSlots, sonst Lager-Kiste. Items ohne Platz: immer Rucksack.
CraftTarget ChooseCraftTarget(int usedSlots, int maxSlots, int resultSlots);
