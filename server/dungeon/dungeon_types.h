#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

#include "chests/chest_types.h"
#include "common/map/map_rules.h"
#include "dtos/combat_dtos.h"
#include "dtos/inventory_dtos.h"
#include "entities/collision_box.h"
#include "world/zone_map.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

// Mining
struct MiningResult {
    bool acted = false;
    bool droppedSilver = false;
};

// Enemy Definitions & Combat Config
struct EnemyDefinition {
    uint16_t health{};
    uint16_t damage{};
    uint16_t speed{};
    uint16_t range{};
    uint32_t attackMs{};
    uint32_t attackAnimationMs{};
    uint16_t frenzyDamagePercent{};
    uint16_t frenzySpeedPercent{};
};

namespace dungeon_enemies {
std::span<const std::pair<EnemyType, std::string_view>> types();

inline constexpr uint32_t scaledDamage(uint16_t damage, uint16_t percent) {
    return static_cast<uint32_t>(damage) * percent / 100;
}
}  // namespace dungeon_enemies

struct EnemySpawnConfig {
    std::map<EnemyType, EnemyDefinition> definitions;
    CollisionBox collision{0, 0};
    uint16_t spawnSafetyRange{};
    uint8_t skeletonsPerRoom{};
    uint8_t orcGroupEvery{};
    uint16_t orcGroupMin{};
    uint16_t orcGroupMax{};
    uint8_t vampirePairEvery{};
    uint8_t skullEvery{};
    uint16_t maxEnemiesPerRoom{};
};

struct DungeonTrapConfig {
    CollisionBox spikeCollision{0, 0};
    CollisionBox wallFlameCollision{0, 0};
    uint32_t inactiveMs{};
    uint32_t warningMs{};
    uint32_t activeMs{};
    uint32_t hitMs{};
    uint16_t damage{};
    uint16_t wallFlameRange{};
    uint8_t spikesPerRoom{};
    uint8_t wallFlamesPerRoom{};
};

struct EnemyDeathConfig {
    uint32_t skeletonReviveMs{};
    uint32_t corpseMs{};
};

struct EnemyConfig {
    static constexpr uint16_t MAX_ENEMIES_PER_ROOM = 256;
    static constexpr uint16_t MAX_TRAPS_PER_ROOM = 256;
    static constexpr uint16_t MAX_PROJECTILES_PER_ROOM = 128;
    static constexpr uint16_t MAX_VAMPIRE_FRENZY_SPEED_PERCENT = 1000;
    static constexpr uint16_t MIN_FLAME_SPEED = 2;

    EnemySpawnConfig spawn;
    DungeonTrapConfig traps;
    EnemyDeathConfig death;
    uint32_t vampireReviveMs{};
    uint16_t bloodRadius{};
    uint16_t flameSpeed{};
    uint32_t flameLifetimeMs{};
    uint16_t maxProjectilesPerRoom{};
    uint8_t greenFlameChance{};
    uint8_t greenFlameSpeedPercent{};
    uint16_t greenFlameDamagePercent{};
    uint16_t orcAmbushMin{};
    uint8_t orcSilverChance{};
    uint16_t orcSilverQuantity{};
    uint8_t miningAmbushChance{};
    uint8_t goldChance{};
    uint16_t goldMin{};
    uint16_t goldMax{};

    void validate() const;
};

struct CombatGoals {
    uint8_t consecutiveSkeletonRooms{};
    uint8_t vampiresFromPair{};
    uint16_t orcsFromGroup{};
};

// Entrance & Room Passages
struct DungeonEntrance {
    Zone zone = Zone::Farm;
    Position position{0, 0};
    Position returnPosition{0, 0};
    ZoneMap terrain;
};

struct DungeonRoomPassages {
    Position entry{0, 0};
    Position exit{0, 0};
    std::optional<Position> nextRoom;
    std::vector<Position> extraExits;
};

// Room Layout
struct DungeonRoomLayout {
    ZoneMap terrain;
    DungeonRoomPassages passages;
    std::vector<Position> reservedPositions;
    std::vector<TrapData> traps;
    std::vector<ChestSpawn> chests;
};

// Dungeon Config & Minerals
inline constexpr uint8_t DUNGEON_ROOM_COUNT = map_rules::MINE_LEVEL_COUNT;

struct MineralDefinition {
    ResourceType type;
    uint16_t hitsToBreak;
    uint16_t spawnWeight;
    uint8_t firstRoom;
    Stack reward;
    uint8_t rewardChance;
};

struct ChestLootStack {
    std::vector<ItemId> items;
    uint16_t minQuantity;
    uint16_t maxQuantity;
};

struct DungeonConfig {
    EnemyConfig enemies;
    std::vector<MineralDefinition> minerals;
    uint16_t miningRange{};
    uint8_t mineralDensityPercent{};
    std::map<uint8_t, uint8_t> mineralDensityByRoom;
    std::vector<ChestLootStack> chestLoot;
};
