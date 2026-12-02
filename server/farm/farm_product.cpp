#include "farm_product.h"

#include <algorithm>

std::optional<ItemId> farm_products::cropItem(CropType type) {
    const auto found = std::ranges::find(CROPS, type, &CropItems::type);
    return found == CROPS.end() ? std::nullopt : std::optional{found->product};
}

std::optional<CropType> farm_products::cropForSeed(ItemId seed) {
    const auto found = std::ranges::find(CROPS, seed, &CropItems::seed);
    return found == CROPS.end() ? std::nullopt : std::optional{found->type};
}
