#include "farm_config.h"

#include <algorithm>
#include <limits>
#include <set>
#include <stdexcept>

#include "farm_product.h"
#include "server_constants.h"

void FarmCropConfig::validate() const {
    if (dayLength.count() <= 0 || emptySoilLifetime.count() <= 0 ||
        cropQuality.good > cropQuality.excellent ||
        cropQuality.excellent > cropQuality.incredible ||
        cropQuality.incredible > cropQuality.perfect || cropQuality.perfect > 100) {
        throw std::invalid_argument("Invalid farm soil lifetime or quality settings");
    }

    std::set<CropType> cropTypes;

    for (const auto& crop: definitions) {
        if (!farm_products::cropItem(crop.type)) {
            throw std::invalid_argument(server_constants::UNKNOWN_CROP_TYPE);
        }

        const bool invalidTolerance =
                crop.toleratedMissedWaterings != 0 &&
                crop.wateringInterval.count() >
                        std::numeric_limits<int64_t>::max() / crop.toleratedMissedWaterings;
        if (!cropTypes.insert(crop.type).second || crop.growthTime.count() <= 0 ||
            crop.wateringInterval.count() <= 0 || crop.regrowthTime.count() < 0 ||
            invalidTolerance || crop.yield == 0) {
            throw std::invalid_argument(
                    server_constants::DUPLICATE_CROP_DEFINITION_OR_ZERO_DURATION);
        }
    }
}

void FarmAnimalConfig::validate() const {
    if (std::none_of(qualityWeights.begin(), qualityWeights.end(),
                     [](uint16_t weight) { return weight != 0; })) {
        throw std::invalid_argument("Invalid animal quality settings");
    }
    std::set<AnimalSpecies> animalTypes;

    for (const auto& animal: definitions) {
        animal.movement.validate();
        if (animal.species != AnimalSpecies::Cow && animal.species != AnimalSpecies::Chicken) {
            throw std::invalid_argument(server_constants::UNKNOWN_ANIMAL_TYPE);
        }

        if (!animalTypes.insert(animal.species).second || animal.productionInterval.count() <= 0 ||
            animal.maxCount == 0 || animal.yield == 0 || !animal.collision.isValid()) {
            throw std::invalid_argument(
                    server_constants::DUPLICATE_ANIMAL_DEFINITION_OR_ZERO_DURATION_OR_LIMIT);
        }
    }
}

std::optional<uint32_t> FarmConfig::animalBasePrice(AnimalSpecies species) const {
    const auto found = std::ranges::find(prices.animals, species, &FarmAnimalPrice::species);
    return found == prices.animals.end() ? std::nullopt : std::optional{found->basePrice};
}

std::optional<uint32_t> FarmConfig::productBasePrice(ItemId item) const {
    const auto found = std::ranges::find(prices.products, item, &FarmProductPrice::item);
    return found == prices.products.end() ? std::nullopt : std::optional{found->basePrice};
}
