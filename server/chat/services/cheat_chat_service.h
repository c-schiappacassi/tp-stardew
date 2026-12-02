#pragma once

#include <cstdint>
#include <vector>

#include "chat/chat_types.h"
#include "dtos/player_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class CheatChatService {
public:
    virtual ~CheatChatService() = default;

    virtual std::vector<ChatMessageData> execute(const ChatCommandContext& context,
                                                 const CheatCommand& command) = 0;

    virtual void onDisconnect(uint16_t) noexcept {}
};
