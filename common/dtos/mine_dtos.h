#pragma once

#include <cstdint>
#include <vector>

#include "../position.h"
#include "../protocol_types.h"

#include "combat_dtos.h"
#include "furniture_dtos.h"

struct MineralData {
    uint32_t id = 0;
    Position pos{0, 0};
    ResourceType type = ResourceType::CoalRock;
    MineralState state = MineralState::Intact;
    uint16_t health = 0;
};

struct LevelData {
    Position entry{0, 0};
    Position exit{0, 0};
    std::vector<MineralData> minerals;
    DungeonCombatData combat;
    std::vector<FurnitureData> furniture;
};

struct MineData {
    uint8_t current_level = 0;
    LevelData current_level_data;
};
