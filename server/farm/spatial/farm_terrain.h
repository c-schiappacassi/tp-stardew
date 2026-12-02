#pragma once

#include <set>
#include <vector>

#include "entities/placement/placement_space.h"
#include "farm/farm_types.h"
#include "world/world_types.h"

class PlayerSnapshot;

class FarmTerrain {
private:
    static bool validBase(const Position& base);
    PlacementSpace space;
    bool initialized = false;
    Position spawnPosition{0, 0};
    std::vector<FarmBackgroundTile> background;
    std::set<ZoneMap::Cell> dirtCells;

public:
    bool initialize(const FarmLayout& layout, const CollisionBox& playerBox);
    bool isInitialized() const;
    bool setMap(const ZoneMap& map);
    bool setReservedPositions(const std::vector<Position>& positions);
    void setObstacles(const std::vector<CollisionBounds>& bounds);
    bool canWalk(const CollisionBounds& bounds) const;
    bool isCultivable(const Position& position) const;
    bool sameBaseCell(const Position& first, const Position& second) const;
    std::optional<WorldLocation> spawnFor(const PlayerSnapshot& player) const;
    std::vector<TileData> backgroundData() const;

    PlacementSpace& getSpace();
    const PlacementSpace& getSpace() const;
    const ZoneMap& getMap() const;
};
