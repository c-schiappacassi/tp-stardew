#include "chest_manager.h"

#include <limits>

#include "entities/furniture_manager.h"
#include "entities/placement/placement_reservation.h"

bool ChestManager::place(EntityId id, const Position& position, Placement& placement,
                         const std::map<uint8_t, Stack>& items) {
    if (id == 0 || placement.contains(id) || position.getX() < 0 || position.getY() <= 0 ||
        position.getX() > std::numeric_limits<uint16_t>::max() ||
        position.getY() > std::numeric_limits<uint16_t>::max())
        return false;
    const Chest chest{id, position, items};
    const auto& definition = FurnitureManager::definitionFor(FurnitureId::Chest, Direction::None);
    PlacementReservation reservation{placement, id, position, definition.collision,
                                     definition.blocksMovement};
    if (!reservation.isReserved() || !chests.emplace(id, chest).second)
        return false;
    reservation.commit();
    return true;
}

bool ChestManager::removeEmpty(EntityId id, Placement& placement) {
    const auto it = chests.find(id);
    if (it == chests.end() || !it->second.isEmpty())
        return false;
    placement.release(id);
    chests.erase(it);
    return true;
}

const Chest* ChestManager::find(EntityId id) const {
    const auto it = chests.find(id);
    if (it == chests.end()) {
        return nullptr;
    }
    return &it->second;
}

std::optional<ChestSnapshot> ChestManager::snapshot(EntityId id) const {
    const auto* chest = find(id);
    if (chest) {
        return std::optional<ChestSnapshot>{chest->snapshot()};
    }
    return std::nullopt;
}

bool ChestManager::apply(EntityId id, PlayerManager& players, uint16_t playerId,
                         const ChestAction& action) {
    const auto it = chests.find(id);
    return it != chests.end() && commands.apply(it->second, players, playerId, action);
}

const std::map<EntityId, Chest>& ChestManager::getChests() const { return chests; }

std::vector<FurnitureData> ChestManager::furnitureData() const {
    std::vector<FurnitureData> result;
    result.reserve(chests.size());
    for (const auto& [id, chest]: chests) result.push_back(chest.getPublicData());
    return result;
}

std::map<uint32_t, std::map<uint8_t, Stack>> ChestManager::inventories() const {
    std::map<uint32_t, std::map<uint8_t, Stack>> result;
    for (const auto& [id, chest]: chests) result.emplace(id, chest.getInventory().getItems());
    return result;
}
