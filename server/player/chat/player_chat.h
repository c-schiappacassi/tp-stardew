#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "chat/chat_types.h"

#include "player_gifts.h"
#include "protocol_types.h"

class PlayerManager;
class PlayerRecord;
class PlayerRoster;
struct DonateDTO;

class PlayerChat {
private:
    PlayerManager& manager;
    ChatServices services;
    PlayerGifts gifts;

    static void reply(PlayerRecord& sender, const std::string& text);
    static void privateMessage(PlayerRoster& players, PlayerRecord& sender,
                               const std::string& text);
    void command(PlayerRoster& players, PlayerRecord& sender, const std::string& text,
                 bool actionsBlocked);
    void listCheats(PlayerRecord& sender) const;

public:
    static constexpr std::size_t MAX_LENGTH = 100;

    PlayerChat(PlayerManager& manager, uint16_t giftRange, ChatServices services = {});
    bool interact(PlayerRecord& sender, Direction direction) const;
    void onDisconnect(uint16_t playerId) noexcept;
    void clearGifts() noexcept;
    void collectCommunityRewards(PlayerRecord& player, bool actionsBlocked = false) const;
    void donate(PlayerRecord& player, const DonateDTO& command, bool actionsBlocked) const;
    void handle(PlayerRoster& players, uint16_t senderId, const std::string& text,
                bool actionsBlocked = false);
};
