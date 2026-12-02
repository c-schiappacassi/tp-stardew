#include "community_state.h"

#include <utility>

#include "player/queries/player_snapshot.h"

#include "community_donations.h"

CommunityState::CommunityState(const CommunityCenter& center, const CommunityRewards& rewards):
        center(center), rewards(rewards) {}

CommunityRewardData CommunityState::rewardFor(CommunityBundle bundle) const {
    CommunityRewardData reward;
    const auto& config = rewards.rewardConfig();
    switch (bundle) {
        case CommunityBundle::Crops:
            for (const auto& [seed, quantity]: config.seedRewards) {
                reward.items.push_back({seed, quantity, Quality::None});
            }
            break;
        case CommunityBundle::Metals:
            reward.coins = config.metalGoldReward;
            break;
        case CommunityBundle::Animals:
            reward.cows = config.cowReward;
            reward.chickens = config.chickenReward;
            break;
        case CommunityBundle::Combat:
            reward.statsBonusPercent = config.combatBonusPercent;
            break;
        case CommunityBundle::Money:
            reward.marketDiscountNextDay = true;
            break;
    }
    return reward;
}

CommunityStateData CommunityState::forPlayer(const PlayerSnapshot& player, const std::string& name,
                                             bool actionsBlocked) const {
    CommunityStateData state;
    state.available = true;
    state.insideCenter = CommunityDonations::isInsideCenter(player);
    state.completed = center.finished();
    state.canDonate = state.insideCenter && player.canAct() && !actionsBlocked && !state.completed;
    state.discount = rewards.discountState();
    const auto& progress = center.getProgress();
    const auto personal = rewards.pendingFor(name);
    state.coinsDonated = progress.coins;
    state.coinsRequired = center.requirements().coins;
    state.combat = progress.combat;
    state.pendingCoins = personal.pendingCoins;
    for (const auto& [seed, amount]: personal.pendingSeeds) {
        if (amount != 0)
            state.pendingItems.push_back({seed, amount, Quality::None});
    }
    for (const auto bundle: community_bundle::all) {
        CommunityBundleData entry;
        entry.id = bundle;
        entry.completed = center.isComplete(bundle);
        entry.rewardGranted = personal.granted.contains(bundle);
        entry.reward = rewardFor(bundle);
        auto quality = Quality::None;
        if (bundle == CommunityBundle::Crops) {
            quality = center.requirements().cropMinQuality;
        }
        for (const auto& [item, required]: center.requirements().items) {
            if (community_bundle::forItem(item) == bundle) {
                entry.items.push_back({item, progress.donations.at(item), required, quality});
            }
        }
        state.bundles.push_back(std::move(entry));
    }
    return state;
}
