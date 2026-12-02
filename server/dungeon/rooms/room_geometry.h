#pragma once

#include <cstdint>

#include "dungeon/contracts/dungeon_room_passages.h"

#include "room_minerals.h"

class RoomGeometry {
private:
    static bool isPointClear(const ZoneMap& map, const RoomMinerals& minerals,
                             const Position& point);

public:
    static bool canWalk(const ZoneMap& map, const RoomMinerals& minerals,
                        const CollisionBounds& bounds);
    static bool isPassageCell(const ZoneMap& map, const DungeonRoomPassages& data,
                              const Position& pos);
    static bool arePassagesValid(uint8_t number, const ZoneMap& map,
                                 const DungeonRoomPassages& data);
    static bool hasClearLine(const ZoneMap& map, const RoomMinerals& minerals, const Position& from,
                             const Position& target);
};
