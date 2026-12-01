#include "static_sprite_view.h"

#include <algorithm>

StaticSpriteView::StaticSpriteView(Position pos, const Sprite& s, bool flip,
                                   std::optional<int> sort_y):
        pos(pos),
        sprite(&s),
        flip(flip),
        center_x(static_cast<int>(pos.getX()) + s.get_dx(flip) + s.get_width() / 2),
        center_y(static_cast<int>(pos.getY()) + s.get_dy() + s.get_height() / 2),
        radius(std::max(s.get_width(), s.get_height())),
        sort_key(static_cast<float>(
                sort_y.value_or(static_cast<int>(pos.getY()) + s.get_dy() + s.get_height()))) {}

bool StaticSpriteView::visible(const RenderInfo& ctx) const {
    return on_screen(ctx, center_x, center_y, radius);
}

std::optional<float> StaticSpriteView::depth(const RenderInfo& ctx) const {
    if (!visible(ctx))
        return std::nullopt;
    return sort_key;
}

void StaticSpriteView::draw(const RenderInfo& ctx) { sprite->draw_at(ctx, pos, {.flip = flip}); }
