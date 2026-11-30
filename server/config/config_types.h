#pragma once

#include <cstdint>
#include <optional>

#include "commerce/commerce_types.h"
#include "community/community_types.h"
#include "dungeon/dungeon_types.h"
#include "farm/farm_config.h"
#include "farm/farm_types.h"
#include "player/player_types.h"
#include "town/town_types.h"
#include "world/world_types.h"

struct DeathConfig {
    uint32_t goldDrop = 100;
};

struct GameConfig {
    DungeonConfig dungeon;
    PlayerConfig player;
    FarmConfig farm{};
    TownConfig town;
    DeathConfig death;
    RobinShopConfig robin;
    MarketConfig market;
    InteriorTemplates interiors;
    CommunityConfig community;
};

struct WorldData {
    GameConfig config;
    std::optional<FarmLayout> farm;
};
