#include "farm_deserializer.h"

#include <cmath>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "common/map/map_rules.h"
#include "entities/entity_dimensions.h"
#include "inventory/inventory.h"
#include "persistence/utils/deserialization_utils.h"
#include "world/interiors/interior_furniture_position.h"

#include "constants.h"
#include "server_constants.h"

int FarmDeserializer::tileCoordinateInPixels(const toml::table& coordinates, const char* key) {
    const auto value = coordinates[key].value<double>();
    if (!value)
        throw std::runtime_error(server_constants::INVALID_INTERIOR_FURNITURE_POSITION);
    const double pixels = *value * entity_dimensions::TILE_SIZE;
    if (!std::isfinite(pixels) || pixels < -static_cast<double>(UINT16_MAX) ||
        pixels > UINT16_MAX || std::trunc(pixels) != pixels)
        throw std::runtime_error(server_constants::INVALID_INTERIOR_FURNITURE_POSITION);
    return static_cast<int>(pixels);
}

Position FarmDeserializer::furnitureBase(const toml::table& coordinates, FurnitureId type,
                                         Direction direction) {
    const Position origin{tileCoordinateInPixels(coordinates, server_constants::X),
                          tileCoordinateInPixels(coordinates, server_constants::Y)};
    const auto base = InteriorFurniturePosition::savedBaseFromTileOrigin(origin, type, direction);
    if (base.getX() < 0 || base.getX() > UINT16_MAX || base.getY() < 0 || base.getY() > UINT16_MAX)
        throw std::runtime_error(server_constants::INVALID_INTERIOR_FURNITURE_POSITION);
    return base;
}

FurnitureData FarmDeserializer::furniture(const toml::table& table, bool decorationsInTiles) {
    FurnitureData result;
    result.id = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::ID, 0, UINT32_MAX));
    result.type = static_cast<FurnitureId>(
            DeserializationUtils::integer(table, server_constants::TYPE, 0, UINT8_MAX));
    result.dir = static_cast<Direction>(
            DeserializationUtils::integer(table, server_constants::DIR, 0, UINT8_MAX));
    const auto& coordinates = DeserializationUtils::requiredTable(table, server_constants::POS);
    result.pos = decorationsInTiles && result.type != FurnitureId::Chest ?
                         furnitureBase(coordinates, result.type, result.dir) :
                         DeserializationUtils::position(coordinates);
    return result;
}

LootData FarmDeserializer::loot(const toml::table& table) {
    LootData result;
    result.id = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::ID, 0, UINT32_MAX));
    result.pos = DeserializationUtils::position(
            DeserializationUtils::requiredTable(table, server_constants::POS));
    result.item = static_cast<ItemId>(
            DeserializationUtils::integer(table, server_constants::ITEM, 0, UINT16_MAX));
    result.quantity = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::QUANTITY, 0, UINT32_MAX));
    result.quality = static_cast<Quality>(
            DeserializationUtils::integer(table, server_constants::QUALITY, 0, UINT8_MAX));
    result.kind = static_cast<LootKind>(
            DeserializationUtils::integer(table, server_constants::KIND, 0, UINT8_MAX));
    return result;
}

CropData FarmDeserializer::crop(const toml::table& table) {
    CropData result;
    result.id = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::ID, 0, UINT32_MAX));
    result.pos = DeserializationUtils::position(
            DeserializationUtils::requiredTable(table, server_constants::POS));
    result.type = static_cast<CropType>(
            DeserializationUtils::integer(table, server_constants::TYPE, 0, UINT8_MAX));
    result.state = static_cast<CropState>(
            DeserializationUtils::integer(table, server_constants::STATE, 0, UINT8_MAX));
    result.wattered = DeserializationUtils::boolean(table, server_constants::WATTERED);
    return result;
}

