#include "interior_rooms.h"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <utility>

#include "entities/entity_id_generator.h"
#include "player/player_manager.h"

#include "server_constants.h"

InteriorRooms::InteriorRooms(const CollisionBox& playerBox, uint16_t bedRange,
                             uint16_t merchantRange, const PlacementConfig& decorationPlacement,
                             const ChestInteractions& chestInteractions):
        playerBox(playerBox),
        bedRange(bedRange),
        merchantRange(merchantRange),
        decorationPlacement(decorationPlacement),
        chestInteractions(chestInteractions) {}

const Interior& InteriorRooms::commonRoom(const Room& room) {
    return std::visit([](const auto& interior) -> const Interior& { return interior; }, room);
}

bool InteriorRooms::add(const InteriorLayout& layout, EntityIdGenerator& ids) {
    if (find(layout.location) || !Interior::validLayout(layout, playerBox, bedRange))
        return false;
    if (layout.location.interior_id == InteriorId::PlayerHouse) {
        InteriorPlayer house{layout, playerBox, decorationPlacement, chestInteractions};
        if (!house.initializeStorage(layout.chests, ids))
            return false;
        rooms.emplace_back(std::move(house));
    } else {
        if (!layout.chests.empty())
            return false;
        rooms.emplace_back(std::in_place_type<InteriorTown>, layout, playerBox);
    }
    return true;
}

bool InteriorRooms::initialize(const std::vector<InteriorLayout>& layouts, EntityIdGenerator& ids) {
    InteriorRooms prepared{playerBox, bedRange, merchantRange, decorationPlacement,
                           chestInteractions};
    prepared.rooms.reserve(layouts.size());
    auto preparedIds = ids;
    if (!std::all_of(layouts.begin(), layouts.end(),
                     [&](const auto& layout) { return prepared.add(layout, preparedIds); }))
        return false;
    *this = std::move(prepared);
    ids = preparedIds;
    return true;
}

bool InteriorRooms::initializeTown(const std::vector<InteriorLayout>& layouts,
                                   EntityIdGenerator& ids) {
    auto prepared = *this;
    std::erase_if(prepared.rooms, [](const Room& room) {
        return std::holds_alternative<InteriorTown>(room) &&
               commonRoom(room).getOutside().zone == Zone::Town;
    });
    auto preparedIds = ids;
    if (!std::all_of(layouts.begin(), layouts.end(), [&](const auto& layout) {
            return layout.location.interior_id != InteriorId::PlayerHouse &&
                   layout.outside.zone == Zone::Town && prepared.add(layout, preparedIds);
        }))
        return false;
    *this = std::move(prepared);
    ids = preparedIds;
    return true;
}

const InteriorRooms::Room* InteriorRooms::findRoom(const InteriorLocation& location) const {
    const auto found = std::find_if(rooms.begin(), rooms.end(), [&](const auto& room) {
        return commonRoom(room).getLocation() == location;
    });
    if (found == rooms.end()) {
        return nullptr;
    }
    return &*found;
}

InteriorRooms::Room* InteriorRooms::findRoom(const InteriorLocation& location) {
    return const_cast<Room*>(std::as_const(*this).findRoom(location));
}

const Interior* InteriorRooms::find(const InteriorLocation& location) const {
    const auto* room = findRoom(location);
    if (room) {
        return &commonRoom(*room);
    }
    return nullptr;
}

InteriorRooms::RoomView InteriorRooms::all() const {
    return std::ranges::transform_view{rooms, commonRoom};
}

const InteriorRooms::Room* InteriorRooms::roomFor(const PlayerSnapshot& player) const {
    if (player.getZone() == Zone::InsideHouse && player.getInterior()) {
        return findRoom(*player.getInterior());
    }
    return nullptr;
}

InteriorRooms::Room* InteriorRooms::roomFor(const PlayerSnapshot& player) {
    return const_cast<Room*>(std::as_const(*this).roomFor(player));
}

const InteriorPlayer* InteriorRooms::houseFor(const InteriorLocation& location) const {
    return std::get_if<InteriorPlayer>(findRoom(location));
}

InteriorPlayer* InteriorRooms::houseFor(const PlayerSnapshot& player) {
    return std::get_if<InteriorPlayer>(roomFor(player));
}

const InteriorPlayer* InteriorRooms::houseFor(const PlayerSnapshot& player) const {
    return std::get_if<InteriorPlayer>(roomFor(player));
}

bool InteriorRooms::canMove(const PlayerSnapshot& player, const Position& next) const {
    const auto* room = roomFor(player);
    return room && commonRoom(*room).canMove(player, next);
}

bool InteriorRooms::useBed(PlayerManager& players, uint16_t playerId) const {
    const auto* house = houseFor(players.snapshot(playerId));
    return house && house->useBed(players, playerId, bedRange);
}

