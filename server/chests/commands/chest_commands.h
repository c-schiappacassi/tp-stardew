#pragma once

#include <cstdint>

#include "chests/chest_types.h"

class Chest;
class PlayerManager;

class ChestCommands {
private:
    static bool transfer(Chest& chest, PlayerManager& players, uint16_t playerId,
                         const chest_action::Deposit& action);
    static bool transfer(Chest& chest, PlayerManager& players, uint16_t playerId,
                         const chest_action::Withdraw& action);

public:
    static bool apply(Chest& chest, PlayerManager& players, uint16_t playerId,
                      const ChestAction& action);
};
