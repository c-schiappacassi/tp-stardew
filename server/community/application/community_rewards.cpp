#include "community_rewards.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

#include "commerce/commerce_manager.h"
#include "farm/farm_product.h"
#include "player/player_manager.h"
#include "world/world_manager.h"

#include "server_constants.h"

CommunityRewards::CommunityRewards(const CommunityCenter& center,
                                   const CommunityRewardConfig& config, WorldManager& world,
                                   CommerceManager& commerce):
        center(center), config(config), world(world), commerce(commerce) {
    config.validate();
}

const CommunityRewardConfig& CommunityRewards::rewardConfig() const { return config; }

void CommunityRewards::updateMarket() {
    if (center.isComplete(CommunityBundle::Money) && !marketRewardScheduled) {
        commerce.scheduleDiscount();
        marketRewardScheduled = true;
        ++revision;
    }
}

uint64_t CommunityRewards::grantAnimals(AnimalSpecies species, uint16_t quantity) {
    const auto price = world.animalBasePrice(species);
    if (!price)
        return 0;
    uint64_t coins = 0;
    for (uint16_t i = 0; i < quantity; ++i) {
        if (!world.buyAnimals(species, 1))
            coins += *price;
    }
    return coins;
}

void CommunityRewards::unlock(PlayerManager& playerManager, uint16_t playerId,
                              CommunityBundle bundle, CommunityPlayerRewards& rewards) {
    switch (bundle) {
        case CommunityBundle::Crops:
            rewards.pendingSeeds = config.seedRewards;
            break;
        case CommunityBundle::Metals:
            rewards.pendingCoins += config.metalGoldReward;
            break;
        case CommunityBundle::Animals:
            rewards.pendingCoins += grantAnimals(AnimalSpecies::Cow, config.cowReward);
            rewards.pendingCoins += grantAnimals(AnimalSpecies::Chicken, config.chickenReward);
            break;
        case CommunityBundle::Combat:
            playerManager.apply(playerId,
                                player_action::ApplyCombatBonus{config.combatBonusPercent});
            break;
        case CommunityBundle::Money:
            break;
    }
    rewards.granted.insert(bundle);
}

CommunityRewardDelivery CommunityRewards::collect(PlayerManager& playerManager, uint16_t playerId,
                                                  const std::string& name) {
    auto& rewards = players[name];
    CommunityRewardDelivery delivery;
    for (const auto bundle: community_bundle::all) {
        if (!center.isComplete(bundle) || rewards.granted.contains(bundle))
            continue;
        unlock(playerManager, playerId, bundle, rewards);
        delivery.unlocked.insert(bundle);
    }
    const auto coins = static_cast<uint32_t>(
            std::min<uint64_t>(rewards.pendingCoins, std::numeric_limits<uint32_t>::max()));
    delivery.coins = playerManager.apply(playerId, player_action::AddGold{coins}).amount;
    rewards.pendingCoins -= delivery.coins;
    for (auto& [seed, pending]: rewards.pendingSeeds) {
        if (pending == 0)
            continue;
        const auto received =
                playerManager
                        .apply(playerId, player_action::AddItemUpTo{{seed, pending, Quality::None}})
                        .amount;
        pending -= received;
        if (received != 0)
            delivery.seeds.emplace(seed, received);
    }
    if (!delivery.unlocked.empty() || !delivery.seeds.empty() || delivery.coins != 0)
        ++revision;
    return delivery;
}

CommunityPlayerRewards CommunityRewards::pendingFor(const std::string& name) const {
    const auto found = players.find(name);
    if (found == players.end()) {
        return CommunityPlayerRewards{};
    }
    return found->second;
}

const std::map<std::string, CommunityPlayerRewards>& CommunityRewards::getPlayers() const {
    return players;
}
MarketDiscount CommunityRewards::discountState() const { return commerce.discountState(); }
uint64_t CommunityRewards::getRevision() const { return revision; }

void CommunityRewards::validate(const std::map<std::string, CommunityPlayerRewards>& saved,
                                const CommunityProgress& progress, MarketDiscount discount) const {
    if (discount > MarketDiscount::Active ||
        (discount != MarketDiscount::None &&
         !progress.completed.contains(CommunityBundle::Money))) {
        throw std::invalid_argument(server_constants::INVALID_SAVED_MARKET_DISCOUNT);
    }
    for (const auto& [name, rewards]: saved) {
        if (!std::all_of(rewards.granted.begin(), rewards.granted.end(),
                         [&progress](auto bundle) { return progress.completed.contains(bundle); }))
            throw std::invalid_argument(server_constants::INVALID_GRANTED_REWARD);
        for (const auto& [seed, pending]: rewards.pendingSeeds) {
            const auto& seeds = farm_products::CROP_SEEDS;
            if (std::find(seeds.begin(), seeds.end(), seed) == seeds.end() ||
                (pending != 0 && !rewards.granted.contains(CommunityBundle::Crops))) {
                throw std::invalid_argument(server_constants::INVALID_PENDING_SEEDS);
            }
        }
        uint64_t maximumCoins = 0;
        if (rewards.granted.contains(CommunityBundle::Metals)) {
            maximumCoins = std::numeric_limits<uint32_t>::max();
        }
        if (rewards.granted.contains(CommunityBundle::Animals)) {
            maximumCoins += uint64_t{2} * std::numeric_limits<uint8_t>::max() *
                            std::numeric_limits<uint32_t>::max();
        }
        if (rewards.pendingCoins > maximumCoins)
            throw std::invalid_argument(server_constants::INVALID_PENDING_COINS);
    }
}

void CommunityRewards::restore(std::map<std::string, CommunityPlayerRewards> saved,
                               MarketDiscount discount, bool moneyWasCompleted) {
    validate(saved, center.getProgress(), discount);
    players = std::move(saved);
    marketRewardScheduled = moneyWasCompleted;
    commerce.restoreDiscount(discount);
    updateMarket();
    ++revision;
}
