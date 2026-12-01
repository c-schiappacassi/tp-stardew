#pragma once

#include <algorithm>
#include <optional>

#include <SDL2pp/SDL2pp.hh>

class Camera {
private:
    static constexpr float TEXELS_PER_UNIT = 1.0f;

    int center_x = 0;
    int center_y = 0;
    int viewport_w;
    int viewport_h;
    int zoom;
    std::optional<SDL2pp::Point> world_size;

    int clamp_axis(int target, int world, int viewport) const;

    static int to_texels(int world_units);

    static int floor_div(int a, int b);

public:
    explicit Camera(int viewport_w, int viewport_h, int zoom);

    void set_viewport(int w, int h);

    void set_world_size(std::optional<SDL2pp::Point> size);

    void center_on(int world_x, int world_y);

    SDL2pp::Point world_to_screen(int world_x, int world_y) const;

    SDL2pp::Point screen_to_world(int screen_x, int screen_y) const;

    bool is_visible(int world_x, int world_y, int radius_px) const;

    int get_zoom() const;
};
