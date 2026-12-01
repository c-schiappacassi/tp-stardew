#pragma once

#include <cstdint>
#include <string>

#include "../protocol_types.h"

#include "player_dtos.h"

struct GameInfoDTO {
    std::string id;
    std::string farmName;
    PlayerData playerData;
    bool isMultiplayer = false;
};
