#pragma once

#include <map>
#include <random>

#include "dungeon/dungeon_types.h"
#include "dungeon/mining/mineral_placement.h"

class MineralGenerator;
class EntityIdGenerator;
class DungeonRooms;
class DungeonCombat;

class DungeonLoader {
private:
    uint8_t densityPercent;
    std::map<uint8_t, uint8_t> densitiesByRoom;
    std::vector<ChestLootStack> loot;
    MineralPlacement placement;
    std::mt19937 random;
    std::map<uint8_t, DungeonRoomLayout> layouts;

    bool generateVisit(const std::map<uint8_t, DungeonRoomLayout>& layout, DungeonRooms& rooms,
                       MineralGenerator& generator, DungeonCombat& combat, EntityIdGenerator& ids);
    bool load(const std::map<uint8_t, DungeonRoomLayout>& layout, DungeonRooms& rooms,
              MineralGenerator& generator, EntityIdGenerator& ids,
              std::mt19937& placementRandom) const;
    std::map<uint8_t, Stack> chestLoot(std::mt19937& random) const;

public:
    DungeonLoader(uint8_t densityPercent, const std::map<uint8_t, uint8_t>& densitiesByRoom,
                  const std::vector<ChestLootStack>& loot, uint32_t seed);
    bool initialize(const std::map<uint8_t, DungeonRoomLayout>& layout, DungeonRooms& rooms,
                    MineralGenerator& generator, DungeonCombat& combat, EntityIdGenerator& ids);
    bool regenerate(DungeonRooms& rooms, MineralGenerator& generator, DungeonCombat& combat,
                    EntityIdGenerator& ids);
};
