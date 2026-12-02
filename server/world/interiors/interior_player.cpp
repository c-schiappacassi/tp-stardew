#include "interior_player.h"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <vector>

#include "entities/entity_id_generator.h"
#include "farm/decorations/decoration_items.h"
#include "player/player_manager.h"

#include "server_constants.h"

InteriorPlayer::InteriorPlayer(const InteriorLayout& layout, const CollisionBox& playerBox,
                               const PlacementConfig& decorationPlacement,
                               const ChestInteractions& chestInteractions):
        Interior(layout, playerBox),
        beds(layout.beds),
        decorationPlacement(decorationPlacement),
        chestInteractions(chestInteractions) {}

bool InteriorPlayer::hasBeds() const { return !beds.empty(); }

bool InteriorPlayer::initializeStorage(const std::vector<ChestSpawn>& initial,
                                       EntityIdGenerator& ids) {
    if (!space.setReservedPositions({entry, exit}))
        return false;
    space.setObstacles(obstacles);
    for (const auto& spawn: initial) {
        try {
            if (ids.getNextId() == 0 ||
                !chests.place(ids.getNextId(), spawn.base, space, spawn.items))
                return false;
        } catch (const std::invalid_argument&) {
            return false;
        }
        ids.generate();
    }
    return true;
}

bool InteriorPlayer::canMove(const PlayerSnapshot& player, const Position& next) const {
    if (player.isSleeping() && next.getX() == player.getPosition().getX() &&
        next.getY() == player.getPosition().getY() &&
        std::any_of(beds.begin(), beds.end(), [&](const auto& bed) {
            return bed.getX() == next.getX() && bed.getY() == next.getY();
        }))
        return true;
    return canWalk(player.getCollisionBounds(next));
}

bool InteriorPlayer::useBed(PlayerManager& players, uint16_t playerId, uint16_t bedRange) const {
    const auto player = players.snapshot(playerId);
    if (!player.canAct())
        return false;
    const auto bed = std::find_if(beds.begin(), beds.end(), [&](const auto& candidate) {
        return canApproachBed(player.getPosition(), candidate, bedRange);
    });
    if (bed == beds.end())
        return false;
    return players
            .apply(playerId,
                   player_action::Sleep{Position{
                           bed->getX(), bed->getY() + server_constants::BED_SLEEP_OFFSET_Y}})
            .applied;
}

std::optional<WorldLocation> InteriorPlayer::recoveryFor(const PlayerSnapshot& player,
                                                         uint16_t bedRange) const {
    const auto reachable = walkingMap().reachableFromBase(entry);
    const auto positions = reachable.walkableBasePositions();
    for (const auto& bed: beds) {
        const Position foot{bed.getX(), bed.getY() + space.getMap().getCellSize()};
        const auto canRecover = [&](const Position& position) {
            return canWalk(player.getCollisionBounds(position)) &&
                   canApproachBed(position, bed, bedRange);
        };
        if (reachable.isWalkableBase(foot) && canRecover(foot))
            return WorldLocation{Zone::InsideHouse, 0, getLocation(), foot};
        const auto found = std::find_if(positions.begin(), positions.end(), canRecover);
        if (found != positions.end())
            return WorldLocation{Zone::InsideHouse, 0, getLocation(), *found};
    }
    return std::nullopt;
}

InteriorData InteriorPlayer::data() const {
    auto result = Interior::data();
    result.furniture = chests.furnitureData();
    result.loot = groundItems.getPublicData();
    for (const auto& [id, decoration]: decorations.getDecorations())
        result.furniture.push_back(decoration.getPublicData());
    return result;
}

bool InteriorPlayer::useSelectedItem(PlayerManager& players, uint16_t playerId, Direction direction,
                                     uint16_t bedRange, EntityIdGenerator& ids,
                                     std::chrono::steady_clock::time_point now) {
    const auto player = players.snapshot(playerId);
    if (!player.canAct() || player.getZone() != Zone::InsideHouse ||
        player.getInterior() != getLocation())
        return false;
    auto placementObstacles = obstacles;
    for (const auto id: players.connectedPlayerIds()) {
        const auto other = players.snapshot(id);
        if (other.getZone() == Zone::InsideHouse && other.getInterior() == getLocation())
            placementObstacles.push_back(other.getCollisionBounds(other.getPosition()));
    }
    space.setObstacles(placementObstacles);
    if (const auto handled = chestInteractions.interact(
                players, playerId, chests, space, space.getMap(), groundItems, direction, ids, now))
        return *handled;
    if (const auto handled = interactWithDecoration(players, playerId, direction, ids, now))
        return *handled;
    return useBed(players, playerId, bedRange);
}

