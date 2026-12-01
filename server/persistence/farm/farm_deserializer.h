#pragma once

#include <toml++/toml.h>

#include "persistence/persistence_dto.h"

class FarmDeserializer {
public:
    static void deserialize(const toml::table& table, PersistenceDTO& result);

private:
    static int tileCoordinateInPixels(const toml::table& coordinates, const char* key);
    static Position furnitureBase(const toml::table& coordinates, FurnitureId type,
                                  Direction direction);
    static FurnitureData furniture(const toml::table& table, bool decorationsInTiles = false);
    static LootData loot(const toml::table& table);
    static CropData crop(const toml::table& table);
    static AnimalData animal(const toml::table& table);
    static FarmData farm(const toml::table& table);
    static InteriorData interior(const toml::table& table);
};
