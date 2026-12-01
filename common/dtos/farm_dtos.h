#pragma once

#include <cstdint>
#include <vector>

#include "../position.h"
#include "../protocol_types.h"

#include "furniture_dtos.h"
#include "loot_dtos.h"

struct CropData {
    uint32_t id = 0;
    Position pos{0, 0};
    CropType type = CropType::Strawberry;
    CropState state = CropState::JustPlanted;
    bool wattered = false;
};

struct AnimalData {
    uint32_t id = 0;
    Position pos{0, 0};
    Direction dir{Direction::None};
    AnimalType type = AnimalType::BrownCow;
    AnimalState state = AnimalState::Idle;
    bool needs_interaction = false;
};

struct FarmData {
    std::vector<CropData> crops;
    std::vector<AnimalData> animals;
    std::vector<Position> tilledSoil;
    std::vector<FurnitureData> furniture;
    std::vector<LootData> loot;
};
