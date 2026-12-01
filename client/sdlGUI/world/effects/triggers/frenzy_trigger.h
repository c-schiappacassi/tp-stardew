#pragma once

#include "../listeners/frenzy_listener.h"

#include "position.h"
#include "protocol_types.h"
#include "rising_edge.h"
#include "trigger.h"

class FrenzyTrigger: public Trigger<FrenzyListener> {
    RisingEdge edge;

public:
    void observe(bool frenzied, EnemyType type, const Position& pos);
};
