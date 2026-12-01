#include "farm_view.h"

std::pair<int, int> FarmView::cell_of(const Position& base) {
    return {base.getX() / TILE_TO_PIXEL, (base.getY() - 1) / TILE_TO_PIXEL};
}

SDL_Color FarmView::ambient_light(const RenderInfo& ctx) { return lighting::outdoor_ambient(ctx); }

FarmView::FarmView(const BackgroundData& data, AssetManager& assets):
        BackgroundZoneView(data, assets),
        dry_soil(assets.get_sprite(TileTextureId::TilledDirt)),
        wet_soil(assets.get_sprite(TileTextureId::WateredDirt)) {
    soil_trigger.add<TilledSound>(sfx);
}

void FarmView::update(const FarmData& farm) {
    sfx.clear();
    soil_trigger.observe(farm.tilledSoil);

    auto id_of = [](const auto& d) { return d.id; };
    sync_views(crops, farm.crops, id_of);
    sync_views(animals, farm.animals, id_of);
    furniture.update(farm.furniture);
    update_loot(farm.loot);

    std::set<std::pair<int, int>> watered;
    for (const auto& crop: farm.crops) {
        if (crop.wattered)
            watered.insert(cell_of(crop.pos));
    }

    soil.clear();
    soil.reserve(farm.tilledSoil.size());
    for (const auto& base: farm.tilledSoil) {
        const auto cell = cell_of(base);
        const Position pos(cell.first * TILE_TO_PIXEL, cell.second * TILE_TO_PIXEL);
        if (watered.count(cell) > 0) {
            soil.emplace_back(pos, wet_soil, &dry_soil);
        } else {
            soil.emplace_back(pos, dry_soil);
        }
    }
}

void FarmView::draw_floor_overlay(const RenderInfo& ctx) {
    sfx.flush(ctx);
    for (const TileView& t: soil) t.draw(ctx);
}

void FarmView::collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out, uint64_t& tie) {
    collect_from(ctx, crops, out, tie);
    collect_from(ctx, animals, out, tie);
    furniture.collect(ctx, out, tie);
}

void FarmView::update_zone(const ZoneData& data) { update_with<FarmData>(*this, data); }
