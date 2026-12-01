#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <vector>

#include "dtos/map_dtos.h"
#include "effects/triggers/zone_trigger.h"

#include "drawable.h"
#include "protocol_types.h"
#include "zone_view.h"


class MapView: public ZoneView {
private:
    Zone current = Zone::Farm;
    uint16_t current_time;
    std::map<Zone, std::unique_ptr<ZoneView>> views;
    ZoneTrigger ambience;

    ZoneView* current_view() const;

public:
    MapView(const ConstMapData& data, AssetManager& assets, Audio& audio);

    void update(const State& data);

    void draw_background(const RenderInfo& ctx) override;
    void collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) override;
    std::optional<SDL2pp::Point> world_size() const override;
    SDL_Color ambient_light(const RenderInfo& ctx) override;
};
