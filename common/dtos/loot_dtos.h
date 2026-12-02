#pragma once

#include <cstdint>

#include "../position.h"
#include "../protocol_types.h"

struct LootData {
    uint32_t id = 0;
    Position pos{0, 0};
    ItemId item = ItemId::Silver;
    uint32_t quantity = 1;
    Quality quality = Quality::None;
    LootKind kind = LootKind::Item;
};
