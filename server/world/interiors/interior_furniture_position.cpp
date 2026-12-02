#include "interior_furniture_position.h"

#include "entities/entity_dimensions.h"
#include "entities/furniture_manager.h"

#include "server_constants.h"

int InteriorFurniturePosition::savedFurnitureWidth(FurnitureId type, Direction direction) {
    switch (type) {
        case FurnitureId::Bonsai:
        case FurnitureId::PottedTree:
            return server_constants::SAVED_POTTED_PLANT_WIDTH;
        case FurnitureId::BlueJunimoPushee:
        case FurnitureId::GreenJunimoPushee:
        case FurnitureId::YellowJunimoPushee:
        case FurnitureId::PinkJunimoPushee:
            return server_constants::SAVED_JUNIMO_PLUSH_WIDTH;
        case FurnitureId::BrownSofa:
            if (direction == Direction::Left || direction == Direction::Right) {
                return server_constants::SAVED_BROWN_SOFA_SIDE_WIDTH;
            }
            return server_constants::SAVED_BROWN_SOFA_FRONT_WIDTH;
        default:
            return FurnitureManager::definitionFor(type, direction).spriteWidth;
    }
}

Position InteriorFurniturePosition::baseFromTileOrigin(const Position& origin, FurnitureId type,
                                                       Direction direction) {
    return Position{
            origin.getX() + FurnitureManager::definitionFor(type, direction).spriteWidth / 2,
            origin.getY() + entity_dimensions::TILE_SIZE};
}

Position InteriorFurniturePosition::savedBaseFromTileOrigin(const Position& origin,
                                                            FurnitureId type, Direction direction) {
    return Position{origin.getX() + savedFurnitureWidth(type, direction) / 2,
                    origin.getY() + entity_dimensions::TILE_SIZE};
}

Position InteriorFurniturePosition::savedTileOriginFromBase(const Position& base, FurnitureId type,
                                                            Direction direction) {
    return Position{base.getX() - savedFurnitureWidth(type, direction) / 2,
                    base.getY() - entity_dimensions::TILE_SIZE};
}
