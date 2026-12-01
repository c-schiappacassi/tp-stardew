#include "camera.h"

#include <algorithm>

Camera::Camera(int viewport_w, int viewport_h, int zoom):
        viewport_w(viewport_w), viewport_h(viewport_h), zoom(zoom) {}

int Camera::clamp_axis(int target, int world, int viewport) const {
    const int half = (viewport + 2 * zoom - 1) / (2 * zoom);
    if (half > world - half) {
        return world / 2;
    }
    return std::clamp(target, half, world - half);
}

int Camera::to_texels(int world_units) {
    return static_cast<int>(static_cast<float>(world_units) * TEXELS_PER_UNIT);
}

int Camera::floor_div(int a, int b) {
    int q = a / b;
    return (a % b != 0 && ((a < 0) != (b < 0))) ? q - 1 : q;
}

void Camera::set_viewport(int w, int h) {
    viewport_w = w;
    viewport_h = h;
}

void Camera::set_world_size(std::optional<SDL2pp::Point> size) { world_size = size; }

void Camera::center_on(int world_x, int world_y) {
    if (world_size) {
        center_x = clamp_axis(world_x, world_size->x, viewport_w);
        center_y = clamp_axis(world_y, world_size->y, viewport_h);
    } else {
        center_x = world_x;
        center_y = world_y;
    }
}

SDL2pp::Point Camera::world_to_screen(int world_x, int world_y) const {
    return SDL2pp::Point(viewport_w / 2 + (to_texels(world_x) - to_texels(center_x)) * zoom,
                         viewport_h / 2 + (to_texels(world_y) - to_texels(center_y)) * zoom);
}

SDL2pp::Point Camera::screen_to_world(int screen_x, int screen_y) const {
    return SDL2pp::Point(center_x + floor_div(screen_x - viewport_w / 2, zoom),
                         center_y + floor_div(screen_y - viewport_h / 2, zoom));
}

bool Camera::is_visible(int world_x, int world_y, int radius_px) const {
    const SDL2pp::Point p = world_to_screen(world_x, world_y);
    return p.x + radius_px >= 0 && p.x - radius_px <= viewport_w && p.y + radius_px >= 0 &&
           p.y - radius_px <= viewport_h;
}

int Camera::get_zoom() const { return zoom; }
