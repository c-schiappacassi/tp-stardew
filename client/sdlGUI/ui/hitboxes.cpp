#include "hitboxes.h"

#include <algorithm>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../render_info.h"

SDL2pp::Point Hitboxes::to_output(int x, int y) const {
    return SDL2pp::Point(static_cast<int>(static_cast<float>(x) * scale_x),
                         static_cast<int>(static_cast<float>(y) * scale_y));
}

void Hitboxes::begin(const RenderInfo& ctx) {
    int window_w = 0, window_h = 0;
    if (SDL_Window* window = SDL_RenderGetWindow(ctx.r.Get())) {
        SDL_GetWindowSize(window, &window_w, &window_h);
    }
    const SDL2pp::Point out = ctx.r.GetOutputSize();
    scale_x = window_w > 0 ? static_cast<float>(out.x) / static_cast<float>(window_w) : 1.0f;
    scale_y = window_h > 0 ? static_cast<float>(out.y) / static_cast<float>(window_h) : 1.0f;

    int mx = 0, my = 0;
    SDL_GetMouseState(&mx, &my);
    mouse = to_output(mx, my);
    rects.clear();
}

bool Hitboxes::add(const SDL2pp::Rect& r) {
    rects.push_back(r);
    return r.Contains(mouse);
}

std::size_t Hitboxes::size() const { return rects.size(); }

std::optional<std::size_t> Hitboxes::hit(int x, int y) const {
    const SDL2pp::Point p = to_output(x, y);
    const auto found = std::find_if(rects.begin(), rects.end(),
                                    [&p](const auto& rect) { return rect.Contains(p); });
    if (found == rects.end())
        return std::nullopt;
    return static_cast<std::size_t>(found - rects.begin());
}
