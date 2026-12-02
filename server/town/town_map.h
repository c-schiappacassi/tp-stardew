#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "world/zone_map.h"

#include "protocol_types.h"

struct TownConfig;
class CollisionBox;

class TownMap {
private:
    ZoneMap terrain;
    std::optional<Position> farmDoor;
    std::optional<Position> mineDoor;
    std::vector<Position> farmDoorExtras;
    uint16_t widthTiles = 0;
    uint16_t heightTiles = 0;
    uint16_t tileSizePx = 0;

public:
    bool initialize(const TownConfig& config, const CollisionBox& playerBox);
    const ZoneMap& getMap() const;
    bool canWalk(const CollisionBounds& bounds) const;
    std::optional<Position> connectionTo(Zone destination) const;
    bool isFarmDoor(const Position& position) const;
    uint16_t getWidth() const;
    uint16_t getHeight() const;
    uint16_t getTileSize() const;
};
