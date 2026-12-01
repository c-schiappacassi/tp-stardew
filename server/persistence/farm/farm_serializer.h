#pragma once

#include <set>
#include <vector>

#include <toml++/toml.h>

#include "persistence/persistence_dto.h"

class FarmSerializer {
public:
    static void serialize(toml::table& result, const PersistenceDTO& dto);

private:
    static toml::table furnitureTilePosition(const FurnitureData& item);
    static toml::table furniture(const FurnitureData& value, bool inTiles = false);
    static toml::table loot(const LootData& value);
    static toml::table crop(const CropData& value);
    static toml::table animal(const AnimalData& value);
    static toml::table farm(const FarmData& value);
    static toml::table interior(const InteriorData& value);
    static void collectChestIds(const std::vector<FurnitureData>& items, std::set<uint32_t>& ids);
};
