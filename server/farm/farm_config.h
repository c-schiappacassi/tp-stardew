#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "farm/crops/crop_quality.h"
#include "farm/farm_types.h"

struct FarmCropConfig {
    std::chrono::milliseconds dayLength{};
    std::chrono::milliseconds emptySoilLifetime{};
    CropQualityThresholds cropQuality;
    std::vector<CropDefinition> definitions;

    void validate() const;
};

struct FarmAnimalConfig {
    std::array<uint16_t, 5> qualityWeights{};
    std::vector<AnimalDefinition> definitions;

    void validate() const;
};

struct FarmConfig {
    FarmCropConfig crops;
    FarmAnimalConfig animals;
    FarmPrices prices;

    std::optional<uint32_t> animalBasePrice(AnimalSpecies species) const;
    std::optional<uint32_t> productBasePrice(ItemId item) const;
};
