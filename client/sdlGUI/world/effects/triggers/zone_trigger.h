#pragma once

#include <optional>

#include "../listeners/zone_listener.h"

#include "protocol_types.h"
#include "trigger.h"

class ZoneTrigger: public Trigger<ZoneListener> {
    std::optional<Zone> last;

public:
    void observe(Zone zone);
};
