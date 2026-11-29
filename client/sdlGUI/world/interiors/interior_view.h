#pragma once
#include "../background/background_zone_view.h"
#include "../background/furniture_views.h"
#include "../../sync_views.h"

namespace community_stars {
    inline constexpr std::array<std::array<int, 2>, 5> ORIGINS = {{
        {172, 14}, {162, 23}, {172, 23}, {182, 23}, {172, 32},
    }};

    inline void draw(const RenderInfo& ctx, const Position& origin, uint8_t completed) {
        const Sprite& star = ctx.assets.get_sprite(Quality::Excellent);
        for (std::size_t i = 0; i < ORIGINS.size() && i < completed; ++i) {
            const int x = origin.getX() + ORIGINS[i][0] - star.get_dx();
            const int y = origin.getY() + ORIGINS[i][1] - star.get_dy();
            star.draw_at(ctx, Position(x, y));
        }
    };
};


class InteriorView : public BackgroundZoneView {
private:
    FurnitureViews furniture;
    bool community_center = false;
    Position origin{0, 0};

protected:
    void collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out, uint64_t& tie) override {
        furniture.collect(ctx, out, tie);
    }
    void draw_floor_overlay(const RenderInfo& ctx) override {
        if (community_center) community_stars::draw(ctx, origin, ctx.state.get_completed_bundles());
    }
public:
    InteriorView(const BackgroundData& d, AssetManager& a): BackgroundZoneView(d, a) {
        if (d.interior) {
            community_center = d.interior->interior_id == InteriorId::ComunityCenter;
            origin = d.interior->pos;
        }
    }
    void update(const InteriorData& d) {
        furniture.update(d.furniture);
        update_loot(d.loot);
    }
};