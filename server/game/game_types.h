#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "dtos/command_dtos.h"
#include "dtos/map_dtos.h"
#include "dtos/player_dtos.h"
#include "dtos/response_dtos.h"
#include "protocol_types.h"
#include "position.h"
#include "game_time.h"
#include "queue.h"

struct PlayerCommand {
    uint16_t playerId = 0;
    std::shared_ptr<CommandDTO> command;
};

using PlayerRegistration = std::function<void(const PlayerDataLocal&)>;
using OutQueue = Queue<ServerStatus>;

enum class CommandSubmission {
    Enqueued,
    GameNotFound,
    GameClosed
};

struct GameSession {
    ServerStatus status;
    std::string gameId;
    std::string userName;
    uint16_t playerId = 0;
    uint8_t worldId = 0;
    std::shared_ptr<const ConstMapData> map;
};
