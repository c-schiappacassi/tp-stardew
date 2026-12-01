#include "interior_view.h"

#include <vector>

namespace community_stars {
inline constexpr std::array<std::array<int, 2>, 5> ORIGINS = {{
        {172, 14},
        {162, 23},
        {172, 23},
        {182, 23},
        {172, 32},
}};

inline void draw(const RenderInfo& ctx, const Position& origin, uint8_t completed) {
    const Sprite& star = ctx.assets.get_sprite(Quality::Excellent);
    for (std::size_t i = 0; i < ORIGINS.size() && i < completed; ++i) {
        const int x = origin.getX() + ORIGINS[i][0] - star.get_dx();
        const int y = origin.getY() + ORIGINS[i][1] - star.get_dy();
        star.draw_at(ctx, Position(x, y));
    }
}
};  // namespace community_stars

InteriorView::InteriorView(const BackgroundData& d, AssetManager& a): BackgroundZoneView(d, a) {
    if (d.interior) {
        community_center = d.interior->interior_id == InteriorId::ComunityCenter;
        origin = d.interior->pos;
    }
}

void InteriorView::collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out,
                                    uint64_t& tie) {
    furniture.collect(ctx, out, tie);
}

void InteriorView::draw_floor_overlay(const RenderInfo& ctx) {
    if (community_center)
        community_stars::draw(ctx, origin, ctx.state.get_completed_bundles());
}

void InteriorView::update(const InteriorData& d) {
    furniture.update(d.furniture);
    update_loot(d.loot);
}
