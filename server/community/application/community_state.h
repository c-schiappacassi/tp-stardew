#pragma once

#include <string>

#include "community_rewards.h"

#include <utility>
#include "dtos/community_dtos.h"
#include "protocol_types.h"
#include "position.h"
#include "game_time.h"

class PlayerSnapshot;

class CommunityState {
    const CommunityCenter& center;
    const CommunityRewards& rewards;

    CommunityRewardData rewardFor(CommunityBundle bundle) const;

public:
    CommunityState(const CommunityCenter& center, const CommunityRewards& rewards);
    CommunityStateData forPlayer(const PlayerSnapshot& player, const std::string& name, bool actionsBlocked) const;
};
