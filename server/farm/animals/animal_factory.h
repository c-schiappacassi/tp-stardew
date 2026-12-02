#pragma once

#include <memory>

#include "farm/farm_types.h"

#include "animal.h"

class AnimalFactory {
public:
    static std::unique_ptr<Animal> create(EntityId id, const Position& position, AnimalType type,
                                          const AnimalDefinition& definition);
};
