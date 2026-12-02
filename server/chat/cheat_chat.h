#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "services/cheat_chat_service.h"

class WorldManager;

class CheatChat final: public CheatChatService {
    WorldManager& world;
    std::function<void()> endDay;

    static std::vector<ChatMessageData> listGiveItems();

    static std::string giveItem(PlayerManager& players, uint16_t playerId,
                                const CheatCommand& command);
    std::string warp(const ChatCommandContext& context, const CheatCommand& command) const;

public:
    explicit CheatChat(WorldManager& world, std::function<void()> endDay = {});
    std::vector<ChatMessageData> execute(const ChatCommandContext& context,
                                         const CheatCommand& command) override;
};
