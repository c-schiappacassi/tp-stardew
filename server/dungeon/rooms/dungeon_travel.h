#pragma once

#include "world/world_types.h"

#include "dungeon_rooms.h"

class PlayerSnapshot;
class PlayerManager;

class DungeonTravel {
public:
    static std::optional<WorldLocation> spawnFor(const PlayerSnapshot& player,
                                                 const DungeonRooms& rooms);
    static bool enter(PlayerManager& players, uint16_t playerId, const DungeonRooms& rooms);
    static bool advanceRoom(PlayerManager& players, uint16_t playerId, const DungeonRooms& rooms);
    static bool teleportToRoom(PlayerManager& players, uint16_t playerId, uint8_t number,
                               const DungeonRooms& rooms);
    static bool canExit(const PlayerSnapshot& player, const DungeonRooms& rooms);
};
