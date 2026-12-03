// CsvRows.cpp
// Umsetzung: CSV-Zeile in Struct wandeln (Aufgabe C). Beschreibung siehe CsvRows.h.
#include "CsvRows.h"

#include <algorithm>
#include <cctype>
#include <locale>
#include <sstream>
#include <utility>

namespace
{
    constexpr char kSeparator = ',';
    constexpr char kQuote = '"';
    constexpr const char* kUtf8Bom = "\xEF\xBB\xBF";
    constexpr const char* kWhitespace = " \t";

    std::string Trim(const std::string& text)
    {
        const std::size_t first = text.find_first_not_of(kWhitespace);
        if (first == std::string::npos)
        {
            return "";
        }
        const std::size_t last = text.find_last_not_of(kWhitespace);
        return text.substr(first, last - first + 1);
    }

    std::string ToLower(std::string text)
    {
        std::transform(text.begin(), text.end(), text.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        return text;
    }

    // Liest eine Zahl vollständig. Immer mit Punkt, unabhängig von der Spracheinstellung.
    template <typename T>
    bool ParseNumber(const std::string& text, T& out)
    {
        const std::string trimmed = Trim(text);
        if (trimmed.empty())
        {
            return false;
        }
        std::istringstream stream(trimmed);
        stream.imbue(std::locale::classic());
        T value{};
        stream >> value;
        if (stream.fail() || stream.peek() != std::char_traits<char>::eof())
        {
            return false; // nicht lesbar oder Rest übrig (z.B. "1.5" als Ganzzahl, "12abc")
        }
        out = value;
        return true;
    }

    bool ParseBool(const std::string& text, bool& out)
    {
        const std::string value = ToLower(Trim(text));
        if (value == "true" || value == "1")
        {
            out = true;
            return true;
        }
        if (value == "false" || value == "0")
        {
            out = false;
            return true;
        }
        return false;
    }

    // Felder einer Zeile, zusammen mit dem Header, nach Spaltenname abfragbar
    class Row
    {
    public:
        Row(const std::vector<std::string>& header, std::vector<std::string> fields)
            : header_(header), fields_(std::move(fields))
        {
        }

        bool Valid() const { return !header_.empty() && header_.size() == fields_.size(); }

        bool Text(const char* column, std::string& out) const
        {
            const auto it = std::find(header_.begin(), header_.end(), column);
            if (it == header_.end())
            {
                return false;
            }
            out = fields_[static_cast<std::size_t>(it - header_.begin())];
            return true;
        }

        template <typename T>
        bool Number(const char* column, T& out) const
        {
            std::string text;
            return Text(column, text) && ParseNumber(text, out);
        }

        bool Flag(const char* column, bool& out) const
        {
            std::string text;
            return Text(column, text) && ParseBool(text, out);
        }

    private:
        const std::vector<std::string>& header_;
        std::vector<std::string> fields_;
    };
}

std::vector<std::string> SplitCsvLine(const std::string& line)
{
    std::string text = line;
    if (!text.empty() && text.back() == '\r')
    {
        text.pop_back();
    }
    if (text.rfind(kUtf8Bom, 0) == 0)
    {
        text.erase(0, std::char_traits<char>::length(kUtf8Bom));
    }

    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const char ch = text[i];
        if (inQuotes)
        {
            if (ch == kQuote && i + 1 < text.size() && text[i + 1] == kQuote)
            {
                current += kQuote; // "" innerhalb von Anführungszeichen
                ++i;
            }
            else if (ch == kQuote)
            {
                inQuotes = false;
            }
            else
            {
                current += ch;
            }
        }
        else if (ch == kQuote)
        {
            inQuotes = true;
        }
        else if (ch == kSeparator)
        {
            fields.push_back(current);
            current.clear();
        }
        else
        {
            current += ch;
        }
    }

    if (!text.empty())
    {
        fields.push_back(current);
    }
    return fields;
}

std::string FormatCsvLine(const std::vector<std::string>& fields)
{
    // Ein einzelnes leeres Feld braucht "", sonst wäre die Zeile leer und SplitCsvLine fände kein Feld
    if (fields.size() == 1 && fields.front().empty())
    {
        return std::string(2, kQuote);
    }

    const std::string needsQuotes{kSeparator, kQuote, '\n', '\r'};
    std::string line;
    for (std::size_t i = 0; i < fields.size(); ++i)
    {
        if (i > 0)
        {
            line += kSeparator;
        }
        const std::string& field = fields[i];
        if (field.find_first_of(needsQuotes) == std::string::npos)
        {
            line += field;
            continue;
        }
        line += kQuote;
        for (const char ch : field)
        {
            if (ch == kQuote)
            {
                line += kQuote; // " wird zu ""
            }
            line += ch;
        }
        line += kQuote;
    }
    return line;
}

