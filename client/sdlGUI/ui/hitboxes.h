#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include <SDL2pp/Point.hh>
#include <SDL2pp/Rect.hh>

struct RenderInfo;

class Hitboxes {
private:
    std::vector<SDL2pp::Rect> rects;
    float scale_x = 1.0f;
    float scale_y = 1.0f;
    SDL2pp::Point mouse{-1, -1};

    SDL2pp::Point to_output(int x, int y) const;

public:
    void begin(const RenderInfo& ctx);
    bool add(const SDL2pp::Rect& r);
    std::size_t size() const;
    std::optional<std::size_t> hit(int x, int y) const;
};
