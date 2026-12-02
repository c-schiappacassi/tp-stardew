#pragma once

#include <map>
#include <optional>
#include <vector>

#include "commands/chest_commands.h"
#include "entities/placement/placement.h"

#include "chest.h"

class EntityIdGenerator;

class ChestManager {
private:
    std::map<EntityId, Chest> chests;
    ChestCommands commands;

public:
    bool place(EntityId id, const Position& position, Placement& placement,
               const std::map<uint8_t, Stack>& items = {});
    bool removeEmpty(EntityId id, Placement& placement);
    const Chest* find(EntityId id) const;
    std::optional<ChestSnapshot> snapshot(EntityId id) const;
    bool apply(EntityId id, PlayerManager& players, uint16_t playerId, const ChestAction& action);
    const std::map<EntityId, Chest>& getChests() const;
    std::vector<FurnitureData> furnitureData() const;
    std::map<uint32_t, std::map<uint8_t, Stack>> inventories() const;
};
