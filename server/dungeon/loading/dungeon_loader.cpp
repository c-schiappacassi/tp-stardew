#include "dungeon_loader.h"

#include <algorithm>
#include <utility>

#include "dungeon/combat/dungeon_combat.h"
#include "dungeon/mining/mineral_generator.h"
#include "dungeon/rooms/dungeon_rooms.h"
#include "entities/entity_id_generator.h"

std::map<uint8_t, Stack> DungeonLoader::chestLoot(std::mt19937& random) const {
    std::map<uint8_t, Stack> result;
    for (std::size_t slot = 0; slot < loot.size(); ++slot) {
        const auto& stack = loot[slot];
        const auto index = stack.items.size() == 1 ? 0 :
                                                     std::uniform_int_distribution<std::size_t>{
                                                             0, stack.items.size() - 1}(random);
        const auto quantity = std::uniform_int_distribution<uint16_t>{stack.minQuantity,
                                                                      stack.maxQuantity}(random);
        result.emplace(static_cast<uint8_t>(slot),
                       Stack{stack.items[index], quantity, Quality::None});
    }
    return result;
}

DungeonLoader::DungeonLoader(uint8_t densityPercent,
                             const std::map<uint8_t, uint8_t>& densitiesByRoom,
                             const std::vector<ChestLootStack>& loot, uint32_t seed):
        densityPercent(densityPercent),
        densitiesByRoom(densitiesByRoom),
        loot(loot),
        random(seed) {}

bool DungeonLoader::initialize(const std::map<uint8_t, DungeonRoomLayout>& layout,
                               DungeonRooms& rooms, MineralGenerator& generator,
                               DungeonCombat& combat, EntityIdGenerator& ids) {
    auto preparedLayouts = layout;
    for (auto& [number, roomLayout]: preparedLayouts) {
        roomLayout.reservedPositions.insert(roomLayout.reservedPositions.end(),
                                            roomLayout.passages.extraExits.begin(),
                                            roomLayout.passages.extraExits.end());
        for (const auto& trap: roomLayout.traps) roomLayout.reservedPositions.push_back(trap.pos);
        if (number == DUNGEON_ROOM_COUNT && !roomLayout.passages.nextRoom) {
            auto candidates = roomLayout.terrain.walkableBasePositions();
            std::reverse(candidates.begin(), candidates.end());
            for (const auto& position: candidates) {
                const auto& map = roomLayout.terrain;
                const auto& passages = roomLayout.passages;
                const auto bounds = CollisionBox{entity_dimensions::DECORATION}.at(position);
                if (!map.isWalkable(bounds) || map.sameBaseCell(position, passages.entry) ||
                    map.sameBaseCell(position, passages.exit) ||
                    !map.hasBasePath(passages.entry, position) ||
                    std::any_of(roomLayout.reservedPositions.begin(),
                                roomLayout.reservedPositions.end(),
                                [&](const auto& reserved) {
                                    return map.sameBaseCell(position, reserved);
                                }) ||
                    std::any_of(
                            roomLayout.chests.begin(), roomLayout.chests.end(),
                            [&](const auto& chest) {
                                return bounds.intersects(
                                        CollisionBox{entity_dimensions::DECORATION}.at(chest.base));
                            }))
                    continue;
                roomLayout.passages.nextRoom = position;
                break;
            }
        }
    }
    if (!generateVisit(preparedLayouts, rooms, generator, combat, ids))
        return false;
    layouts = std::move(preparedLayouts);
    return true;
}

bool DungeonLoader::regenerate(DungeonRooms& rooms, MineralGenerator& generator,
                               DungeonCombat& combat, EntityIdGenerator& ids) {
    return generateVisit(layouts, rooms, generator, combat, ids);
}

bool DungeonLoader::generateVisit(const std::map<uint8_t, DungeonRoomLayout>& layout,
                                  DungeonRooms& rooms, MineralGenerator& generator,
                                  DungeonCombat& combat, EntityIdGenerator& ids) {
    DungeonRooms preparedRooms;
    auto preparedGenerator = generator;
    auto preparedIds = ids;
    auto preparedRandom = random;
    if (!load(layout, preparedRooms, preparedGenerator, preparedIds, preparedRandom) ||
        !combat.startVisit(preparedRooms, layout, preparedIds))
        return false;

    rooms = std::move(preparedRooms);
    generator = std::move(preparedGenerator);
    ids = preparedIds;
    random = preparedRandom;
    return true;
}

bool DungeonLoader::load(const std::map<uint8_t, DungeonRoomLayout>& layout, DungeonRooms& rooms,
                         MineralGenerator& generator, EntityIdGenerator& ids,
                         std::mt19937& placementRandom) const {
    if (layout.size() != DUNGEON_ROOM_COUNT || densityPercent > 100)
        return false;
    for (const auto& [number, density]: densitiesByRoom) {
        if (number < 1 || number > DUNGEON_ROOM_COUNT || density > 100)
            return false;
    }
    for (auto& [number, room]: rooms) {
        const auto it = layout.find(number);
        if (it == layout.end())
            return false;
        const auto& data = it->second;
        auto initialChests = data.chests;
        if (!initialChests.empty() &&
            std::none_of(initialChests.begin(), initialChests.end(),
                         [](const auto& chest) { return !chest.items.empty(); }))
            initialChests.front().items = chestLoot(placementRandom);
        if (!room.initialize(data.terrain, data.passages, data.reservedPositions, initialChests,
                             ids))
            return false;
        if (data.chests.empty()) {
            const auto candidates =
                    placement.choose(room, 100, data.reservedPositions, placementRandom);
            if (!candidates)
                return false;
            const auto loot = chestLoot(placementRandom);
            bool placed = false;
            for (const auto& position: *candidates) {
                if (!data.terrain.hasBasePath(data.passages.entry, position))
                    continue;
                if (room.initialize(data.terrain, data.passages, data.reservedPositions,
                                    {{position, loot}}, ids)) {
                    placed = true;
                    break;
                }
            }
            if (!placed)
                return false;
        }
    }
    for (auto& [number, room]: rooms) {
        const auto override = densitiesByRoom.find(number);
        auto density = densityPercent;
        if (override != densitiesByRoom.end()) {
            density = override->second;
        }
        const auto positions = placement.choose(room, density, layout.at(number).reservedPositions,
                                                placementRandom);
        if (!positions)
            return false;
        for (const auto& position: *positions) {
            if (ids.getNextId() == 0)
                return false;
            auto mineral = generator.create(ids.generate(), number, position);
            if (!mineral || !room.addMineral(std::move(*mineral)))
                return false;
        }
    }
    return true;
}
