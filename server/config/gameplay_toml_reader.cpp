#include "gameplay_toml_reader.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

#include "commerce/shop_products.h"
#include "config/toml_helpers.h"
#include "farm/farm_product.h"
#include "inventory/inventory.h"

#include "constants.h"
#include "game_time.h"

namespace {
class Section {
    const toml::table& data;
    std::string path;

    std::string field(std::string_view key) const {
        return path.empty() ? std::string(key) : path + "." + std::string(key);
    }

public:
    explicit Section(const toml::table& data, const std::string& path = ""):
            data(data), path(path) {}

    Section section(std::string_view key) const {
        return Section(toml_helpers::tableAt(data.get(key), field(key)), field(key));
    }

    const toml::table& entries() const { return data; }

    const toml::array& array(std::string_view key) const {
        const auto* node = data.get_as<toml::array>(key);
        if (!node)
            toml_helpers::invalid(field(key), "expected an array");
        return *node;
    }

    std::string_view string(std::string_view key) const {
        const auto* node = data.get_as<std::string>(key);
        if (!node)
            toml_helpers::invalid(field(key), "expected a string");
        return node->get();
    }

    ItemId item(std::string_view key) const {
        const auto result = shop_products::item(std::string(string(key)));
        if (!result)
            toml_helpers::invalid(field(key), "unknown item");
        return *result;
    }

    template <typename T>
    T number(std::string_view key, int64_t min = 0,
             int64_t max = std::numeric_limits<T>::max()) const {
        max = std::min<int64_t>(max, std::numeric_limits<T>::max());
        const auto* node = data.get_as<int64_t>(key);
        if (!node)
            toml_helpers::invalid(field(key), "expected an integer");
        const auto value = node->get();
        if (value < min || value > max)
            toml_helpers::invalid(field(key), "expected a value between " + std::to_string(min) +
                                                      " and " + std::to_string(max));
        return static_cast<T>(value);
    }

