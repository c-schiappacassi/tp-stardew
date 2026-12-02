#pragma once

#include <cstdint>
#include <vector>

#include "../position.h"
#include "../protocol_types.h"

#include "loot_dtos.h"

struct EnemyData {
    uint32_t id = 0;
    Position pos{0, 0};
    Direction dir{Direction::None};
    EnemyType type = EnemyType::Skeleton;
    EnemyState state = EnemyState::Idle;
};

struct EnemySnapshot: EnemyData {
    uint16_t health = 0;
    uint16_t maxHealth = 0;
    bool frenzied = false;
    uint32_t action = 0;
};

struct ProjectileData {
    uint32_t id = 0;
    Position pos{0, 0};
    FlameType type = FlameType::Blue;
};

struct TrapData {
    uint32_t id = 0;
    Position pos{0, 0};
    Direction dir = Direction::Down;
    TrapType type = TrapType::Spikes;
    TrapState state = TrapState::Inactive;
    uint16_t range = 0;
};

struct CombatProgressData {
    bool skeletons = false;
    bool vampires = false;
    bool orcs = false;
    bool skull = false;
};

struct DungeonCombatData {
    uint32_t visitId = 0;
    uint8_t room = 0;
    std::vector<EnemySnapshot> enemies;
    std::vector<ProjectileData> projectiles;
    std::vector<TrapData> traps;
    std::vector<LootData> loot;
};
