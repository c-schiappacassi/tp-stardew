#include "draw_helpers.h"

#include <algorithm>
#include <cmath>

SDL2pp::Rect rect_centered_on(const SDL2pp::Point& center, int w, int h) {
    return SDL2pp::Rect(center.x - w / 2, center.y - h / 2, w, h);
}

bool on_screen(const RenderInfo& ctx, int world_x, int world_y, int radius_world) {
    return ctx.cam.is_visible(world_x, world_y, radius_world * ctx.cam.get_zoom());
}

bool on_screen(const RenderInfo& ctx, const Position& pos, int radius_world) {
    return on_screen(ctx, pos.getX(), pos.getY(), radius_world);
}

std::optional<float> depth_if_visible(const RenderInfo& ctx, const Position& pos, int radius_world,
                                      int y_offset) {
    if (!on_screen(ctx, pos, radius_world)) {
        return std::nullopt;
    }
    return static_cast<float>(static_cast<int>(pos.getY()) + y_offset);
}

int bob_offset(const RenderInfo& ctx, int amplitude, double speed, double phase) {
    return static_cast<int>(
            std::lround(std::sin(static_cast<double>(ctx.it) * speed + phase) * amplitude));
}

SDL2pp::Rect scaled_rect(const SDL2pp::Rect& area, const Sprite& s, bool cover) {
    const int sw = std::max(1, s.get_width()), sh = std::max(1, s.get_height());
    int w = area.w, h = area.h;
    if (cover) {
        const double k =
                std::max(static_cast<double>(area.w) / sw, static_cast<double>(area.h) / sh);
        w = static_cast<int>(std::ceil(sw * k));
        h = static_cast<int>(std::ceil(sh * k));
    } else if (static_cast<long long>(area.w) * sh <= static_cast<long long>(area.h) * sw) {
        h = static_cast<int>(static_cast<long long>(sh) * area.w / sw);
    } else {
        w = static_cast<int>(static_cast<long long>(sw) * area.h / sh);
    }
    w = std::max(1, w);
    h = std::max(1, h);
    return SDL2pp::Rect(area.x + (area.w - w) / 2, area.y + (area.h - h) / 2, w, h);
}
