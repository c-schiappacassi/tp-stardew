#include "community_center.h"

#include <algorithm>
#include <stdexcept>

#include "server_constants.h"

CommunityCenter::CommunityCenter(const CommunityRequirements& config): config(config) {
    config.validate();
    for (const auto& [item, quantity]: config.items) progress.donations.emplace(item, 0);
}

const CommunityRequirements& CommunityCenter::requirements() const { return config; }
const CommunityProgress& CommunityCenter::getProgress() const { return progress; }
uint64_t CommunityCenter::getRevision() const { return revision; }
bool CommunityCenter::isComplete(CommunityBundle bundle) const {
    return progress.completed.contains(bundle);
}
bool CommunityCenter::finished() const {
    return progress.completed.size() == community_bundle::all.size();
}

uint32_t CommunityCenter::remaining(ItemId item) const {
    const auto bundle = community_bundle::forItem(item);
    if (!bundle || isComplete(*bundle))
        return 0;
    const auto required = config.items.at(item);
    return required - std::min(required, progress.donations.at(item));
}

uint32_t CommunityCenter::remainingCoins() const {
    if (isComplete(CommunityBundle::Money)) {
        return 0;
    }
    return config.coins - std::min(config.coins, progress.coins);
}

void CommunityCenter::donate(ItemId item, uint32_t quantity) {
    if (quantity == 0 || quantity > remaining(item))
        throw std::invalid_argument(server_constants::INVALID_ITEM_DONATION);
    progress.donations.at(item) += quantity;
    checkBundles();
    ++revision;
}

void CommunityCenter::donateCoins(uint32_t quantity) {
    if (quantity == 0 || quantity > remainingCoins())
        throw std::invalid_argument(server_constants::INVALID_COIN_DONATION);
    progress.coins += quantity;
    checkBundles();
    ++revision;
}

void CommunityCenter::observeCombat(const CombatProgressData& combat) {
    const auto& current = progress.combat;
    if ((!combat.skeletons || current.skeletons) && (!combat.vampires || current.vampires) &&
        (!combat.orcs || current.orcs) && (!combat.skull || current.skull))
        return;
    progress.combat.skeletons = progress.combat.skeletons || combat.skeletons;
    progress.combat.vampires = progress.combat.vampires || combat.vampires;
    progress.combat.orcs = progress.combat.orcs || combat.orcs;
    progress.combat.skull = progress.combat.skull || combat.skull;
    checkBundles();
    ++revision;
}

void CommunityCenter::checkBundles() {
    for (const auto bundle:
         {CommunityBundle::Crops, CommunityBundle::Metals, CommunityBundle::Animals}) {
        const bool ready =
                std::all_of(config.items.begin(), config.items.end(), [&](const auto& requirement) {
                    return community_bundle::forItem(requirement.first) != bundle ||
                           progress.donations.at(requirement.first) >= requirement.second;
                });
        if (ready)
            progress.completed.insert(bundle);
    }
    if (progress.coins >= config.coins)
        progress.completed.insert(CommunityBundle::Money);
    const auto& combat = progress.combat;
    if (combat.skeletons && combat.vampires && combat.orcs && combat.skull) {
        progress.completed.insert(CommunityBundle::Combat);
    }
}

void CommunityCenter::complete(CommunityBundle bundle) {
    if (std::find(community_bundle::all.begin(), community_bundle::all.end(), bundle) ==
        community_bundle::all.end()) {
        throw std::invalid_argument(server_constants::UNKNOWN_COMMUNITY_BUNDLE);
    }
    if (isComplete(bundle))
        return;
    for (auto& [item, quantity]: progress.donations) {
        if (community_bundle::forItem(item) == bundle)
            quantity = config.items.at(item);
    }
    if (bundle == CommunityBundle::Combat)
        progress.combat = {true, true, true, true};
    if (bundle == CommunityBundle::Money)
        progress.coins = config.coins;
    checkBundles();
    ++revision;
}

void CommunityCenter::validate(const CommunityProgress& saved) const {
    if (saved.donations.size() != config.items.size()) {
        throw std::invalid_argument(server_constants::INVALID_SAVED_COMMUNITY_PROGRESS);
    }
    for (const auto& [item, required]: config.items) {
        if (!saved.donations.contains(item)) {
            throw std::invalid_argument(server_constants::INVALID_SAVED_DONATION);
        }
    }
    const auto& combat = saved.combat;
    const bool combatComplete = combat.skeletons && combat.vampires && combat.orcs && combat.skull;
    if (combatComplete != saved.completed.contains(CommunityBundle::Combat))
        throw std::invalid_argument(server_constants::INCONSISTENT_SAVED_BUNDLES);
}

void CommunityCenter::restore(const CommunityProgress& saved) {
    validate(saved);
    progress = saved;
    checkBundles();
    ++revision;
}
