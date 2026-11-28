#pragma once

#include "position.h"
#include "protocol_types.h"

Position interiorFurnitureBaseFromTileOrigin(const Position& origin, FurnitureId type, Direction direction);
Position savedFurnitureBaseFromTileOrigin(const Position& origin, FurnitureId type, Direction direction);
Position savedFurnitureTileOriginFromBase(const Position& base, FurnitureId type, Direction direction);
