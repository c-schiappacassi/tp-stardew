#pragma once

#include <cstdint>

#include "../position.h"
#include "../protocol_types.h"

struct FurnitureData {
    uint32_t id = 0;
    Position pos{0, 0};
    FurnitureId type = FurnitureId::Chair;
    Direction dir = Direction::Down;
};