AnimalData FarmDeserializer::animal(const toml::table& table) {
    AnimalData result;
    result.id = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::ID, 0, UINT32_MAX));
    result.pos = DeserializationUtils::position(
            DeserializationUtils::requiredTable(table, server_constants::POS));
    result.dir = static_cast<Direction>(
            DeserializationUtils::integer(table, server_constants::DIR, 0, UINT8_MAX));
    result.type = static_cast<AnimalType>(
            DeserializationUtils::integer(table, server_constants::TYPE, 0, UINT8_MAX));
    result.state = static_cast<AnimalState>(
            DeserializationUtils::integer(table, server_constants::STATE, 0, UINT8_MAX));
    result.needs_interaction =
            DeserializationUtils::boolean(table, server_constants::NEEDSINTERACTION);
    return result;
}

FarmData FarmDeserializer::farm(const toml::table& table) {
    FarmData result;
    for (const auto& node: DeserializationUtils::requiredArray(table, server_constants::CROPS)) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_CROP_ENTRY);
        result.crops.push_back(crop(*node.as_table()));
    }
    for (const auto& node: DeserializationUtils::requiredArray(table, server_constants::ANIMALS)) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_ANIMAL_ENTRY);
        result.animals.push_back(animal(*node.as_table()));
    }
    for (const auto& node:
         DeserializationUtils::requiredArray(table, server_constants::TILLEDSOIL)) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_TILLED_SOIL_ENTRY);
        result.tilledSoil.push_back(DeserializationUtils::position(*node.as_table()));
    }
    for (const auto& node:
         DeserializationUtils::requiredArray(table, server_constants::FURNITURE)) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_FURNITURE_ENTRY);
        result.furniture.push_back(furniture(*node.as_table()));
    }
    for (const auto& node: DeserializationUtils::requiredArray(table, server_constants::LOOT)) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_LOOT_ENTRY);
        result.loot.push_back(loot(*node.as_table()));
    }
    return result;
}

InteriorData FarmDeserializer::interior(const toml::table& table) {
    InteriorData result;
    result.interior_id = static_cast<InteriorId>(
            DeserializationUtils::integer(table, server_constants::INTERIORID, 0, UINT8_MAX));
    result.house_index = static_cast<uint8_t>(
            DeserializationUtils::integer(table, server_constants::HOUSEINDEX, 0, UINT8_MAX));
    const bool decorationsInTiles =
            table.contains(server_constants::FURNITURE_IN_TILES) &&
            DeserializationUtils::boolean(table, server_constants::FURNITURE_IN_TILES);
    for (const auto& node:
         DeserializationUtils::requiredArray(table, server_constants::FURNITURE)) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_INTERIOR_FURNITURE_ENTRY);
        result.furniture.push_back(furniture(*node.as_table(), decorationsInTiles));
    }
    if (table.contains(server_constants::LOOT)) {
        for (const auto& node: DeserializationUtils::requiredArray(table, server_constants::LOOT)) {
            if (!node.is_table())
                throw std::runtime_error(server_constants::INVALID_INTERIOR_LOOT);
            result.loot.push_back(loot(*node.as_table()));
        }
    }
    return result;
}

