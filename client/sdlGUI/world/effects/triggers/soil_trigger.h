#pragma once

#include <set>
#include <utility>
#include <vector>

#include "trigger.h"
#include "../listeners/soil_listener.h"
#include "position.h"

class SoilTrigger : public Trigger<SoilListener> {
    std::set<std::pair<int, int>> known;
    bool primed = false;

public:
    void observe(const std::vector<Position>& tilled);
};
