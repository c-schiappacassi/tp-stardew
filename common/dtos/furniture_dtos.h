#pragma once

#include <cstdint>
#include "../protocol_types.h"
#include "../position.h"

struct FurnitureData {
    uint32_t id = 0;
    Position pos{0, 0};
    FurnitureId type = FurnitureId::Chair;
    Direction dir = Direction::Down;
};