std::optional<bool> InteriorPlayer::interactWithDecoration(
        PlayerManager& players, uint16_t playerId, Direction direction, EntityIdGenerator& ids,
        std::chrono::steady_clock::time_point now) {
    const auto player = players.snapshot(playerId);
    const auto* selected = player.getSelectedItem();
    if (!selected ||
        (selected->item_id != ItemId::Shovel && !Decoration::isDecoration(selected->item_id)))
        return std::nullopt;
    const auto& terrain = space.getMap();
    const bool shovel = selected->item_id == ItemId::Shovel;
    CollisionBox box{entity_dimensions::DECORATION};
    if (!shovel) {
        box = Decoration::collisionBoxFor(selected->item_id, direction);
    }
    const auto position = terrain.findAdjacentPosition(
            player.getPosition(), direction, player.getCollisionBounds(player.getPosition()), box,
            decorationPlacement.range);
    if (shovel) {
        const auto& items = decorations.getDecorations();
        const auto target = std::find_if(items.begin(), items.end(), [&](const auto& entry) {
            return position && entry.second.getBounds().intersects(box.at(*position));
        });
        if (target == items.end())
            return std::nullopt;
        if (!player.canUseTool(now) ||
            !groundItems.drop(target->second.getPosition(), target->second.getItem(), 1,
                              Quality::None, ids))
            return false;
        decorations.remove(target->first, space);
    } else {
        if (!position || !player.canPerformAction(now) || ids.getNextId() == 0)
            return false;
        const auto id = ids.getNextId();
        if (!decorations.place(id, *position, selected->item_id, space, direction))
            return false;
        if (!players.apply(playerId, player_action::RemoveItem{player.getSelectedSlot(), 1})
                     .applied) {
            decorations.remove(id, space);
            return false;
        }
        ids.generate();
    }
    players.apply(playerId, player_action::CloseChest{});
    players.apply(playerId, player_action::FaceDirection{direction});
    if (shovel)
        return players.apply(playerId, player_action::UseTool{now}).applied;
    const auto& placementAction = decorationPlacement.action;
    return players
            .apply(playerId,
                   player_action::PerformAction{
                           placementAction.energyCost,
                           std::chrono::milliseconds{placementAction.intervalMs}, now})
            .applied;
}

std::optional<OpenChestData> InteriorPlayer::openChestFor(const PlayerSnapshot& player) const {
    return chestInteractions.contentsFor(player, chests, space.getMap());
}

void InteriorPlayer::depositInChest(PlayerManager& players, uint16_t playerId,
                                    const ItemTransferDTO& command) {
    chestInteractions.deposit(players, playerId, chests, space.getMap(), command);
}

void InteriorPlayer::withdrawFromChest(PlayerManager& players, uint16_t playerId,
                                       const SelectItemDTO& command) {
    chestInteractions.withdraw(players, playerId, chests, space.getMap(), command);
}

void InteriorPlayer::collectNearbyItems(PlayerManager& players, uint16_t playerId,
                                        uint16_t pickupRange) {
    const auto player = players.snapshot(playerId);
    groundItems.collect(players, playerId, pickupRange, [&](const auto& position) {
        return space.getMap().hasClearPath(player.getPosition(), position);
    });
}

void InteriorPlayer::saveInventories(
        std::map<uint32_t, std::map<uint8_t, Stack>>& inventories) const {
    inventories.merge(chests.inventories());
}

void InteriorPlayer::restoreStorage(
        const InteriorData& saved,
        const std::map<uint32_t, std::map<uint8_t, Stack>>& inventories) {
    chests = ChestManager{};
    decorations = DecorationManager{};
    space.clearOccupants();
    space.setObstacles(obstacles);
    for (const auto& item: saved.furniture) {
        if (item.type != FurnitureId::Chest)
            continue;
        const auto contents = inventories.find(item.id);
        if (contents == inventories.end() ||
            !chests.place(item.id, item.pos, space, contents->second))
            throw std::runtime_error(server_constants::INVALID_SAVED_CHEST_FURNITURE_OR_CONTENTS);
    }
    auto loot = saved.loot;
    for (const auto& item: saved.furniture) {
        if (item.type == FurnitureId::Chest)
            continue;
        const ItemId decoration = decoration_items::itemFor(item.type);
        if (item.type > FurnitureId::Chest || !Decoration::isDecoration(decoration) ||
            item.dir < Direction::Up || item.dir > Direction::Right)
            throw std::runtime_error(server_constants::INVALID_SAVED_HOUSE_DECORATION);
        if (!decorations.place(item.id, item.pos, decoration, space, item.dir))
            loot.push_back(
                    LootData{item.id, item.pos, decoration, 1, Quality::None, LootKind::Item});
    }
    groundItems.restoreItems(loot);
}
