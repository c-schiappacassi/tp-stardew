#include "attack_trigger.h"

void AttackTrigger::observe(EnemyState state, EnemyType type, const Position& pos) {
    if (!edge.update(state == EnemyState::Attacking))
        return;
    const AttackStart start{type, pos};
    notify([&](AttackListener& l) { l.on_attack(start); });
}
