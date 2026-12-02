#pragma once

#include <random>
#include <vector>

#include "dungeon/contracts/dungeon_layout.h"
#include "player/queries/player_query_types.h"

class DungeonRoom;
class EntityIdGenerator;
struct CombatContext;
struct EnemyConfig;

namespace trap_combat {
bool populate(DungeonRoom& room, const DungeonRoomLayout& layout, const EnemyConfig& config,
              EntityIdGenerator& ids, std::mt19937& random);
void update(CombatContext& context, DungeonRoom& room, const std::vector<Combatant>& players);
}  // namespace trap_combat