void FarmDeserializer::deserialize(const toml::table& table, PersistenceDTO& result) {
    result.farm = farm(DeserializationUtils::requiredTable(table, server_constants::FARM));
    if (table.contains(server_constants::INTERIORS)) {
        std::set<std::pair<InteriorId, uint8_t>> rooms;
        for (const auto& node:
             DeserializationUtils::requiredArray(table, server_constants::INTERIORS)) {
            if (!node.is_table())
                throw std::runtime_error(server_constants::INVALID_SAVED_INTERIOR);
            auto room = interior(*node.as_table());
            if (room.interior_id != InteriorId::PlayerHouse ||
                room.house_index >= map_rules::MAX_FARM_HOUSES ||
                !rooms.emplace(room.interior_id, room.house_index).second)
                throw std::runtime_error(server_constants::INVALID_OR_DUPLICATE_SAVED_HOUSE);
            result.interiors.push_back(std::move(room));
        }
    }
    if (table.contains(server_constants::CHESTINVENTORIES)) {
        for (const auto& [key, node]:
             DeserializationUtils::requiredTable(table, server_constants::CHESTINVENTORIES)) {
            const auto id = DeserializationUtils::numericKey(std::string(key.str()));
            const auto* items = node.as_table();
            if (id == 0 || !items)
                throw std::runtime_error(server_constants::INVALID_CHEST_INVENTORY);
            std::map<uint8_t, Stack> contents;
            for (const auto& [slotKey, item]: *items) {
                const auto slot = DeserializationUtils::numericKey(std::string(slotKey.str()));
                if (slot >= CHEST_INVENTORY_CAPACITY || !item.is_table() ||
                    !contents.emplace(static_cast<uint8_t>(slot),
                                      DeserializationUtils::stack(*item.as_table()))
                             .second) {
                    throw std::runtime_error(server_constants::INVALID_CHEST_INVENTORY_SLOT);
                }
            }
            Inventory{CHEST_INVENTORY_CAPACITY}.restoreSlots(contents);
            if (!result.chestInventories.emplace(id, std::move(contents)).second) {
                throw std::runtime_error(server_constants::DUPLICATE_CHEST_INVENTORY);
            }
        }
    }
    std::set<uint32_t> chestIds;
    const auto validateChests = [&](const std::vector<FurnitureData>& items) {
        std::set<uint32_t> ids;
        for (const auto& item: items) {
            if (item.id == 0 || item.type > FurnitureId::Chest || item.dir > Direction::Right ||
                !ids.insert(item.id).second)
                throw std::runtime_error(server_constants::INVALID_OR_DUPLICATE_FURNITURE);
            if (item.type == FurnitureId::Chest &&
                (!chestIds.insert(item.id).second || !result.chestInventories.contains(item.id)))
                throw std::runtime_error(server_constants::DUPLICATE_CHEST_OR_MISSING_CONTENTS);
        }
    };
    validateChests(result.farm.furniture);
    for (const auto& room: result.interiors) validateChests(room.furniture);
    if (result.chestInventories.size() != chestIds.size())
        throw std::runtime_error(server_constants::MISSING_OR_ORPHANED_CHEST_INVENTORIES);
    if (table.contains(server_constants::EMPTYSOILELAPSED)) {
        for (const auto& entry:
             DeserializationUtils::requiredArray(table, server_constants::EMPTYSOILELAPSED)) {
            const auto* soil = entry.as_table();
            if (!soil)
                throw std::runtime_error(server_constants::INVALID_EMPTY_SOIL_PROGRESS_ENTRY);
            result.emptySoilElapsed.emplace_back(
                    DeserializationUtils::position(
                            DeserializationUtils::requiredTable(*soil, server_constants::POS)),
                    static_cast<uint64_t>(
                            DeserializationUtils::integer(*soil, server_constants::ELAPSED, 0,
                                                          std::numeric_limits<int64_t>::max())));
        }
    }
    result.cropGrowthProgress = DeserializationUtils::uint64Map(
            DeserializationUtils::requiredTable(table, server_constants::CROPGROWTHPROGRESS));
    result.cropWaterRemainingTime = DeserializationUtils::uint64Map(
            DeserializationUtils::requiredTable(table, server_constants::CROPWATERREMAININGTIME));
    result.harvestedCrops = DeserializationUtils::boolMap(
            DeserializationUtils::requiredTable(table, server_constants::HARVESTEDCROPS));
    if (table.contains(server_constants::REGROWINGCROPS)) {
        result.regrowingCrops = DeserializationUtils::boolMap(
                DeserializationUtils::requiredTable(table, server_constants::REGROWINGCROPS));
    }
    result.animalProductionProgress = DeserializationUtils::uint64Map(
            DeserializationUtils::requiredTable(table, server_constants::ANIMALPRODUCTIONPROGRESS));
    result.animalAvailableProducts = DeserializationUtils::uint32Map(
            DeserializationUtils::requiredTable(table, server_constants::ANIMALAVAILABLEPRODUCTS));
}
