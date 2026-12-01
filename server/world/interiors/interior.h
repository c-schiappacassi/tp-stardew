#pragma once

#include <vector>

#include "entities/placement/placement_space.h"
#include "world/world_types.h"

class PlayerSnapshot;

class Interior {
private:
    static bool validPosition(const Position& position);

    InteriorLocation location;
    WorldLocation outside;
    std::vector<Position> extraOutside;
    Position returnPosition;
    BackgroundData background;

    bool hasAccessibleLayout(const std::vector<Position>& beds) const;

protected:
    Position entry;
    Position exit;
    PlacementSpace space;
    std::vector<CollisionBounds> obstacles;

    explicit Interior(const InteriorLayout& layout);
    bool canApproachBed(const Position& position, const Position& bed) const;
    ZoneMap walkingMap() const;

public:
    virtual ~Interior();
    static bool validLayout(const InteriorLayout& layout);

    const InteriorLocation& getLocation() const;
    const WorldLocation& getOutside() const;
    const std::vector<Position>& getExtraOutside() const;
    const Position& getReturnPosition() const;
    const Position& getEntry() const;
    const Position& getExit() const;
    bool sameBaseCell(const Position& first, const Position& second) const;
    bool canWalk(const CollisionBounds& bounds) const;
    virtual bool canMove(const PlayerSnapshot& player, const Position& next) const;
    const BackgroundData& backgroundData() const;
    virtual InteriorData data() const;
};
