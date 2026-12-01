#include "dancing_junimo_view.h"

#include <algorithm>

DancingJunimoView::DancingJunimoView(double nx, double ny, const SDL_Color& tint, int tier,
                                     JunimoState dance, double appear_ms, bool mirrored):
        nx(nx),
        ny(ny),
        tint(tint),
        tier(tier),
        dance(dance),
        appear_ms(appear_ms),
        mirrored(mirrored) {}

double DancingJunimoView::depth() const { return ny; }

void DancingJunimoView::draw(const RenderInfo& ctx, const UiBox& screen, double scene_ms) {
    if (scene_ms < appear_ms) {
        return;
    }

    const AnimatedFrame* frame =
            clip_player.frame(ctx, ClipId{SpriteId::Junimo, Action{dance}, Direction::None});
    if (!frame) {
        return;
    }

    const std::size_t index = clip_player.frame_index();
    if (index < last_index) {
        mirrored = !mirrored;
    }
    last_index = index;

    const Sprite& sprite = frame->get_sprite();
    const bool flip = frame->is_flipped() != mirrored;
    const int k = std::max(1, BASE_SCALE * screen.get_unit() + tier);

    const bool arms_up = (index % 2) == 0;
    const int hop = arms_up ? static_cast<int>(sprite.get_height() * k * HOP_RATIO) : 0;
    const int sway =
            static_cast<int>(SWAY[index % SWAY.size()] * sprite.get_height() * k * SWAY_RATIO);

    const int feet_x = static_cast<int>(nx * screen.get_rect().w);
    const int feet_y = static_cast<int>(ny * screen.get_rect().h);

    sprite.draw(ctx, SDL2pp::Point(feet_x + sway, feet_y - hop),
                {.flip = flip, .tint = tint, .scale = k});
}
