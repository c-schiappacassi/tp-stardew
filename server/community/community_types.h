#pragma once

#include <cstdint>
#include <map>
#include <set>

#include "community/domain/community_bundle.h"
#include "dtos/combat_dtos.h"
#include "dungeon/dungeon_types.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

struct CommunityPlayerRewards {
    std::set<CommunityBundle> granted;
    std::map<ItemId, uint16_t> pendingSeeds;
    uint64_t pendingCoins = 0;
};

struct CommunityRewardDelivery {
    std::set<CommunityBundle> unlocked;
    std::map<ItemId, uint16_t> seeds;
    uint32_t coins = 0;
};

struct CommunityDonationResult {
    CommunityDonationError error = CommunityDonationError::None;
    uint32_t amount = 0;
};

struct CommunityProgress {
    std::map<ItemId, uint32_t> donations;
    uint32_t coins = 0;
    CombatProgressData combat;
    std::set<CommunityBundle> completed;
};

struct CommunityRequirements {
    std::map<ItemId, uint32_t> items;
    uint32_t coins{};
    Quality cropMinQuality{};

    void validate() const;
};

struct CommunityRewardConfig {
    std::map<ItemId, uint16_t> seedRewards;
    uint32_t metalGoldReward{};
    uint8_t cowReward{};
    uint8_t chickenReward{};
    uint8_t combatBonusPercent{};
    void validate() const;
};

struct CommunityConfig {
    CommunityRequirements requirements;
    CommunityRewardConfig rewards;
    CombatGoals combatGoals;
};
