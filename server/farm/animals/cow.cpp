#include "cow.h"

#include <stdexcept>

#include "server_constants.h"

Cow::Cow(EntityId id, const Position& position, AnimalType type,
         std::chrono::milliseconds productionInterval, uint16_t productionYield,
         const AnimalMovementConfig& movementConfig):
        Animal(id, position, type, productionInterval, productionYield, movementConfig) {
    if (animalSpeciesForType(type) != AnimalSpecies::Cow) {
        throw std::invalid_argument(server_constants::THE_VARIANT_DOES_NOT_BELONG_TO_A_COW);
    }
}

AnimalSpecies Cow::getSpecies() const { return AnimalSpecies::Cow; }

ItemId Cow::getProduct() const { return ItemId::Milk; }

bool Cow::needsInteraction() const { return getAvailableProducts() > 0; }

void Cow::updateProduction(std::chrono::milliseconds elapsed) {
    if (!needsInteraction()) {
        advanceProduction(elapsed, ProductionMode::WaitForCollection);
    }
}
