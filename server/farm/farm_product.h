#pragma once

#include <array>
#include <optional>

#include "protocol_types.h"

namespace farm_products {
struct CropItems {
    CropType type;
    ItemId seed;
    ItemId product;
};

inline constexpr std::array CROPS{
        CropItems{CropType::Strawberry, ItemId::StrawberrySeed, ItemId::Strawberry},
        CropItems{CropType::Scallion, ItemId::ScallionSeed, ItemId::Scallion},
        CropItems{CropType::Potato, ItemId::PotatoSeed, ItemId::Potato},
        CropItems{CropType::Pumpkin, ItemId::PumpkinSeed, ItemId::Pumpkin}};

inline constexpr auto CROP_SEEDS = [] {
    std::array<ItemId, CROPS.size()> seeds{};
    for (std::size_t index = 0; index < CROPS.size(); ++index) seeds[index] = CROPS[index].seed;
    return seeds;
}();

std::optional<ItemId> cropItem(CropType type);
std::optional<CropType> cropForSeed(ItemId seed);
}  // namespace farm_products
