#pragma once

#include "entities/entity_dimensions.h"

#include "collision_bounds.h"
#include "position.h"

class CollisionBox {
private:
    int width;
    int height;

public:
    CollisionBox(int width, int height);
    explicit CollisionBox(entity_dimensions::Size size);

    int getWidth() const;
    bool isValid() const;
    CollisionBounds at(const Position& base) const;
};
