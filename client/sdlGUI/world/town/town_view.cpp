#include "town_view.h"

void TownView::collect_entities(const RenderInfo&, std::vector<Drawable>&, uint64_t&) {}
SDL_Color TownView::ambient_light(const RenderInfo& ctx) { return lighting::outdoor_ambient(ctx); }
TownView::TownView(const BackgroundData& data, AssetManager& assets):
        BackgroundZoneView(data, assets) {}
