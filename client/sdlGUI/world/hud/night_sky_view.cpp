#include "night_sky_view.h"

#include <algorithm>

bool NightSkyView::visible() const { return alpha > 0; }

void NightSkyView::update(const bool& active) {
    alpha = active ? std::min(255, alpha + FADE_STEP) : std::max(0, alpha - FADE_STEP);
}

void NightSkyView::draw(const RenderInfo& ctx) const {
    UiBox::screen(ctx).cover(ctx.assets.get_sprite(UiSpriteId::NightSky),
                             {.alpha = static_cast<Uint8>(alpha)});
}
