#include "tool_frame.h"

void ToolFrame::draw(const RenderInfo& ctx, const SDL2pp::Point& anchor, bool flip) const {
    sprite.draw(ctx, anchor, {.flip = flip, .angle = angle, .pivot = pivot});
}
