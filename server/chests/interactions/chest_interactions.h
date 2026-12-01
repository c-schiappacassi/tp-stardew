#pragma once

#include <chrono>
#include <optional>

#include "dtos/command_dtos.h"
#include "dtos/inventory_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class ChestManager;
class ChestSnapshot;
class CollisionBounds;
class EntityIdGenerator;
class Placement;
class GroundItems;
class PlayerManager;
class PlayerSnapshot;
class ZoneMap;

class ChestInteractions {
private:
    static constexpr uint16_t INTERACTION_RANGE = 32;
    static constexpr uint16_t ACTION_ENERGY = 2;
    static constexpr std::chrono::milliseconds ACTION_INTERVAL{500};

    static bool supportsChests(const PlayerSnapshot& player);
    static bool overlapsPlayer(const PlayerManager& players, const PlayerSnapshot& player,
                               const CollisionBounds& bounds);

    static bool canAccess(const PlayerSnapshot& player, const ChestSnapshot& chest,
                          const ZoneMap& terrain);
    static std::optional<ChestSnapshot> findTarget(const PlayerSnapshot& player,
                                                   const ChestManager& chests,
                                                   const ZoneMap& terrain, Direction direction);

public:
    static std::optional<bool> interact(PlayerManager& players, uint16_t playerId,
                                        ChestManager& chests, Placement& placement,
                                        const ZoneMap& terrain, GroundItems& groundItems,
                                        Direction direction, EntityIdGenerator& ids,
                                        std::chrono::steady_clock::time_point now);
    static bool deposit(PlayerManager& players, uint16_t playerId, ChestManager& chests,
                        const ZoneMap& terrain, const ItemTransferDTO& command);
    static bool withdraw(PlayerManager& players, uint16_t playerId, ChestManager& chests,
                         const ZoneMap& terrain, const SelectItemDTO& command);
    static std::optional<OpenChestData> contentsFor(const PlayerSnapshot& player,
                                                    const ChestManager& chests,
                                                    const ZoneMap& terrain);
};
