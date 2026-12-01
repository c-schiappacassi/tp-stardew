#pragma once

#include <cstdint>
#include <vector>

#include "../protocol_types.h"

#include "furniture_dtos.h"
#include "loot_dtos.h"

struct InteriorData {
    InteriorId interior_id = InteriorId::PlayerHouse;
    uint8_t house_index = 0;
    std::vector<FurnitureData> furniture;
    std::vector<LootData> loot;
};

struct InteriorLocation {
    InteriorId interior_id = InteriorId::PlayerHouse;
    uint8_t house_index = 0;

    bool operator==(const InteriorLocation&) const = default;
};
