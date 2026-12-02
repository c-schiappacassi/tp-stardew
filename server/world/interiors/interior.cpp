#include "interior.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "commerce/shop_products.h"
#include "common/map/map_rules.h"
#include "entities/furniture_manager.h"
#include "player/queries/player_snapshot.h"

#include "server_constants.h"

bool Interior::validPosition(const Position& position) {
    return position.getX() >= 0 && position.getY() >= 0 &&
           position.getX() <= std::numeric_limits<uint16_t>::max() &&
           position.getY() <= std::numeric_limits<uint16_t>::max();
}

Interior::Interior(const InteriorLayout& layout, const CollisionBox& playerBox):
        location(layout.location),
        outside(layout.outside),
        extraOutside(layout.extraOutside),
        returnPosition(layout.returnPosition),
        background(layout.background),
        playerBox(playerBox),
        entry(layout.entry),
        exit(layout.exit) {
    for (const auto& bed: layout.beds) {
        background.furniture.push_back({bed, FurnitureId::Bed, Direction::None});
        background.furniture.push_back({bed, FurnitureId::BedSheet, Direction::None});
    }
    for (const auto& item: background.furniture) {
        const auto& definition = FurnitureManager::definitionFor(item.id, item.dir);
        if (definition.blocksMovement)
            obstacles.push_back(definition.collision.at(item.pos));
    }
    if (background.interior && background.interior->npc)
        obstacles.push_back(CollisionBox{entity_dimensions::NPC}.at(background.interior->npc->pos));
    space.setMap(layout.terrain);
}

Interior::~Interior() = default;

bool Interior::validLayout(const InteriorLayout& room, const CollisionBox& playerBox,
                           uint16_t bedRange) {
    const CollisionBox npcBox{entity_dimensions::NPC};
    if (room.location.interior_id > InteriorId::ComunityCenter ||
        (room.location.interior_id == InteriorId::PlayerHouse &&
         room.location.house_index >= map_rules::MAX_FARM_HOUSES) ||
        (room.location.interior_id != InteriorId::PlayerHouse && room.location.house_index != 0) ||
        (room.outside.zone != Zone::Farm && room.outside.zone != Zone::Town) ||
        room.outside.level != 0 || room.outside.interior || !validPosition(room.outside.position) ||
        !validPosition(room.returnPosition) || !validPosition(room.entry) ||
        !validPosition(room.exit))
        return false;
    if (room.background.interior && room.background.interior->npc) {
        const auto& npc = *room.background.interior->npc;
        const auto expected = shop_products::merchantForInterior(room.location.interior_id);
        const auto bounds = npcBox.at(npc.pos);
        if (!expected || *expected != npc.id || !validPosition(npc.pos) ||
            !room.terrain.isWalkable(bounds))
            return false;
    }
    std::vector<CollisionBounds> occupiedBeds;
    const auto& bedBox =
            FurnitureManager::definitionFor(FurnitureId::Bed, Direction::None).collision;
    for (const auto& bed: room.beds) {
        const auto bounds = bedBox.at(bed);
        if (!validPosition(bed) || !room.terrain.isWalkable(bounds) ||
            (room.background.interior && room.background.interior->npc &&
             bounds.intersects(npcBox.at(room.background.interior->npc->pos))) ||
            std::any_of(occupiedBeds.begin(), occupiedBeds.end(),
                        [&](const auto& other) { return bounds.intersects(other); }))
            return false;
        occupiedBeds.push_back(bounds);
    }
    const Interior interior{room, playerBox};
    return interior.canWalk(playerBox.at(room.entry)) &&
           interior.canWalk(playerBox.at(room.exit)) &&
           interior.hasAccessibleLayout(room.beds, bedRange);
}

bool Interior::canApproachBed(const Position& position, const Position& bed, uint16_t range) const {
    const int dx = bed.getX() - position.getX();
    const int dy = bed.getY() - position.getY();
    const int steps = std::max(std::abs(dx), std::abs(dy));
    if (steps > range)
        return false;
    const int divisor = std::max(1, steps);
    for (int step = 0; step <= steps; ++step) {
        const Position point{position.getX() + dx * step / divisor,
                             position.getY() + dy * step / divisor};
        if (!space.canWalk(playerBox.at(point)))
            return false;
    }
    return true;
}

ZoneMap Interior::walkingMap() const {
    const auto& terrain = space.getMap();
    const auto positions = terrain.walkableBasePositions();
    int rows = 0;
    int columns = 0;
    for (const auto& position: positions) {
        const auto cell = terrain.baseCellAt(position).value();
        rows = std::max(rows, cell.first + 1);
        columns = std::max(columns, cell.second + 1);
    }
    std::vector<std::vector<bool>> floor(rows, std::vector<bool>(columns, false));
    for (const auto& position: positions) {
        const auto cell = terrain.baseCellAt(position).value();
        floor[cell.first][cell.second] = canWalk(playerBox.at(position));
    }
    return ZoneMap{floor, terrain.getCellSize()};
}

bool Interior::hasAccessibleLayout(const std::vector<Position>& beds, uint16_t bedRange) const {
    const auto reachable = walkingMap().reachableFromBase(entry);
    if (!reachable.isWalkableBase(exit))
        return false;
    const auto positions = reachable.walkableBasePositions();
    return std::all_of(beds.begin(), beds.end(), [&](const auto& bed) {
        return std::any_of(positions.begin(), positions.end(), [&](const auto& position) {
            return canApproachBed(position, bed, bedRange);
        });
    });
}

const InteriorLocation& Interior::getLocation() const { return location; }
const WorldLocation& Interior::getOutside() const { return outside; }
const std::vector<Position>& Interior::getExtraOutside() const { return extraOutside; }
const Position& Interior::getReturnPosition() const { return returnPosition; }
const Position& Interior::getEntry() const { return entry; }
const Position& Interior::getExit() const { return exit; }
bool Interior::sameBaseCell(const Position& first, const Position& second) const {
    return space.getMap().sameBaseCell(first, second);
}

bool Interior::canWalk(const CollisionBounds& bounds) const {
    return space.canWalk(bounds) &&
           std::none_of(obstacles.begin(), obstacles.end(),
                        [&](const auto& obstacle) { return obstacle.intersects(bounds); });
}

bool Interior::canMove(const PlayerSnapshot& player, const Position& next) const {
    return canWalk(player.getCollisionBounds(next));
}

const BackgroundData& Interior::backgroundData() const { return background; }

InteriorData Interior::data() const { return {location.interior_id, location.house_index, {}, {}}; }
