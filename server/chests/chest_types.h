#pragma once

#include <cstdint>
#include <map>
#include <variant>

#include "dtos/inventory_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

struct ChestSpawn {
    Position base;
    std::map<uint8_t, Stack> items;
};

namespace chest_action {
struct Deposit {
    uint8_t slot;
    uint16_t quantity;
};
struct Withdraw {
    uint8_t slot;
    uint16_t quantity;
};
}  // namespace chest_action

using ChestAction = std::variant<chest_action::Deposit, chest_action::Withdraw>;
