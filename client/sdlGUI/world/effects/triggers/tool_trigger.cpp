#include "tool_trigger.h"

void ToolTrigger::observe(PlayerState state, const std::optional<ItemId>& held, Direction dir,
                          const Position& pos) {
    const bool using_now = state == PlayerState::UsingTool && held.has_value();
    if (using_now && !was_using) {
        const ToolUse use{*held, dir, pos};
        notify([&](ToolListener& l) { l.on_tool_use(use); });
    }
    was_using = using_now;
}
