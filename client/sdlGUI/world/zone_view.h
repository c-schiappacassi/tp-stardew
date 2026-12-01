#pragma once
#include <optional>
#include <variant>
#include <vector>

#include "dtos/zone_dtos.h"
#include "sdlGUI/render_info.h"
#include "sdlGUI/state.h"
#include "sdlGUI/utils.h"

#include "drawable.h"
#include "lighting.h"

inline constexpr uint64_t ZONE_TIEBREAK_BASE = 1ull << 32;

class ZoneView {
public:
    virtual void update_zone(const ZoneData& data);
    virtual void draw_background(const RenderInfo& ctx) = 0;
    virtual void collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) = 0;
    virtual SDL_Color ambient_light(const RenderInfo& ctx);
    virtual std::optional<SDL2pp::Point> world_size() const;

    virtual ~ZoneView();
};

template <typename Data, typename View>
void update_with(View& view, const ZoneData& data) {
    if (const Data* d = std::get_if<Data>(&data)) {
        view.update(*d);
    }
}
