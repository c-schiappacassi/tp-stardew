#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "../protocol_types.h"

#include "combat_dtos.h"
#include "inventory_dtos.h"

struct CommunityRequirementData {
    ItemId item = ItemId::Potato;
    uint32_t donated = 0;
    uint32_t required = 0;
    Quality minimumQuality = Quality::None;
};

struct CommunityRewardData {
    std::vector<Stack> items;
    uint32_t coins = 0;
    uint8_t cows = 0;
    uint8_t chickens = 0;
    uint8_t statsBonusPercent = 0;
    bool marketDiscountNextDay = false;
};

struct CommunityBundleData {
    CommunityBundle id = CommunityBundle::Crops;
    bool completed = false;
    bool rewardGranted = false;
    std::vector<CommunityRequirementData> items;
    CommunityRewardData reward;
};

struct CommunityDonationReceipt {
    uint32_t requestId = 0;
    DonationKind kind = DonationKind::Item;
    uint8_t slot = 0;
    CommunityDonationError error = CommunityDonationError::None;
    uint32_t accepted = 0;
};

struct CommunityStateData {
    bool available = false;
    bool insideCenter = false;
    bool canDonate = false;
    bool completed = false;
    MarketDiscount discount = MarketDiscount::None;
    std::vector<CommunityBundleData> bundles;
    uint32_t coinsDonated = 0;
    uint32_t coinsRequired = 0;
    CombatProgressData combat;
    std::vector<Stack> pendingItems;
    uint64_t pendingCoins = 0;
    std::optional<CommunityDonationReceipt> lastDonation;
};
