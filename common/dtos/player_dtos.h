#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "../position.h"
#include "../protocol_types.h"

#include "combat_dtos.h"
#include "interior_dtos.h"
#include "inventory_dtos.h"
#include "zone_dtos.h"

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

struct PlayerData {
    std::string characterName;
    Position pos{0, 0};
    PlayerState state{PlayerState::Idle};
    Direction dir{Direction::None};
    uint16_t hairModel = 0;
    uint16_t shirtModel = 0;
    uint16_t pantsModel = 0;
    Color hairColor{0, 0, 0};
    Color pantsColor{0, 0, 0};
    Zone currentZone = Zone::Farm;
    uint8_t dungeonLevel = 0;
    std::optional<InteriorLocation> interior;
    std::optional<ItemId> heldItem;
    uint16_t health = 0;
    uint16_t maxHealth = 0;
};

struct ChatMessageData {
    std::string sender;
    std::string text;
};

struct PlayerDataLocal: public PlayerData {
    std::map<uint8_t, Stack> items;
    uint8_t cap_inventory = 0;
    uint8_t current_slot = 0;
    uint32_t gold = 0;
    uint16_t energy = 0;
    uint16_t maxEnergy = 0;
    ZoneData zoneData{std::monostate{}};
    CombatProgressData combatProgress;
    std::vector<ChatMessageData> newMessages;
    std::optional<OpenChestData> openChest;

    PlayerDataLocal() = default;
    explicit PlayerDataLocal(const PlayerData& publicData): PlayerData(publicData) {}
};
