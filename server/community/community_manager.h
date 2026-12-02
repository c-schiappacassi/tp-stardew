#pragma once

#include <memory>

#include "community/application/community_rewards.h"
#include "community/domain/community_center.h"
#include "dtos/community_dtos.h"
#include "persistence/community_center/community_save_data.h"

class CommerceManager;
class CommunityChatService;
class PlayerManager;
class WorldManager;

class CommunityManager {
private:
    CommunityCenter center;
    CommunityRewards rewards;
    std::shared_ptr<CommunityChatService> chat;
    bool completionHandled = false;

public:
    CommunityManager(const CommunityConfig& config, WorldManager& world, CommerceManager& commerce);

    CommunityManager(const CommunityManager&) = delete;
    CommunityManager& operator=(const CommunityManager&) = delete;

    std::shared_ptr<CommunityChatService> chatService() const;
    bool finished() const;
    bool update(const CombatProgressData& combat, PlayerManager& players);
    CommunitySaveData save() const;
    void restore(const CommunitySaveData& saved);
};