    bool flag(std::string_view key) const {
        const auto* node = data.get_as<bool>(key);
        if (!node)
            toml_helpers::invalid(field(key), "expected a boolean");
        return node->get();
    }
};

CollisionBox readBox(const Section& section) {
    return {section.number<uint16_t>("width", 1), section.number<uint16_t>("height", 1)};
}

ToolConfig readAction(const Section& section, int64_t minimumInterval) {
    return {section.number<uint16_t>("energy_cost"),
            section.number<uint32_t>("interval_ms", minimumInterval)};
}

std::vector<Stack> readStartingItems(const toml::array& entries) {
    Inventory inventory(PLAYER_INVENTORY_CAPACITY);
    std::vector<Stack> result;
    for (const auto& node: entries) {
        const auto path = "player.starting_items[" + std::to_string(result.size()) + "]";
        const Section entry(toml_helpers::tableAt(&node, path), path);
        const auto quality = shop_products::quality(entry.string("quality"));
        if (!quality)
            toml_helpers::invalid(path + ".quality", "unknown quality");
        const Stack stack{entry.item("item"), entry.number<uint16_t>("quantity", 1), *quality};
        if (!inventory.add(stack))
            toml_helpers::invalid(path, "the starting items exceed the player inventory capacity");
        result.push_back(stack);
    }
    return result;
}

PlayerConfig readPlayer(const Section& section) {
    PlayerConfig result;
    result.starting.initialHealth = section.number<uint16_t>("initial_health", 1);
    result.starting.initialEnergy = section.number<uint16_t>("initial_energy", 1);
    result.starting.startingGoldMin = section.number<uint32_t>("starting_gold_min");
    result.starting.startingGoldMax =
            section.number<uint32_t>("starting_gold_max", result.starting.startingGoldMin);
    result.starting.startingItems = readStartingItems(section.array("starting_items"));
    result.movementStep = section.number<int>("movement_step", 1, entity_dimensions::TILE_SIZE);
    result.rules.swordDamage = section.number<uint16_t>("sword_damage", 1);
    result.rules.swordRange = section.number<uint16_t>("sword_range", 1);
    result.rules.miningPower = section.number<uint16_t>("mining_power", 1);
    result.rules.lowHealthMiningPower = section.number<uint16_t>("low_health_mining_power", 1);
    result.rules.damageGraceMs = section.number<uint32_t>("damage_grace_ms");
    result.rules.passoutGoldPercent = section.number<uint8_t>("passout_gold_percent", 0, 100);
    result.rules.collision = readBox(section.section("collision"));
    result.rules.hitbox = readBox(section.section("hitbox"));

    const auto vitals = section.section("vitals");
    result.vitals.lowHealthPercent = vitals.number<uint8_t>("low_health_percent", 0, 100);
    result.vitals.lowEnergyPercent = vitals.number<uint8_t>("low_energy_percent", 0, 100);
    result.vitals.tiredMovementPercent = vitals.number<uint8_t>("tired_movement_percent", 1, 100);
    result.vitals.lowHealthDamagePercent =
            vitals.number<uint8_t>("low_health_damage_percent", 1, 100);
    result.vitals.passoutRecoveryPercent =
            vitals.number<uint8_t>("passout_recovery_percent", 1, 100);

    const auto tools = section.section("tools");
    result.rules.tools = {{ItemId::Pickaxe, readAction(tools.section("pickaxe"), 1)},
                          {ItemId::WateringCan, readAction(tools.section("watering_can"), 1)},
                          {ItemId::Shovel, readAction(tools.section("shovel"), 1)},
                          {ItemId::Sword, readAction(tools.section("sword"), 1)}};

    result.giftRange = section.section("interactions").number<uint16_t>("gift_range", 1);
    result.rules.validate();
    result.vitals.validate();
    return result;
}

WorldInteractionConfig readWorldInteractions(const Section& section) {
    WorldInteractionConfig result;
    result.pickupRange = section.number<uint16_t>("pickup_range", 1);
    result.merchantRange = section.number<uint16_t>("merchant_range", 1);
    result.bedRange = section.number<uint16_t>("bed_range", entity_dimensions::TILE_SIZE);
    result.farm = {section.number<uint16_t>("farm_range", 1),
                   readAction(section.section("farm_placement"), 0)};
    result.chest = {section.number<uint16_t>("chest_range", 1),
                    readAction(section.section("chest_placement"), 0)};
    return result;
}

EnemyConfig readEnemies(const Section& section) {
    EnemyConfig result;
    result.spawn.collision = readBox(section.section("collision"));
    const auto stats = section.section("stats");
    for (const auto& [type, name]: dungeon_enemies::types()) {
        const auto enemy = stats.section(name);
        const auto speed =
                type == EnemyType::Skull ? uint16_t{0} : enemy.number<uint16_t>("speed", 1);
        result.spawn.definitions.emplace(
                type, EnemyDefinition{enemy.number<uint16_t>("health", 1),
                                      enemy.number<uint16_t>("damage", 1), speed,
                                      enemy.number<uint16_t>("range", 1),
                                      enemy.number<uint32_t>("attack_ms", 1),
                                      enemy.number<uint32_t>("attack_animation_ms", 1)});
    }

    result.death.skeletonReviveMs = section.number<uint32_t>("skeleton_revive_ms", 1);
    result.vampireReviveMs = section.number<uint32_t>("vampire_revive_ms", 1);
    result.bloodRadius = section.number<uint16_t>("blood_radius");
    result.death.corpseMs = section.number<uint32_t>("corpse_ms");
    result.spawn.definitions.at(EnemyType::VampireMale).frenzyDamagePercent =
            section.number<uint16_t>("vampire_frenzy_damage_percent", 1);
    result.spawn.definitions.at(EnemyType::VampireFemale).frenzySpeedPercent =
            section.number<uint16_t>("vampire_frenzy_speed_percent", 1,
                                     EnemyConfig::MAX_VAMPIRE_FRENZY_SPEED_PERCENT);

    const auto flames = section.section("flames");
    result.flameSpeed = flames.number<uint16_t>("speed", EnemyConfig::MIN_FLAME_SPEED);
    result.flameLifetimeMs = flames.number<uint32_t>("lifetime_ms", 1);
    result.maxProjectilesPerRoom =
            flames.number<uint16_t>("max_per_room", 0, EnemyConfig::MAX_PROJECTILES_PER_ROOM);
    result.greenFlameChance = flames.number<uint8_t>("green_chance_percent", 0, 100);
    result.greenFlameSpeedPercent = flames.number<uint8_t>("green_speed_percent", 1, 100);
    result.greenFlameDamagePercent = flames.number<uint16_t>("green_damage_percent", 1);

    const auto traps = section.section("traps");
    result.traps.inactiveMs = traps.number<uint32_t>("inactive_ms", 1);
    result.traps.warningMs = traps.number<uint32_t>("warning_ms", 1);
    result.traps.activeMs = traps.number<uint32_t>("active_ms", 1);
    result.traps.hitMs = traps.number<uint32_t>("hit_interval_ms", 1);
    result.traps.damage = traps.number<uint16_t>("damage", 1);
    result.traps.wallFlameRange = traps.number<uint16_t>("wall_flame_range", 1);
    result.traps.spikeCollision = readBox(traps.section("spike_collision"));
    result.traps.wallFlameCollision = readBox(traps.section("wall_flame_collision"));
    result.traps.spikesPerRoom = traps.number<uint8_t>("spikes_per_room");
    result.traps.wallFlamesPerRoom =
            traps.number<uint8_t>("wall_flames_per_room", 0,
                                  EnemyConfig::MAX_TRAPS_PER_ROOM - result.traps.spikesPerRoom);

    const auto spawn = section.section("spawn");
    result.spawn.spawnSafetyRange = spawn.number<uint16_t>("safety_range");
    result.spawn.maxEnemiesPerRoom =
            spawn.number<uint16_t>("max_per_room", 1, EnemyConfig::MAX_ENEMIES_PER_ROOM);
    result.spawn.skeletonsPerRoom =
            spawn.number<uint8_t>("skeletons_per_room", 0, result.spawn.maxEnemiesPerRoom);
    result.spawn.orcGroupEvery = spawn.number<uint8_t>("orc_group_every");
    result.spawn.orcGroupMax =
            spawn.number<uint16_t>("orc_group_max", 1, result.spawn.maxEnemiesPerRoom);
    result.spawn.orcGroupMin = spawn.number<uint16_t>("orc_group_min", 1, result.spawn.orcGroupMax);
    result.orcAmbushMin = spawn.number<uint16_t>("orc_ambush_min", 1, result.spawn.orcGroupMax);
    result.spawn.vampirePairEvery = spawn.number<uint8_t>("vampire_pair_every");
    result.spawn.skullEvery = spawn.number<uint8_t>("skull_every");
    result.miningAmbushChance = spawn.number<uint8_t>("mining_ambush_percent", 0, 100);

    const auto loot = section.section("loot");
    result.orcSilverChance = loot.number<uint8_t>("orc_silver_percent", 0, 100);
    result.orcSilverQuantity = loot.number<uint16_t>("orc_silver_quantity", 1);
    result.goldChance = loot.number<uint8_t>("gold_percent", 0, 100);
    result.goldMin = loot.number<uint16_t>("gold_min");
    result.goldMax = loot.number<uint16_t>("gold_max", result.goldMin);
    result.validate();
    return result;
}

std::vector<ChestLootStack> readChestLoot(const toml::array& entries) {
    if (entries.size() > CHEST_INVENTORY_CAPACITY)
        toml_helpers::invalid("dungeon.chest_loot", "too many stacks for a chest");
    std::vector<ChestLootStack> result;
    for (const auto& node: entries) {
        const auto path = "dungeon.chest_loot[" + std::to_string(result.size()) + "]";
        const Section section(toml_helpers::tableAt(&node, path), path);
        const auto minimum = section.number<uint16_t>("min_quantity", 1, INVENTORY_STACK_LIMIT);
        ChestLootStack stack{
                {},
                minimum,
                section.number<uint16_t>("max_quantity", minimum, INVENTORY_STACK_LIMIT)};
        for (const auto& option: section.array("items")) {
            const auto* name = option.as_string();
            const auto item = name ? shop_products::item(name->get()) : std::nullopt;
            if (!item)
                toml_helpers::invalid(path + ".items", "expected a known item name");
            Inventory singleSlot(1);
            if (!singleSlot.add({*item, stack.maxQuantity, Quality::None}))
                toml_helpers::invalid(path + ".max_quantity",
                                      "quantity exceeds the stack limit for " + name->get());
            stack.items.push_back(*item);
        }
        if (stack.items.empty())
            toml_helpers::invalid(path + ".items", "expected at least one item");
        result.push_back(std::move(stack));
    }
    return result;
}

DungeonConfig readDungeon(const Section& section) {
    DungeonConfig result;
    result.enemies = readEnemies(section.section("enemies"));
    result.miningRange = section.number<uint16_t>("mining_range", 1);
    result.mineralDensityPercent = section.number<uint8_t>("mineral_density_percent", 0, 100);
    result.chestLoot = readChestLoot(section.array("chest_loot"));
    const auto densityByRoom = section.section("mineral_density_by_room");
    for (const auto& [key, entry]: densityByRoom.entries()) {
        const auto name = key.str();
        unsigned room = 0;
        const auto end = name.data() + name.size();
        const auto [next, error] = std::from_chars(name.data(), end, room);
        if (error != std::errc{} || next != end || room == 0 || room > DUNGEON_ROOM_COUNT ||
            !result.mineralDensityByRoom
                     .emplace(static_cast<uint8_t>(room),
                              densityByRoom.number<uint8_t>(name, 0, 100))
                     .second)
            toml_helpers::invalid("dungeon.mineral_density_by_room." + std::string(name),
                                  "expected a unique mine floor");
    }

    const auto minerals = section.section("minerals");
    constexpr std::array ores{std::pair{ResourceType::CoalRock, ItemId::Coal},
                              std::pair{ResourceType::LapisRock, ItemId::Lapis},
                              std::pair{ResourceType::SilverRock, ItemId::Silver},
                              std::pair{ResourceType::GoldRock, ItemId::Gold}};
    for (const auto& [type, item]: ores) {
        const auto mineral = minerals.section(shop_products::name(item));
        result.minerals.push_back({type,
                                   mineral.number<uint16_t>("hits_to_break", 1),
                                   mineral.number<uint16_t>("spawn_weight"),
                                   mineral.number<uint8_t>("first_room", 1, DUNGEON_ROOM_COUNT),
                                   {mineral.item("reward_item"),
                                    mineral.number<uint16_t>("reward_quantity", 1), Quality::None},
                                   mineral.number<uint8_t>("reward_percent", 0, 100)});
    }
    for (uint8_t room = 1; room <= DUNGEON_ROOM_COUNT; ++room) {
        const auto override = result.mineralDensityByRoom.find(room);
        const auto density = override == result.mineralDensityByRoom.end() ?
                                     result.mineralDensityPercent :
                                     override->second;
        if (density > 0 && std::ranges::none_of(result.minerals, [room](const auto& mineral) {
                return mineral.spawnWeight > 0 && mineral.firstRoom <= room;
            })) {
            toml_helpers::invalid("dungeon.minerals",
                                  "no mineral can spawn on floor " + std::to_string(room));
        }
    }
    return result;
}

FarmConfig readFarm(const Section& section, std::chrono::milliseconds dayLength) {
    FarmConfig result;
    result.crops.dayLength = dayLength;
    result.crops.emptySoilLifetime = dayLength * section.number<uint16_t>("empty_soil_days", 1);
    const auto cropQuality = section.section("crop_quality");
    auto& thresholds = result.crops.cropQuality;
    thresholds.good = cropQuality.number<uint8_t>("good_percent", 0, 100);
    thresholds.excellent = cropQuality.number<uint8_t>("excellent_percent", thresholds.good, 100);
    thresholds.incredible =
            cropQuality.number<uint8_t>("incredible_percent", thresholds.excellent, 100);
    thresholds.perfect = cropQuality.number<uint8_t>("perfect_percent", thresholds.incredible, 100);
    const auto animalQuality = section.section("animal_quality");
    result.animals.qualityWeights = {animalQuality.number<uint16_t>("base_weight"),
                                     animalQuality.number<uint16_t>("good_weight"),
                                     animalQuality.number<uint16_t>("excellent_weight"),
                                     animalQuality.number<uint16_t>("incredible_weight"),
                                     animalQuality.number<uint16_t>("perfect_weight")};
    const auto crops = section.section("crops");
    for (const auto& crop: farm_products::CROPS) {
        const auto entry = crops.section(shop_products::name(crop.product));
        result.crops.definitions.push_back(
                {crop.type, dayLength * entry.number<uint16_t>("growth_days", 1),
                 dayLength / entry.number<uint32_t>("waterings_per_day", 1, dayLength.count()),
                 dayLength * entry.number<uint16_t>("regrowth_days"),
                 entry.number<uint32_t>("tolerated_missed_waterings"),
                 entry.number<uint16_t>("yield", 1)});
        result.prices.products.push_back({crop.product, entry.number<uint32_t>("base_price")});
    }

    const auto animals = section.section("animals");
    constexpr std::array species{std::tuple{AnimalSpecies::Cow, "cow", ItemId::Milk},
                                 std::tuple{AnimalSpecies::Chicken, "chicken", ItemId::Egg}};
    for (const auto& [type, name, product]: species) {
        const auto entry = animals.section(name);
        result.animals.definitions.push_back(
                {type,
                 dayLength * entry.number<uint16_t>("production_days", 1),
                 entry.number<uint16_t>("max_count", 1),
                 entry.number<uint16_t>("yield", 1),
                 {entry.number<int>("step_per_tick", 1, entity_dimensions::TILE_SIZE),
                  entry.number<uint32_t>("decision_interval_ticks", 1),
                  entry.number<uint16_t>("idle_weight"),
                  entry.number<uint16_t>("direction_weight")},
                 readBox(entry.section("collision"))});
        result.prices.animals.push_back({type, entry.number<uint32_t>("base_price")});
        result.prices.products.push_back({product, entry.number<uint32_t>("product_price")});
    }
    result.crops.validate();
    result.animals.validate();
    return result;
}

std::vector<ShopItemPrice> readPrices(const Section& table, const std::string& path,
                                      std::span<const ItemId> allowedItems) {
    std::vector<ShopItemPrice> result;
    for (const auto item: allowedItems) {
        const auto name = shop_products::name(item);
        if (table.entries().contains(name))
            result.push_back({item, table.number<uint32_t>(name)});
    }
    if (result.size() != table.entries().size())
        toml_helpers::invalid(path, "unknown item in the catalog");
    return result;
}

MarketConfig readMarket(const Section& section) {
    MarketConfig result;
    const auto pricing = section.section("pricing");
    result.pricing.discountBuyPercent = pricing.number<uint8_t>("discount_buy_percent", 0, 100);
    result.pricing.discountSellPercent = pricing.number<uint16_t>("discount_sell_percent", 1, 1000);
    result.pricing.qualitySalePercents = {
            pricing.number<uint16_t>("good_sale_percent", 1, 1000),
            pricing.number<uint16_t>("excellent_sale_percent", 1, 1000),
            pricing.number<uint16_t>("incredible_sale_percent", 1, 1000),
            pricing.number<uint16_t>("perfect_sale_percent", 1, 1000)};
    result.catalog.seeds =
            readPrices(section.section("seeds"), "market.seeds", farm_products::CROP_SEEDS);
    constexpr std::array minerals{ItemId::Coal, ItemId::Lapis, ItemId::Silver, ItemId::Gold};
    result.catalog.minerals = readPrices(section.section("minerals"), "market.minerals", minerals);
    const auto robin = section.section("robin");
    for (const auto& node: robin.array("products")) {
        const auto path = "market.robin.products[" +
                          std::to_string(result.catalog.robin.products.size()) + "]";
        const Section entry(toml_helpers::tableAt(&node, path), path);
        result.catalog.robin.products.push_back(
                {entry.item("item"), entry.number<uint32_t>("price"), entry.flag("rotates")});
    }
    result.catalog.robin.dailyRotationCount =
            robin.number<uint8_t>("daily_rotation_count", 0, result.catalog.robin.products.size());
    result.catalog.robin.validate();
    return result;
}

CommunityConfig readCommunity(const Section& section) {
    CommunityConfig result;
    result.requirements.coins = section.number<uint32_t>("money_required", 1);
    const auto seeds = section.section("seed_rewards");
    for (const auto seed: farm_products::CROP_SEEDS) {
        const auto name = shop_products::name(seed);
        if (seeds.entries().contains(name))
            result.rewards.seedRewards.emplace(seed, seeds.number<uint16_t>(name, 1));
    }
    if (result.rewards.seedRewards.size() != seeds.entries().size())
        toml_helpers::invalid("community.seed_rewards", "unknown seed");
    result.rewards.metalGoldReward = section.number<uint32_t>("metal_gold_reward");
    result.rewards.cowReward = section.number<uint8_t>("cow_reward");
    result.rewards.chickenReward = section.number<uint8_t>("chicken_reward");
    result.rewards.combatBonusPercent = section.number<uint8_t>("combat_bonus_percent");
    const auto quality = shop_products::quality(section.string("crop_min_quality"));
    if (!quality)
        toml_helpers::invalid("community.crop_min_quality", "unknown quality");
    result.requirements.cropMinQuality = *quality;
    const auto combat = section.section("combat");
    result.combatGoals = {
            combat.number<uint8_t>("consecutive_skeleton_rooms", 1, DUNGEON_ROOM_COUNT),
            combat.number<uint8_t>("vampires_from_pair", 1, 2),
            combat.number<uint16_t>("orcs_from_group", 1, EnemyConfig::MAX_ENEMIES_PER_ROOM)};
    const auto requirements = section.section("requirements");
    for (const auto item: community_bundle::requiredItems)
        result.requirements.items.emplace(
                item, requirements.number<uint32_t>(shop_products::name(item), 1));
    result.requirements.validate();
    result.rewards.validate();
    return result;
}
}  // namespace

GameConfig gameplay_toml::readFile(const std::filesystem::path& path) {
    try {
        const auto data = toml::parse_file(path.string());
        const Section root(data);
        const auto day = root.section("day");
        const auto dayDuration = day.number<uint32_t>("duration_ms", 6);
        GameConfig config;
        const auto player = root.section("player");
        config.player = readPlayer(player);
        config.worldInteractions = readWorldInteractions(player.section("interactions"));
        config.day = {
                std::chrono::milliseconds{dayDuration},
                day.number<uint16_t>("clock_span_minutes", 1, game_time::MINUTES_PER_24_HOURS)};
        config.dungeon = readDungeon(root.section("dungeon"));
        config.farm = readFarm(root.section("farm"), config.day.duration);
        config.market = readMarket(root.section("market"));
        config.community = readCommunity(root.section("community"));
        if (config.community.combatGoals.orcsFromGroup > config.dungeon.enemies.spawn.orcGroupMax)
            toml_helpers::invalid("community.combat.orcs_from_group",
                                  "exceeds dungeon.enemies.spawn.orc_group_max");
        return config;
    } catch (const std::exception& error) {
        throw std::runtime_error(path.string() + ": " + error.what());
    }
}
