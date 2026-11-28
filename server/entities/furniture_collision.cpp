#include "furniture_collision.h"

#include "furniture_geometry.h"

CollisionBox furnitureCollisionBox(FurnitureId type, Direction direction) {
    const auto geometry = furnitureGeometry(type, direction);
    return {geometry.footprintWidth, geometry.footprintDepth};
}
