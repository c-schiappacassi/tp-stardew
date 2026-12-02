#pragma once

#include <chrono>
#include <cstdint>

#include "chests/interactions/chest_interactions.h"
#include "dungeon/dungeon_types.h"
#include "entities/entity_id.h"

#include "protocol_types.h"

class DungeonRooms;
class DungeonRoom;
class DungeonMining;
class MineralGenerator;
class DungeonCombat;
class PlayerManager;
class PlayerSnapshot;
class EntityIdGenerator;
struct ItemTransferDTO;
struct SelectItemDTO;

class DungeonInteractions {
private:
    DungeonRooms& rooms;
    DungeonMining& mining;
    MineralGenerator& generator;
    DungeonCombat& combat;
    ChestInteractions chests;

    bool completeMining(DungeonRoom& room, const MiningResult& result) const;

public:
    DungeonInteractions(DungeonRooms& rooms, DungeonMining& mining, MineralGenerator& generator,
                        DungeonCombat& combat, uint16_t chestRange);
    bool mineMineral(PlayerManager& players, uint16_t playerId, EntityId id, EntityIdGenerator& ids,
                     std::chrono::steady_clock::time_point now) const;
    bool useSelectedItem(PlayerManager& players, uint16_t playerId, Direction direction,
                         std::chrono::steady_clock::time_point now, EntityIdGenerator& ids) const;
    bool collectNearbyItems(PlayerManager& players, uint16_t playerId, uint16_t pickupRange) const;
    std::optional<OpenChestData> openChestFor(const PlayerSnapshot& player) const;
    bool depositInChest(PlayerManager& players, uint16_t playerId,
                        const ItemTransferDTO& command) const;
    bool withdrawFromChest(PlayerManager& players, uint16_t playerId,
                           const SelectItemDTO& command) const;
};
