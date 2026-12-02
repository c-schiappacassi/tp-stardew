#include "chicken.h"

#include <stdexcept>

#include "server_constants.h"

Chicken::Chicken(EntityId id, const Position& position, AnimalType type,
                 std::chrono::milliseconds productionInterval, uint16_t productionYield,
                 const AnimalMovementConfig& movementConfig):
        Animal(id, position, type, productionInterval, productionYield, movementConfig) {
    if (animalSpeciesForType(type) != AnimalSpecies::Chicken) {
        throw std::invalid_argument(server_constants::THE_VARIANT_DOES_NOT_BELONG_TO_A_CHICKEN);
    }
}

AnimalSpecies Chicken::getSpecies() const { return AnimalSpecies::Chicken; }

ItemId Chicken::getProduct() const { return ItemId::Egg; }

bool Chicken::dropsProductsAutomatically() const { return true; }

void Chicken::updateProduction(std::chrono::milliseconds elapsed) {
    advanceProduction(elapsed, ProductionMode::Accumulate);
}
