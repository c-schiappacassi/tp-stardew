#pragma once
#include <map>
#include <vector>

#include "../zone_view.h"

#include "interior_view.h"

class InteriorsView: public ZoneView {
    std::map<uint8_t, InteriorView> houses;
    std::map<InteriorId, InteriorView> shops;
    InteriorView* current = nullptr;

    InteriorView* find_view(const InteriorData& d);

public:
    InteriorsView(const ConstMapData& data, AssetManager& assets);
    void update(const InteriorData& d);
    void update_zone(const ZoneData& data) override;
    std::optional<SDL2pp::Point> world_size() const override;
    void draw_background(const RenderInfo& ctx) override;
    void collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) override;
};
