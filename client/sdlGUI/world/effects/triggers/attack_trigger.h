#pragma once

#include "../listeners/attack_listener.h"

#include "position.h"
#include "protocol_types.h"
#include "rising_edge.h"
#include "trigger.h"

class AttackTrigger: public Trigger<AttackListener> {
    RisingEdge edge;

public:
    void observe(EnemyState state, EnemyType type, const Position& pos);
};
