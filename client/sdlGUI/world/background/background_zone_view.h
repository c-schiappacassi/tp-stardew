#pragma once
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>

#include "../../sync_views.h"
#include "../zone_view.h"
#include "sdlGUI/world/drawable.h"

#include "background.h"
#include "item_view.h"


class BackgroundZoneView: public ZoneView {
private:
    Background back;
    std::unordered_map<uint32_t, ItemView> loot;

protected:
    BackgroundZoneView(const BackgroundData& data, AssetManager& assets);

    virtual void collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out,
                                  uint64_t& tie) = 0;
    virtual void draw_floor_overlay(const RenderInfo&) {}

    void update_loot(const std::vector<LootData>& data);

public:
    std::optional<SDL2pp::Point> world_size() const final;
    void draw_background(const RenderInfo& ctx) final;
    void collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) final;
};
