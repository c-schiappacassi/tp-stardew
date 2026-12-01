#pragma once

#include <string>
#include <utility>

#include "dtos/community_dtos.h"

#include "community_rewards.h"
#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class PlayerSnapshot;

class CommunityState {
    const CommunityCenter& center;
    const CommunityRewards& rewards;

    CommunityRewardData rewardFor(CommunityBundle bundle) const;

public:
    CommunityState(const CommunityCenter& center, const CommunityRewards& rewards);
    CommunityStateData forPlayer(const PlayerSnapshot& player, const std::string& name,
                                 bool actionsBlocked) const;
};
