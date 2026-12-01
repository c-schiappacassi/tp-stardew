#include "room_minerals.h"

#include <utility>
#include <vector>

bool RoomMinerals::add(Mineral mineral, const ZoneMap& terrain) {
    const auto cell = terrain.baseCellAt(mineral.getPosition());
    const EntityId id = mineral.getId();

    if (!cell || !terrain.isWalkable(mineral.getCollisionBounds()) || minerals.contains(id) ||
        byCell.contains(*cell) || blocks(mineral.getCollisionBounds())) {
        return false;
    }

    const auto entry = byCell.emplace(*cell, id).first;
    try {
        minerals.emplace(id, std::move(mineral));
    } catch (...) {
        byCell.erase(entry);
        throw;
    }
    return true;
}

bool RoomMinerals::remove(EntityId id, const ZoneMap& terrain) {
    const auto it = minerals.find(id);
    if (it == minerals.end()) {
        return false;
    }

    byCell.erase(*terrain.baseCellAt(it->second.getPosition()));
    minerals.erase(it);
    return true;
}

Mineral* RoomMinerals::find(EntityId id) {
    const auto it = minerals.find(id);
    if (it == minerals.end()) {
        return nullptr;
    }
    return &it->second;
}

const Mineral* RoomMinerals::find(EntityId id) const {
    const auto it = minerals.find(id);
    if (it == minerals.end()) {
        return nullptr;
    }
    return &it->second;
}

const std::map<EntityId, Mineral>& RoomMinerals::all() const { return minerals; }

bool RoomMinerals::blocks(const CollisionBounds& bounds) const {
    for (const auto& [id, mineral]: minerals) {
        if (!mineral.isDepleted() && mineral.getCollisionBounds().intersects(bounds)) {
            return true;
        }
    }
    return false;
}

void RoomMinerals::removeBroken(const ZoneMap& terrain) {
    for (auto it = minerals.begin(); it != minerals.end();) {
        const auto current = it++;
        if (current->second.isDepleted()) {
            remove(current->first, terrain);
        }
    }
}

std::vector<MineralData> RoomMinerals::getPublicData(bool includeBroken) const {
    std::vector<MineralData> data;
    data.reserve(minerals.size());
    for (const auto& [id, mineral]: minerals) {
        if (includeBroken || !mineral.isDepleted()) {
            data.push_back(mineral.getPublicData());
        }
    }
    return data;
}
