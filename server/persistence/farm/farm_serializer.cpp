#include "farm_serializer.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

#include "entities/entity_dimensions.h"
#include "persistence/utils/serialization_utils.h"
#include "world/interiors/interior_furniture_position.h"

#include "server_constants.h"

namespace {
template <typename Items, typename Convert>
toml::array toArray(const Items& items, Convert convert) {
    toml::array result;
    std::for_each(items.begin(), items.end(),
                  [&](const auto& item) { result.push_back(convert(item)); });
    return result;
}
}  // namespace

toml::table FarmSerializer::furnitureTilePosition(const FurnitureData& item) {
    const auto origin =
            InteriorFurniturePosition::savedTileOriginFromBase(item.pos, item.type, item.dir);
    constexpr int tileSize = entity_dimensions::TILE_SIZE;
    toml::table result;
    const auto insertCoordinate = [&](const char* key, int pixels) {
        if (pixels % tileSize == 0)
            result.insert(key, pixels / tileSize);
        else
            result.insert(key, static_cast<double>(pixels) / tileSize);
    };
    insertCoordinate(server_constants::X, origin.getX());
    insertCoordinate(server_constants::Y, origin.getY());
    return result;
}

toml::table FarmSerializer::furniture(const FurnitureData& value, bool inTiles) {
    auto coordinates =
            inTiles ? furnitureTilePosition(value) : SerializationUtils::position(value.pos);
    return toml::table{{server_constants::ID, static_cast<int64_t>(value.id)},
                       {server_constants::POS, std::move(coordinates)},
                       {server_constants::TYPE, static_cast<int64_t>(value.type)},
                       {server_constants::DIR, static_cast<int64_t>(value.dir)}};
}

toml::table FarmSerializer::loot(const LootData& value) {
    return toml::table{{server_constants::ID, static_cast<int64_t>(value.id)},
                       {server_constants::POS, SerializationUtils::position(value.pos)},
                       {server_constants::ITEM, static_cast<int64_t>(value.item)},
                       {server_constants::QUANTITY, static_cast<int64_t>(value.quantity)},
                       {server_constants::QUALITY, static_cast<int64_t>(value.quality)},
                       {server_constants::KIND, static_cast<int64_t>(value.kind)}};
}

toml::table FarmSerializer::crop(const CropData& value) {
    return toml::table{{server_constants::ID, static_cast<int64_t>(value.id)},
                       {server_constants::POS, SerializationUtils::position(value.pos)},
                       {server_constants::TYPE, static_cast<int64_t>(value.type)},
                       {server_constants::STATE, static_cast<int64_t>(value.state)},
                       {server_constants::WATTERED, value.wattered}};
}

toml::table FarmSerializer::animal(const AnimalData& value) {
    return toml::table{{server_constants::ID, static_cast<int64_t>(value.id)},
                       {server_constants::POS, SerializationUtils::position(value.pos)},
                       {server_constants::DIR, static_cast<int64_t>(value.dir)},
                       {server_constants::TYPE, static_cast<int64_t>(value.type)},
                       {server_constants::STATE, static_cast<int64_t>(value.state)},
                       {server_constants::NEEDSINTERACTION, value.needs_interaction}};
}

toml::table FarmSerializer::farm(const FarmData& value) {
    toml::table result;
    result.insert(server_constants::CROPS,
                  toArray(value.crops, [](const auto& item) { return crop(item); }));
    result.insert(server_constants::ANIMALS,
                  toArray(value.animals, [](const auto& item) { return animal(item); }));
    result.insert(server_constants::TILLEDSOIL, toArray(value.tilledSoil, [](const auto& item) {
                      return SerializationUtils::position(item);
                  }));
    result.insert(server_constants::FURNITURE,
                  toArray(value.furniture, [](const auto& item) { return furniture(item); }));
    result.insert(server_constants::LOOT,
                  toArray(value.loot, [](const auto& item) { return loot(item); }));
    return result;
}

toml::table FarmSerializer::interior(const InteriorData& value) {
    toml::table result;
    result.insert(server_constants::INTERIORID, static_cast<int64_t>(value.interior_id));
    result.insert(server_constants::HOUSEINDEX, static_cast<int64_t>(value.house_index));
    toml::array furnitureArray;
    bool hasDecorations = false;
    for (const auto& item: value.furniture) {
        const bool isDecoration = item.type != FurnitureId::Chest;
        furnitureArray.push_back(furniture(item, isDecoration));
        hasDecorations = hasDecorations || isDecoration;
    }
    if (hasDecorations)
        result.insert(server_constants::FURNITURE_IN_TILES, true);
    result.insert(server_constants::FURNITURE, std::move(furnitureArray));
    result.insert(server_constants::LOOT,
                  toArray(value.loot, [](const auto& item) { return loot(item); }));
    return result;
}

void FarmSerializer::collectChestIds(const std::vector<FurnitureData>& items,
                                     std::set<uint32_t>& ids) {
    if (std::any_of(items.begin(), items.end(), [&ids](const auto& item) {
            return item.type == FurnitureId::Chest && !ids.insert(item.id).second;
        }))
        throw std::runtime_error(server_constants::DUPLICATE_CHEST_OR_MISSING_CONTENTS);
}

void FarmSerializer::serialize(toml::table& result, const PersistenceDTO& dto) {
    result.insert(server_constants::FARM, farm(dto.farm));
    result.insert(server_constants::INTERIORS,
                  toArray(dto.interiors, [](const auto& room) { return interior(room); }));
    toml::table chestInventories;
    std::set<uint32_t> chestIds;
    collectChestIds(dto.farm.furniture, chestIds);
    for (const auto& room: dto.interiors) collectChestIds(room.furniture, chestIds);
    for (const auto id: chestIds) {
        const auto& contents = dto.chestInventories.at(id);
        toml::table slots;
        for (const auto& [slot, item]: contents) {
            slots.insert(std::to_string(slot), SerializationUtils::stack(item));
        }
        chestInventories.insert(std::to_string(id), std::move(slots));
    }
    result.insert(server_constants::CHESTINVENTORIES, std::move(chestInventories));
    toml::array emptySoilElapsed;
    for (const auto& [pos, elapsed]: dto.emptySoilElapsed) {
        emptySoilElapsed.push_back(toml::table{
                {server_constants::POS, SerializationUtils::position(pos)},
                {server_constants::ELAPSED, SerializationUtils::checkedInteger(elapsed)}});
    }
    result.insert(server_constants::EMPTYSOILELAPSED, std::move(emptySoilElapsed));
    result.insert(server_constants::CROPGROWTHPROGRESS,
                  SerializationUtils::uint64Map(dto.cropGrowthProgress));
    result.insert(server_constants::CROPWATERREMAININGTIME,
                  SerializationUtils::uint64Map(dto.cropWaterRemainingTime));
    result.insert(server_constants::HARVESTEDCROPS,
                  SerializationUtils::boolMap(dto.harvestedCrops));
    result.insert(server_constants::REGROWINGCROPS,
                  SerializationUtils::boolMap(dto.regrowingCrops));
    result.insert(server_constants::ANIMALPRODUCTIONPROGRESS,
                  SerializationUtils::uint64Map(dto.animalProductionProgress));
    result.insert(server_constants::ANIMALAVAILABLEPRODUCTS,
                  SerializationUtils::uint32Map(dto.animalAvailableProducts));
}
