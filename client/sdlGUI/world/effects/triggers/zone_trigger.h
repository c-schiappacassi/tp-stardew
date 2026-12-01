#pragma once

#include <optional>

#include "trigger.h"
#include "../listeners/zone_listener.h"
#include "protocol_types.h"

class ZoneTrigger : public Trigger<ZoneListener> {
    std::optional<Zone> last;

public:
    void observe(Zone zone);
};
