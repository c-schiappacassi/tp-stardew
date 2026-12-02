#pragma once

#include <map>
#include <string>

#include "community/community_types.h"
#include "community/domain/community_center.h"

#include "protocol_types.h"

class CommerceManager;
class PlayerManager;
class PlayerSnapshot;
class WorldManager;
enum class AnimalSpecies;

class CommunityRewards {
    const CommunityCenter& center;
    CommunityRewardConfig config;
    WorldManager& world;
    CommerceManager& commerce;
    std::map<std::string, CommunityPlayerRewards> players;
    bool marketRewardScheduled = false;
    uint64_t revision = 0;

    uint64_t grantAnimals(AnimalSpecies species, uint16_t quantity);
    void unlock(PlayerManager& playerManager, uint16_t playerId, CommunityBundle bundle,
                CommunityPlayerRewards& rewards);

public:
    CommunityRewards(const CommunityCenter& center, const CommunityRewardConfig& config,
                     WorldManager& world, CommerceManager& commerce);
    const CommunityRewardConfig& rewardConfig() const;
    void updateMarket();
    CommunityRewardDelivery collect(PlayerManager& playerManager, uint16_t playerId,
                                    const std::string& name);
    CommunityPlayerRewards pendingFor(const std::string& name) const;
    const std::map<std::string, CommunityPlayerRewards>& getPlayers() const;
    MarketDiscount discountState() const;
    uint64_t getRevision() const;

    void validate(const std::map<std::string, CommunityPlayerRewards>& saved,
                  const CommunityProgress& progress, MarketDiscount discount) const;
    void restore(std::map<std::string, CommunityPlayerRewards> saved, MarketDiscount discount,
                 bool moneyWasCompleted);
};
