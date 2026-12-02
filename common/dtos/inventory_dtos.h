#pragma once

#include <cstdint>
#include <map>

#include "../protocol_types.h"

struct Stack {
    ItemId item_id;
    uint16_t quantity;
    Quality qual;
};

struct OpenChestData {
    uint32_t id = 0;
    uint8_t capacity = 0;
    std::map<uint8_t, Stack> items;
};
