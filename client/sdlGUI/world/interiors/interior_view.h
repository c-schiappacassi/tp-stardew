#pragma once
#include <vector>

#include "../../sync_views.h"
#include "../background/background_zone_view.h"
#include "../background/furniture_views.h"

class InteriorView: public BackgroundZoneView {
private:
    FurnitureViews furniture;
    bool community_center = false;
    Position origin{0, 0};

protected:
    void collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out,
                          uint64_t& tie) override;
    void draw_floor_overlay(const RenderInfo& ctx) override;

public:
    InteriorView(const BackgroundData& d, AssetManager& a);
    void update(const InteriorData& d);
};
