#include "community_manager.h"

#include "community/chat/community_chat.h"
#include "persistence/community_center/community_persistence.h"
#include "player/player_manager.h"

CommunityManager::CommunityManager(const CommunityConfig& config, WorldManager& world,
                                   CommerceManager& commerce):
        center(config.requirements),
        rewards(center, config.rewards, world, commerce),
        chat(std::make_shared<CommunityChat>(center, rewards, config.combatGoals)) {}

std::shared_ptr<CommunityChatService> CommunityManager::chatService() const { return chat; }

bool CommunityManager::finished() const { return center.finished(); }

bool CommunityManager::update(const CombatProgressData& combat, PlayerManager& players) {
    center.observeCombat(combat);
    rewards.updateMarket();
    players.collectCommunityRewards();
    if (!finished() || completionHandled)
        return false;

    players.finishGame();
    completionHandled = true;
    return true;
}

CommunitySaveData CommunityManager::save() const {
    return CommunityPersistence::save(center, rewards);
}

void CommunityManager::restore(const CommunitySaveData& saved) {
    CommunityPersistence::restore(center, rewards, saved);
    completionHandled = finished();
}
