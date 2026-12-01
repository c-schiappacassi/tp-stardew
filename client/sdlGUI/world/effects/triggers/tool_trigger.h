#pragma once

#include <optional>

#include "../listeners/tool_listener.h"

#include "position.h"
#include "protocol_types.h"
#include "trigger.h"

class ToolTrigger: public Trigger<ToolListener> {
    bool was_using = false;

public:
    void observe(PlayerState state, const std::optional<ItemId>& held, Direction dir,
                 const Position& pos);
};
