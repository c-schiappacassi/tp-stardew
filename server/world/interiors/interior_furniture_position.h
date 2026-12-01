#pragma once

#include "position.h"
#include "protocol_types.h"

class InteriorFurniturePosition {
private:
    static int savedFurnitureWidth(FurnitureId type, Direction direction);

public:
    static Position baseFromTileOrigin(const Position& origin, FurnitureId type,
                                       Direction direction);
    static Position savedBaseFromTileOrigin(const Position& origin, FurnitureId type,
                                            Direction direction);
    static Position savedTileOriginFromBase(const Position& base, FurnitureId type,
                                            Direction direction);
};
