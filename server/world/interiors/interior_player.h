#pragma once

#include <chrono>
#include <map>
#include <vector>

#include "chests/chest_manager.h"
#include "farm/decorations/decoration_manager.h"
#include "items/ground_items.h"

#include "interior.h"

class PlayerManager;

class InteriorPlayer final: public Interior {
private:
    std::vector<Position> beds;
    ChestManager chests;
    DecorationManager decorations;
    GroundItems groundItems;

    std::optional<bool> interactWithDecoration(PlayerManager& players, uint16_t playerId,
                                               Direction direction, EntityIdGenerator& ids,
                                               std::chrono::steady_clock::time_point now);

public:
    explicit InteriorPlayer(const InteriorLayout& layout);
    bool initializeStorage(const std::vector<ChestSpawn>& initial, EntityIdGenerator& ids);
    bool hasBeds() const;
    bool canMove(const PlayerSnapshot& player, const Position& next) const override;
    bool useBed(PlayerManager& players, uint16_t playerId) const;
    std::optional<WorldLocation> recoveryFor(const PlayerSnapshot& player) const;
    InteriorData data() const override;
    bool useSelectedItem(PlayerManager& players, uint16_t playerId, Direction direction,
                         EntityIdGenerator& ids, std::chrono::steady_clock::time_point now);
    std::optional<OpenChestData> openChestFor(const PlayerSnapshot& player) const;
    void depositInChest(PlayerManager& players, uint16_t playerId, const ItemTransferDTO& command);
    void withdrawFromChest(PlayerManager& players, uint16_t playerId, const SelectItemDTO& command);
    void collectNearbyItems(PlayerManager& players, uint16_t playerId);
    void saveInventories(std::map<uint32_t, std::map<uint8_t, Stack>>& inventories) const;
    void restoreStorage(const InteriorData& saved,
                        const std::map<uint32_t, std::map<uint8_t, Stack>>& inventories);
};
