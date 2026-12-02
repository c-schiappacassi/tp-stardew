#include <algorithm>
#include <stdexcept>

#include "community/community_types.h"
#include "farm/farm_product.h"

#include "community_bundle.h"
#include "server_constants.h"

void CommunityRequirements::validate() const {
    if (items.size() != community_bundle::requiredItems.size() || coins == 0) {
        throw std::invalid_argument(server_constants::INVALID_COMMUNITY_CENTER_CONFIGURATION);
    }
    for (const auto item: community_bundle::requiredItems) {
        const auto requirement = items.find(item);
        if (requirement == items.end() || requirement->second == 0) {
            throw std::invalid_argument(server_constants::INVALID_COMMUNITY_CENTER_REQUIREMENT);
        }
    }
}

void CommunityRewardConfig::validate() const {
    for (const auto& [seed, quantity]: seedRewards) {
        const auto& allowed = farm_products::CROP_SEEDS;
        if (quantity == 0 || std::ranges::find(allowed, seed) == allowed.end())
            throw std::invalid_argument("Invalid community center seed reward");
    }
}
