#include "interiors_view.h"

#include <vector>

InteriorView* InteriorsView::find_view(const InteriorData& d) {
    if (d.interior_id == InteriorId::PlayerHouse) {
        const auto it = houses.find(d.house_index);
        return it == houses.end() ? nullptr : &it->second;
    }
    const auto it = shops.find(d.interior_id);
    return it == shops.end() ? nullptr : &it->second;
}

InteriorsView::InteriorsView(const ConstMapData& data, AssetManager& assets) {
    for (std::size_t i = 0; i < data.farm_houses.size(); ++i) {
        houses.try_emplace(static_cast<uint8_t>(i), data.farm_houses[i], assets);
    }
    shops.try_emplace(InteriorId::PierresShop, data.pierres, assets);
    shops.try_emplace(InteriorId::RobinsShop, data.robins, assets);
    shops.try_emplace(InteriorId::ClintsShop, data.clints, assets);
    shops.try_emplace(InteriorId::MarniesShop, data.marnies, assets);
    shops.try_emplace(InteriorId::ComunityCenter, data.community_center, assets);
}

void InteriorsView::update(const InteriorData& d) {
    current = find_view(d);
    if (current)
        current->update(d);
}
void InteriorsView::update_zone(const ZoneData& data) { update_with<InteriorData>(*this, data); }

std::optional<SDL2pp::Point> InteriorsView::world_size() const {
    return current ? current->world_size() : std::nullopt;
}
void InteriorsView::draw_background(const RenderInfo& ctx) {
    if (current)
        current->draw_background(ctx);
}
void InteriorsView::collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) {
    if (current)
        current->collect_drawables(ctx, out);
}
