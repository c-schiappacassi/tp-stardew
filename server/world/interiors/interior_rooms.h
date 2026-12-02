#pragma once

#include <map>
#include <ranges>
#include <variant>
#include <vector>

#include "interior_player.h"
#include "interior_town.h"

class InteriorRooms {
private:
    using Room = std::variant<InteriorPlayer, InteriorTown>;
    using RoomView = std::ranges::transform_view<std::ranges::ref_view<const std::vector<Room>>,
                                                 const Interior& (*)(const Room&)>;
    std::vector<Room> rooms;
    CollisionBox playerBox;
    uint16_t bedRange;
    uint16_t merchantRange;
    PlacementConfig decorationPlacement;
    ChestInteractions chestInteractions;

    static const Interior& commonRoom(const Room& room);
    bool add(const InteriorLayout& layout, EntityIdGenerator& ids);
    Room* findRoom(const InteriorLocation& location);
    const Room* findRoom(const InteriorLocation& location) const;
    Room* roomFor(const PlayerSnapshot& player);
    const Room* roomFor(const PlayerSnapshot& player) const;
    const InteriorPlayer* houseFor(const InteriorLocation& location) const;
    InteriorPlayer* houseFor(const PlayerSnapshot& player);
    const InteriorPlayer* houseFor(const PlayerSnapshot& player) const;

public:
    InteriorRooms(const CollisionBox& playerBox, uint16_t bedRange, uint16_t merchantRange,
                  const PlacementConfig& decorationPlacement,
                  const ChestInteractions& chestInteractions);
    bool initialize(const std::vector<InteriorLayout>& layouts, EntityIdGenerator& ids);
    bool initializeTown(const std::vector<InteriorLayout>& layouts, EntityIdGenerator& ids);
    const Interior* find(const InteriorLocation& location) const;
    RoomView all() const;

    bool canMove(const PlayerSnapshot& player, const Position& next) const;
    bool useBed(PlayerManager& players, uint16_t playerId) const;
    std::optional<WorldLocation> recoveryFor(const PlayerSnapshot& player, uint16_t playerId) const;
    std::optional<NpcData> nearbyMerchant(const PlayerSnapshot& player, Direction direction) const;
    InteriorData dataFor(const InteriorLocation& location) const;
    void completeMap(ConstMapData& map) const;
    bool useSelectedItem(PlayerManager& players, uint16_t playerId, Direction direction,
                         EntityIdGenerator& ids, std::chrono::steady_clock::time_point now);
    std::optional<OpenChestData> openChestFor(const PlayerSnapshot& player) const;
    void depositInChest(PlayerManager& players, uint16_t playerId, const ItemTransferDTO& command);
    void withdrawFromChest(PlayerManager& players, uint16_t playerId, const SelectItemDTO& command);
    void collectNearbyItems(PlayerManager& players, uint16_t playerId, uint16_t pickupRange);
    std::vector<InteriorData> storageData() const;
    void saveInventories(std::map<uint32_t, std::map<uint8_t, Stack>>& inventories) const;
    void restoreStorage(const std::vector<InteriorData>& saved,
                        const std::map<uint32_t, std::map<uint8_t, Stack>>& inventories);
};
