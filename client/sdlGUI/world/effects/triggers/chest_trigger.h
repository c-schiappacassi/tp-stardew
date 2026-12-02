#pragma once

#include "../listeners/chest_listener.h"

#include "position.h"
#include "rising_edge.h"
#include "trigger.h"

class ChestTrigger: public Trigger<ChestListener> {
    RisingEdge opening;
    RisingEdge closing;

public:
    void observe(bool open, const Position& pos);
};
