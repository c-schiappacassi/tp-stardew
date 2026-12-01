#include "background_zone_view.h"

BackgroundZoneView::BackgroundZoneView(const BackgroundData& data, AssetManager& assets):
        back(data, assets) {}

void BackgroundZoneView::update_loot(const std::vector<LootData>& data) {
    sync_views(loot, data, [](const LootData& l) { return l.id; });
}

std::optional<SDL2pp::Point> BackgroundZoneView::world_size() const { return back.size(); }

void BackgroundZoneView::draw_background(const RenderInfo& ctx) {
    back.draw(ctx);
    draw_floor_overlay(ctx);
}

void BackgroundZoneView::collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) {
    uint64_t tie = ZONE_TIEBREAK_BASE;
    back.collect_drawables(ctx, out, tie);
    collect_from(ctx, loot, out, tie);
    collect_entities(ctx, out, tie);
}
