#pragma once

#include <optional>

#include "entities/collision_box.h"
#include "entities/entity_id.h"
#include "farm/farm_types.h"

#include "protocol_types.h"

class Crop;
class FarmTerrain;
class CropManager;
class AnimalManager;
class PlayerSnapshot;
class ZoneMap;

class FarmTargeting {
private:
    static int64_t squaredDistance(const Position& origin, const Position& target);
    static bool canReach(const PlayerSnapshot& player, const Position& position,
                         Direction direction, const ZoneMap& map);

public:
    static bool hasClearPath(const Position& origin, const Position& target, const ZoneMap& map);
    static std::optional<Position> findAdjacentPosition(const PlayerSnapshot& player,
                                                        Direction direction, const ZoneMap& map,
                                                        const CollisionBox& collision);
    static const Crop* findCropToWater(const PlayerSnapshot& player, const FarmTerrain& terrain,
                                       const CropManager& crops, Direction direction);
    static std::optional<FarmCollectionTarget> findCollectionTarget(const PlayerSnapshot& player,
                                                                    const FarmTerrain& terrain,
                                                                    const CropManager& crops,
                                                                    const AnimalManager& animals,
                                                                    Direction direction);
};
