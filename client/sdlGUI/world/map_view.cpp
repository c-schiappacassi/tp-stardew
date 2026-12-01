#include "map_view.h"

#include "effects/sounds/ambience_music.h"
#include "farm/farm_view.h"
#include "interiors/interiors_view.h"
#include "mines/mine_view.h"
#include "town/town_view.h"

#include "game_time.h"
#include "lighting.h"

MapView::MapView(const ConstMapData& data, AssetManager& assets, Audio& audio):
        current_time(game_time::START_MINUTES) {
    views.emplace(Zone::Dungeon, std::make_unique<MinesView>(data.levels, assets));
    views.emplace(Zone::Farm, std::make_unique<FarmView>(data.farm, assets));
    views.emplace(Zone::Town, std::make_unique<TownView>(data.town, assets));
    views.emplace(Zone::InsideHouse, std::make_unique<InteriorsView>(data, assets));
    ambience.add<AmbienceMusic>(audio, assets);
}

ZoneView* MapView::current_view() const {
    const auto it = views.find(current);
    return it == views.end() ? nullptr : it->second.get();
}

void MapView::update(const State& data) {
    const PlayerDataLocal& local = data.get_local();
    current = local.currentZone;
    ambience.observe(current);
    current_time = data.get_local_time();

    for (auto& [zone, view]: views) {
        view->update_zone(local.zoneData);
    }
}

void MapView::draw_background(const RenderInfo& ctx) {
    if (ZoneView* view = current_view())
        view->draw_background(ctx);
}

void MapView::collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) {
    if (ZoneView* view = current_view())
        view->collect_drawables(ctx, out);
}

std::optional<SDL2pp::Point> MapView::world_size() const {
    if (const ZoneView* view = current_view())
        return view->world_size();
    return std::nullopt;
}

SDL_Color MapView::ambient_light(const RenderInfo& ctx) {
    if (ZoneView* view = current_view())
        return view->ambient_light(ctx);
    return lighting::DAYLIGHT;
}
