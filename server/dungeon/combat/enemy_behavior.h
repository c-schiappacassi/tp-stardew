#pragma once

#include <vector>

#include "dungeon/enemies/enemy.h"
#include "player/queries/player_query_types.h"

class DungeonRoom;
struct CombatContext;

namespace enemy_behavior {
void refreshVampirePairs(DungeonRoom& room);
void update(CombatContext& context, DungeonRoom& room, const std::vector<Combatant>& players,
            CombatTime elapsed);
}  // namespace enemy_behavior