std::optional<WorldLocation> InteriorRooms::recoveryFor(const PlayerSnapshot& player,
                                                        uint16_t playerId) const {
    const InteriorPlayer* house = nullptr;
    if (player.isSleeping()) {
        house = houseFor(player);
    }
    if (!house && playerId >= 1 && playerId <= 4)
        house = houseFor(
                InteriorLocation{InteriorId::PlayerHouse, static_cast<uint8_t>(playerId - 1)});
    if (house && house->hasBeds())
        return house->recoveryFor(player, bedRange);

    for (const auto& room: rooms) {
        const auto* fallback = std::get_if<InteriorPlayer>(&room);
        if (fallback && fallback->hasBeds())
            return fallback->recoveryFor(player, bedRange);
    }
    return std::nullopt;
}

std::optional<NpcData> InteriorRooms::nearbyMerchant(const PlayerSnapshot& player,
                                                     Direction direction) const {
    const auto* shop = std::get_if<InteriorTown>(roomFor(player));
    if (shop) {
        return shop->nearbyMerchant(player, direction, merchantRange);
    }
    return std::nullopt;
}

InteriorData InteriorRooms::dataFor(const InteriorLocation& location) const {
    const auto* room = find(location);
    if (room) {
        return room->data();
    }
    return InteriorData{location.interior_id, location.house_index, {}, {}};
}

void InteriorRooms::completeMap(ConstMapData& map) const {
    for (const auto& room: all()) {
        const auto& background = room.backgroundData();
        const auto& location = room.getLocation();
        switch (location.interior_id) {
            case InteriorId::PlayerHouse:
                if (map.farm_houses.size() <= location.house_index)
                    map.farm_houses.resize(location.house_index + 1);
                map.farm_houses[location.house_index] = background;
                break;
            case InteriorId::PierresShop:
                map.pierres = background;
                break;
            case InteriorId::RobinsShop:
                map.robins = background;
                break;
            case InteriorId::ClintsShop:
                map.clints = background;
                break;
            case InteriorId::MarniesShop:
                map.marnies = background;
                break;
            case InteriorId::ComunityCenter:
                map.community_center = background;
                break;
        }
    }
}

bool InteriorRooms::useSelectedItem(PlayerManager& players, uint16_t playerId, Direction direction,
                                    EntityIdGenerator& ids,
                                    std::chrono::steady_clock::time_point now) {
    auto* room = houseFor(players.snapshot(playerId));
    return room && room->useSelectedItem(players, playerId, direction, bedRange, ids, now);
}

std::optional<OpenChestData> InteriorRooms::openChestFor(const PlayerSnapshot& player) const {
    const auto* room = houseFor(player);
    if (room) {
        return room->openChestFor(player);
    }
    return std::nullopt;
}

void InteriorRooms::depositInChest(PlayerManager& players, uint16_t playerId,
                                   const ItemTransferDTO& command) {
    auto* room = houseFor(players.snapshot(playerId));
    if (room)
        room->depositInChest(players, playerId, command);
}

void InteriorRooms::withdrawFromChest(PlayerManager& players, uint16_t playerId,
                                      const SelectItemDTO& command) {
    auto* room = houseFor(players.snapshot(playerId));
    if (room)
        room->withdrawFromChest(players, playerId, command);
}

void InteriorRooms::collectNearbyItems(PlayerManager& players, uint16_t playerId,
                                       uint16_t pickupRange) {
    auto* room = houseFor(players.snapshot(playerId));
    if (room)
        room->collectNearbyItems(players, playerId, pickupRange);
}

std::vector<InteriorData> InteriorRooms::storageData() const {
    std::vector<InteriorData> result;
    for (const auto& room: rooms) {
        if (const auto* house = std::get_if<InteriorPlayer>(&room))
            result.push_back(house->data());
    }
    std::sort(result.begin(), result.end(), [](const auto& first, const auto& second) {
        return first.house_index < second.house_index;
    });
    return result;
}

void InteriorRooms::saveInventories(
        std::map<uint32_t, std::map<uint8_t, Stack>>& inventories) const {
    for (const auto& room: rooms) {
        if (const auto* house = std::get_if<InteriorPlayer>(&room))
            house->saveInventories(inventories);
    }
}

void InteriorRooms::restoreStorage(
        const std::vector<InteriorData>& saved,
        const std::map<uint32_t, std::map<uint8_t, Stack>>& inventories) {
    auto prepared = *this;
    for (const auto& data: saved) {
        auto* room = std::get_if<InteriorPlayer>(
                prepared.findRoom({data.interior_id, data.house_index}));
        if (!room)
            throw std::runtime_error(server_constants::INVALID_SAVED_HOUSE_STORAGE);
        room->restoreStorage(data, inventories);
    }
    *this = std::move(prepared);
}
