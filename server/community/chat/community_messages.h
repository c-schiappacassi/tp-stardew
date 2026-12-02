#pragma once

#include <optional>
#include <string>
#include <vector>

#include "community/community_types.h"
#include "community/domain/community_center.h"
#include "dtos/player_dtos.h"

class CommunityMessages {
public:
    static ChatMessageData message(const std::string& text);
    static std::vector<ChatMessageData> status(const CommunityCenter& center,
                                               const CommunityRewardConfig& rewards,
                                               const CombatGoals& combatGoals,
                                               const std::string& name);
    static ChatMessageData donation(const CommunityCenter& center,
                                    const CommunityDonationResult& result,
                                    std::optional<ItemId> item = std::nullopt);
    static std::vector<ChatMessageData> delivery(const CommunityRewardDelivery& received);
    static std::vector<ChatMessageData> pending(const CommunityPlayerRewards& rewards);
};
