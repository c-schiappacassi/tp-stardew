#include "interior_furniture_position.h"

#include "entities/entity_dimensions.h"
#include "furniture_geometry.h"
#include "server_constants.h"

namespace {

int savedFurnitureWidth(FurnitureId type, Direction direction) {
    switch (type) {
        case FurnitureId::Bonsai:
        case FurnitureId::PottedTree: return server_constants::SAVED_POTTED_PLANT_WIDTH;
        case FurnitureId::BlueJunimoPushee:
        case FurnitureId::GreenJunimoPushee:
        case FurnitureId::YellowJunimoPushee:
        case FurnitureId::PinkJunimoPushee: return server_constants::SAVED_JUNIMO_PLUSH_WIDTH;
        case FurnitureId::BrownSofa:
            return direction == Direction::Left || direction == Direction::Right ?
                server_constants::SAVED_BROWN_SOFA_SIDE_WIDTH : server_constants::SAVED_BROWN_SOFA_FRONT_WIDTH;
        default: return furnitureGeometry(type, direction).spriteWidth;
    }
}

}  // namespace

Position interiorFurnitureBaseFromTileOrigin(const Position& origin, FurnitureId type, Direction direction) {
    return Position{origin.getX() + furnitureGeometry(type, direction).spriteWidth / 2, origin.getY() + entity_dimensions::TILE_SIZE};
}

Position savedFurnitureBaseFromTileOrigin(const Position& origin, FurnitureId type, Direction direction) {
    return Position{origin.getX() + savedFurnitureWidth(type, direction) / 2, origin.getY() + entity_dimensions::TILE_SIZE};
}

Position savedFurnitureTileOriginFromBase(const Position& base, FurnitureId type, Direction direction) {
    return Position{base.getX() - savedFurnitureWidth(type, direction) / 2, base.getY() - entity_dimensions::TILE_SIZE};
}
