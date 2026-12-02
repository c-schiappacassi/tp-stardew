#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "world/zone_map.h"

#include "protocol_types.h"

struct TownConfig;
struct TownMapConfig;
class CollisionBox;

class TownMap {
private:
    using WalkableTiles = std::vector<std::vector<bool>>;

    struct TownConnections {
        std::optional<Position> farm;
        std::optional<Position> mine;
        std::vector<Position> extraFarmDoors;
    };

    ZoneMap terrain;
    std::optional<Position> farmDoor;
    std::optional<Position> mineDoor;
    std::vector<Position> farmDoorExtras;
    uint16_t widthTiles = 0;
    uint16_t heightTiles = 0;
    uint16_t tileSizePx = 0;

    static bool validDimensions(const TownMapConfig& map, const CollisionBox& playerBox);
    static std::optional<WalkableTiles> makeWalkableTiles(const TownConfig& config);
    static bool markBuildings(const TownConfig& config, WalkableTiles& tiles);
    static bool blockNpcTiles(const TownConfig& config, WalkableTiles& tiles);
    static std::optional<TownConnections> prepareConnections(
            const TownConfig& config, const ZoneMap& map, const CollisionBox& playerBox);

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
