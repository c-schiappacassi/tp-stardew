#pragma once

#include "collision_box.h"

struct FurnitureDefinition {
    int spriteWidth;
    CollisionBox collision;
    bool blocksMovement;
};
