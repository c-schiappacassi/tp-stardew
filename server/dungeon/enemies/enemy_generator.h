#pragma once

#include <map>
#include <random>
#include <vector>

#include "dungeon/dungeon_types.h"
#include "entities/entity_id_generator.h"

#include "position.h"

class DungeonRoom;
class Enemy;

class EnemyGenerator {
    EnemySpawnConfig config;
    std::mt19937 random;
    bool populateRoom(DungeonRoom& room, EntityIdGenerator& ids,
                      const std::vector<Position>& reserved);
    bool spawn(DungeonRoom& room, const std::vector<EnemyType>& types, EntityIdGenerator& ids,
               const std::vector<Position>& reserved, uint32_t group, uint32_t pair);
    bool isSpawnPositionValid(const DungeonRoom& room, const Position& position,
                              const std::vector<Position>& reserved,
                              const std::map<uint32_t, Enemy>& enemies) const;

public:
    EnemyGenerator(const EnemySpawnConfig& config, uint32_t seed);
    bool populate(DungeonRoom& room, EntityIdGenerator& ids, const std::vector<Position>& reserved);
    bool spawnOrcs(DungeonRoom& room, EntityIdGenerator& ids, const std::vector<Position>& reserved,
                   uint16_t minimum);
    bool spawnEnemies(DungeonRoom& room, EnemyType type, uint16_t quantity, bool pairs,
                      EntityIdGenerator& ids, const std::vector<Position>& reserved);
    bool roll(uint8_t percent);
    uint16_t gold(uint16_t min, uint16_t max);
};
