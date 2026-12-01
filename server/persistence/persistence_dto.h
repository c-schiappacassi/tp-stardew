#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "community_center/community_save_data.h"
#include "dtos/farm_dtos.h"
#include "dtos/interior_dtos.h"
#include "dtos/inventory_dtos.h"
#include "dtos/player_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

struct PersistenceDTO {
    std::string id;
    std::string farmName;
    uint8_t mapId = 0;
    uint32_t currentDay = 1;
    std::optional<uint32_t> worldSeed;

    std::vector<std::string> users;
    std::map<std::string, PlayerDataLocal> players;

    FarmData farm;
    std::vector<InteriorData> interiors;
    std::map<uint32_t, std::map<uint8_t, Stack>> chestInventories;
    std::vector<std::pair<Position, uint64_t>> emptySoilElapsed;

    std::map<uint32_t, uint64_t> cropGrowthProgress;
    std::map<uint32_t, uint64_t> cropWaterRemainingTime;
    std::map<uint32_t, bool> harvestedCrops;
    std::map<uint32_t, bool> regrowingCrops;

    std::map<uint32_t, uint64_t> animalProductionProgress;
    std::map<uint32_t, uint32_t> animalAvailableProducts;

    CommunitySaveData communityCenterActionProgress;
};
