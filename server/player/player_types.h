#pragma once

#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <utility>
#include <variant>
#include <vector>

#include "dtos/interior_dtos.h"
#include "dtos/inventory_dtos.h"
#include "entities/collision_box.h"
#include "entities/entity_dimensions.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class Inventory;

struct PlayerVitalsData {
    uint16_t health = 0;
    uint16_t maxHealth = 0;
    uint16_t energy = 0;
    uint16_t maxEnergy = 0;
};

struct ToolConfig {
    uint16_t energyCost;
    uint32_t intervalMs;
};

struct PlayerConfig {
    uint16_t swordDamage = 20;
    uint16_t swordRange = 40;
    uint32_t damageGraceMs = 350;
    uint8_t passoutGoldPercent = 10;
    uint32_t dayDurationMs =
            std::chrono::duration_cast<std::chrono::milliseconds>(game_time::DAY_DURATION).count();
    std::map<ItemId, ToolConfig> tools{{ItemId::Pickaxe, {2, 500}},
                                       {ItemId::WateringCan, {2, 500}},
                                       {ItemId::Shovel, {2, 500}},
                                       {ItemId::Sword, {2, 500}}};
    CollisionBox collision{entity_dimensions::PLAYER};
    CollisionBox hitbox{entity_dimensions::PLAYER_HITBOX};

    void validate() const;
};

namespace player_action {
struct OpenChest {
    uint32_t id;
};
struct CloseChest {};
struct TransferItemsTo {
    std::reference_wrapper<Inventory> destination;
    uint8_t slot;
    uint16_t quantity;
};
struct TransferItemsFrom {
    std::reference_wrapper<Inventory> source;
    uint8_t slot;
    uint16_t quantity;
};
struct FaceDirection {
    Direction direction;
};
struct FaceTarget {
    Position target;
};
struct ChangeLocation {
    Zone zone;
    uint8_t level;
    Position position;
    std::optional<InteriorLocation> interior = std::nullopt;
};
struct RestoreLocation {
    Zone zone;
    uint8_t level;
    Position position;
    std::optional<InteriorLocation> interior = std::nullopt;
};
struct UseTool {
    std::chrono::steady_clock::time_point now;
};
struct PerformAction {
    uint16_t energyCost;
    std::chrono::milliseconds interval;
    std::chrono::steady_clock::time_point now;
};
struct Sleep {
    std::optional<Position> bed = std::nullopt;
};
struct SetVitals {
    uint16_t health;
    uint16_t energy;
};
struct RestoreVitals {};
struct ApplyCombatBonus {};
struct ReceiveDamage {
    uint16_t damage;
    std::chrono::steady_clock::time_point now;
};
struct AddGold {
    uint32_t amount;
};
struct SpendGold {
    uint32_t amount;
};
struct AddItem {
    Stack stack;
};
struct AddItemUpTo {
    Stack stack;
};
struct RemoveItem {
    uint8_t slot;
    uint16_t quantity;
};
struct ClearSlot {
    uint8_t slot;
};
struct RemoveItems {
    std::vector<std::pair<uint8_t, uint16_t>> quantities;
};
struct BuyItem {
    Stack stack;
    uint32_t price;
};
struct SellItems {
    std::vector<std::pair<uint8_t, uint16_t>> quantities;
    uint32_t price;
};
}  // namespace player_action

using PlayerAction =
        std::variant<player_action::FaceDirection, player_action::FaceTarget,
                     player_action::ChangeLocation, player_action::RestoreLocation,
                     player_action::UseTool, player_action::PerformAction, player_action::Sleep,
                     player_action::SetVitals, player_action::RestoreVitals,
                     player_action::ApplyCombatBonus, player_action::ReceiveDamage,
                     player_action::AddGold, player_action::SpendGold, player_action::AddItem,
                     player_action::AddItemUpTo, player_action::RemoveItem,
                     player_action::RemoveItems, player_action::ClearSlot, player_action::BuyItem,
                     player_action::SellItems, player_action::OpenChest, player_action::CloseChest,
                     player_action::TransferItemsTo, player_action::TransferItemsFrom>;

struct PlayerActionResult {
    bool applied = false;
    uint32_t amount = 0;
};
