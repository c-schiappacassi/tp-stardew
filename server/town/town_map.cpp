#include "town_map.h"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <set>
#include <utility>
#include <vector>

#include "entities/collision_box.h"

#include "server_constants.h"
#include "town_types.h"

bool TownMap::validDimensions(const TownMapConfig& map, const CollisionBox& playerBox) {
    const auto limit = std::numeric_limits<uint16_t>::max();
    return map.width != 0 && map.height != 0 && map.tileSize >= playerBox.getWidth() &&
           static_cast<uint32_t>(map.width) * map.tileSize <= limit &&
           static_cast<uint32_t>(map.height) * map.tileSize <= limit &&
           static_cast<uint32_t>(map.width) * map.height <= 1024 * 1024;
}

std::optional<TownMap::WalkableTiles> TownMap::makeWalkableTiles(const TownConfig& config) {
    const auto& map = config.map;
    if (config.walkableTiles.empty())
        return WalkableTiles(map.height, std::vector<bool>(map.width, true));
    if (config.walkableTiles.size() != map.height ||
        !std::all_of(config.walkableTiles.begin(), config.walkableTiles.end(),
                     [&map](const auto& row) { return row.size() == map.width; }))
        return std::nullopt;
    return config.walkableTiles;
}

bool TownMap::markBuildings(const TownConfig& config, WalkableTiles& tiles) {
    const auto& map = config.map;
    WalkableTiles buildingFootprints(map.height, std::vector<bool>(map.width, false));
    for (const auto& building: config.buildings) {
        const auto right = static_cast<uint32_t>(building.position.x) + building.width;
        const auto bottom = static_cast<uint32_t>(building.position.y) + building.height;
        if (building.width == 0 || building.height == 0 || right > map.width ||
            bottom > map.height) {
            return false;
        }
        if (building.door.size() > 1)
            return false;
        if (!building.door.empty()) {
            const TownPosition& door = building.door.front();
            if (door.x < building.position.x || door.x >= right || door.y < building.position.y ||
                door.y >= bottom) {
                return false;
            }
        }
        for (uint32_t row = building.position.y; row < bottom; ++row) {
            for (uint32_t col = building.position.x; col < right; ++col) {
                if (buildingFootprints[row][col])
                    return false;
                buildingFootprints[row][col] = true;
                if (!building.door.empty() && building.door.front().x == col &&
                    building.door.front().y == row) {
                    if (!tiles[row][col])
                        return false;
                    continue;
                }
                tiles[row][col] = false;
            }
        }
    }
    return true;
}

bool TownMap::blockNpcTiles(const TownConfig& config, WalkableTiles& tiles) {
    const auto& map = config.map;
    for (const auto& npc: config.npcs) {
        if (npc.position.x >= map.width || npc.position.y >= map.height ||
            !tiles[npc.position.y][npc.position.x])
            return false;
        tiles[npc.position.y][npc.position.x] = false;
    }
    return true;
}

std::optional<TownMap::TownConnections> TownMap::prepareConnections(
        const TownConfig& config, const ZoneMap& map, const CollisionBox& playerBox) {
    TownConnections doors;
    std::set<ZoneMap::Cell> cells;
    const auto reserveDoor = [&](const TownPosition& position) -> std::optional<Position> {
        const ZoneMap::Cell cell{position.y, position.x};
        const auto base = map.baseAt(cell);
        if (!base || !map.isWalkable(playerBox.at(*base)) || !cells.insert(cell).second)
            return std::nullopt;
        return base;
    };

    for (const auto& connection: config.connections) {
        const auto base = reserveDoor(connection.position);
        if (!base)
            return std::nullopt;
        if (connection.destination == server_constants::FARM && !doors.farm) {
            doors.farm = base;
        } else if (connection.destination == server_constants::DUNGEON && !doors.mine) {
            doors.mine = base;
        } else {
            return std::nullopt;
        }
    }
    for (const auto& extra: config.extraFarmDoors) {
        const auto base = reserveDoor(extra);
        if (!base)
            return std::nullopt;
        doors.extraFarmDoors.push_back(*base);
    }
    if (!doors.farm || (doors.mine && !map.hasBasePath(*doors.farm, *doors.mine)))
        return std::nullopt;
    return doors;
}

bool TownMap::initialize(const TownConfig& config, const CollisionBox& playerBox) {
    const auto& map = config.map;
    if (!validDimensions(map, playerBox))
        return false;
    auto tiles = makeWalkableTiles(config);
    if (!tiles || !markBuildings(config, *tiles) || !blockNpcTiles(config, *tiles))
        return false;

    ZoneMap prepared{*tiles, map.tileSize};
    auto doors = prepareConnections(config, prepared, playerBox);
    if (!doors)
        return false;

    terrain = std::move(prepared);
    farmDoor = doors->farm;
    farmDoorExtras = std::move(doors->extraFarmDoors);
    mineDoor = doors->mine;
    widthTiles = map.width;
    heightTiles = map.height;
    tileSizePx = map.tileSize;
    return true;
}

const ZoneMap& TownMap::getMap() const { return terrain; }

bool TownMap::canWalk(const CollisionBounds& bounds) const {
    return !terrain.isEmpty() && terrain.isWalkable(bounds);
}

bool TownMap::isFarmDoor(const Position& position) const {
    if (!farmDoor)
        return false;
    return terrain.sameBaseCell(position, *farmDoor) ||
           std::any_of(farmDoorExtras.begin(), farmDoorExtras.end(),
                       [&](const Position& door) { return terrain.sameBaseCell(position, door); });
}

std::optional<Position> TownMap::connectionTo(Zone destination) const {
    if (destination == Zone::Farm)
        return farmDoor;
    if (destination == Zone::Dungeon)
        return mineDoor;
    return std::nullopt;
}

uint16_t TownMap::getWidth() const { return widthTiles; }

uint16_t TownMap::getHeight() const { return heightTiles; }

uint16_t TownMap::getTileSize() const { return tileSizePx; }
