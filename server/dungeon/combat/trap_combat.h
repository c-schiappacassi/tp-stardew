#pragma once

#include <random>
#include <vector>

#include "dungeon/dungeon_types.h"
#include "player/queries/player_query_types.h"

class DungeonRoom;
class EntityIdGenerator;
struct CombatContext;
struct DungeonTrapConfig;

namespace trap_combat {
bool populate(DungeonRoom& room, const DungeonRoomLayout& layout, const DungeonTrapConfig& config,
              EntityIdGenerator& ids, std::mt19937& random);
void update(CombatContext& context, DungeonRoom& room, const std::vector<Combatant>& players);
}  // namespace trap_combat
