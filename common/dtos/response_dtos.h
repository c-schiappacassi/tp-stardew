#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "../game_time.h"
#include "../protocol_types.h"

#include "game_dtos.h"
#include "player_dtos.h"

struct ServerStatus {
    StatusCode status = StatusCode::Ok;
    std::string errorMsg;
    std::string successMsg;
    std::string gameId;
    uint16_t playerId = 0;
    uint8_t worldId = 0;
    std::map<std::string, PlayerData> players;
    PlayerDataLocal localPlayer;
    bool dayEnded = false;
    bool dayConfirmationRequired = false;
    uint16_t timeOfDayMinutes = game_time::START_MINUTES;
    bool gameCompleted = false;
    uint8_t completedBundles = 0;
};

struct qtStatus {
    StatusCode status = StatusCode::Ok;
    std::string errorMsg;
    std::string successMsg;
    std::vector<GameInfoDTO> games;
};