std::optional<StaminaRow> ParseStaminaRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    StaminaRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Text(col::kAction, out.action) &&
                    row.Number(col::kCostPerSecond, out.costPerSecond) &&
                    row.Number(col::kCostOneTime, out.costOneTime) &&
                    row.Text(col::kDescription, out.description);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<WeaponRow> ParseWeaponRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    WeaponRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Text(col::kDisplayName, out.displayName) &&
                    row.Text(col::kType, out.type) &&
                    row.Number(col::kHands, out.hands) &&
                    row.Number(col::kDamage, out.damage) &&
                    row.Number(col::kMagazine, out.magazine) &&
                    row.Number(col::kRoundsPerMinute, out.roundsPerMinute) &&
                    row.Number(col::kReloadTime, out.reloadTime) &&
                    row.Flag(col::kReloadOnlyWhenSecured, out.reloadOnlyWhenSecured) &&
                    row.Flag(col::kUsableOnlyWhenSecured, out.usableOnlyWhenSecured) &&
                    row.Number(col::kRecoil, out.recoil) &&
                    row.Number(col::kStaminaPerShot, out.staminaPerShot) &&
                    row.Number(col::kWeight, out.weight) &&
                    row.Number(col::kInventorySlots, out.inventorySlots) &&
                    row.Number(col::kRange, out.range) &&
                    row.Text(col::kDescription, out.description);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<DifficultyRow> ParseDifficultyRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    DifficultyRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Number(col::kStaminaCost, out.staminaCost) &&
                    row.Number(col::kStaminaRecovery, out.staminaRecovery) &&
                    row.Number(col::kEnemyHealth, out.enemyHealth) &&
                    row.Number(col::kEnemyDamage, out.enemyDamage) &&
                    row.Number(col::kCratePitons, out.cratePitons) &&
                    row.Number(col::kCrateSupplies, out.crateSupplies) &&
                    row.Number(col::kColdRate, out.coldRate) &&
                    row.Number(col::kStormFrequency, out.stormFrequency) &&
                    row.Number(col::kStormDuration, out.stormDuration) &&
                    row.Number(col::kBrittleRock, out.brittleRock) &&
                    row.Number(col::kRadioRange, out.radioRange) &&
                    row.Flag(col::kNoiseDrillPitonShots, out.noiseDrillPitonShots) &&
                    row.Flag(col::kNoiseHammerVoice, out.noiseHammerVoice);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<PlayerCountRow> ParsePlayerCountRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    PlayerCountRow out{};

    const bool ok = row.Valid() &&
                    row.Number(col::kPlayers, out.players) &&
                    row.Number(col::kEnemyHealth, out.enemyHealth) &&
                    row.Number(col::kEnemyDamage, out.enemyDamage) &&
                    row.Number(col::kEnemyCount, out.enemyCount);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<WearRow> ParseWearRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    WearRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Number(col::kWearPerUse, out.wearPerUse) &&
                    row.Text(col::kUse, out.use) &&
                    row.Number(col::kEffectFrom, out.effectFrom) &&
                    row.Number(col::kEffectMax, out.effectMax) &&
                    row.Number(col::kBrokenFindStart, out.brokenFindStart);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<RecipeRow> ParseRecipeRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    RecipeRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Text(col::kIngredient1, out.ingredient1) &&
                    row.Number(col::kAmount1, out.amount1) &&
                    row.Text(col::kIngredient2, out.ingredient2) &&
                    row.Number(col::kAmount2, out.amount2) &&
                    row.Text(col::kResult, out.result) &&
                    row.Text(col::kDescription, out.description);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<ItemRow> ParseItemRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    ItemRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Text(col::kDisplayName, out.displayName) &&
                    row.Number(col::kWeight, out.weight) &&
                    row.Number(col::kInventorySlots, out.inventorySlots) &&
                    row.Number(col::kPerSlot, out.perSlot) &&
                    row.Text(col::kEffect, out.effect) &&
                    row.Number(col::kValue, out.value) &&
                    row.Text(col::kDescription, out.description);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<EnemyRow> ParseEnemyRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    EnemyRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Number(col::kHealth, out.health) &&
                    row.Number(col::kDamage, out.damage) &&
                    row.Number(col::kSpeed, out.speed) &&
                    row.Number(col::kPerception, out.perception) &&
                    row.Number(col::kAttackDistance, out.attackDistance) &&
                    row.Text(col::kLoot1, out.loot1) &&
                    row.Number(col::kLootMin1, out.lootMin1) &&
                    row.Number(col::kLootMax1, out.lootMax1) &&
                    row.Text(col::kLoot2, out.loot2) &&
                    row.Number(col::kLootMin2, out.lootMin2) &&
                    row.Number(col::kLootMax2, out.lootMax2);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<FindRow> ParseFindRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    FindRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Text(col::kLocation, out.location) &&
                    row.Number(col::kAltitude, out.altitude) &&
                    row.Text(col::kContent1, out.item1) &&
                    row.Number(col::kAmount1, out.amount1) &&
                    row.Text(col::kContent2, out.item2) &&
                    row.Number(col::kAmount2, out.amount2) &&
                    row.Text(col::kContent3, out.item3) &&
                    row.Number(col::kAmount3, out.amount3) &&
                    row.Flag(col::kBroken, out.broken) &&
                    row.Text(col::kTextKey, out.textKey) &&
                    row.Flag(col::kRisky, out.risky);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<CrateRow> ParseCrateRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    CrateRow out{};

    const bool ok = row.Valid() &&
                    row.Number(col::kCamp, out.camp) &&
                    row.Number(col::kPitons, out.pitons) &&
                    row.Number(col::kEnergyBars, out.energyBars) &&
                    row.Number(col::kBandages, out.bandages) &&
                    row.Number(col::kChalk, out.chalk) &&
                    row.Number(col::kFixedRopeRolls, out.fixedRopeRolls);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}

std::optional<NestRow> ParseNestRow(const std::vector<std::string>& header, const std::string& line)
{
    namespace col = csv_columns;
    const Row row(header, SplitCsvLine(line));
    NestRow out{};

    const bool ok = row.Valid() &&
                    row.Text(col::kName, out.name) &&
                    row.Text(col::kLocation, out.location) &&
                    row.Number(col::kAltitude, out.altitude) &&
                    row.Text(col::kSpawnEnemy, out.enemy) &&
                    row.Number(col::kMaxActive, out.maxActive) &&
                    row.Number(col::kSpawnInterval, out.intervalS) &&
                    row.Number(col::kLootFactor, out.lootFactor);

    if (!ok)
    {
        return std::nullopt;
    }
    return out;
}
