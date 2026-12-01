#include "mine_view.h"

#include <vector>

MinesView::MinesView(const std::vector<BackgroundData>& level_backgrounds, AssetManager& assets) {
    for (std::size_t i = 0; i < level_backgrounds.size(); ++i) {
        const auto number = static_cast<uint8_t>(i + 1);
        levels.try_emplace(number, number, level_backgrounds[i], assets);
    }
}

void MinesView::update_zone(const ZoneData& data) { update_with<MineData>(*this, data); }

void MinesView::update(const MineData& data) {
    current_level = data.current_level;
    const auto it = levels.find(current_level);
    if (it != levels.end()) {
        it->second.update(data.current_level_data);
    }
}
void MinesView::draw_background(const RenderInfo& ctx) {
    const auto it = levels.find(current_level);
    if (it != levels.end()) {
        it->second.draw_background(ctx);
    }
}

void MinesView::collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out) {
    const auto it = levels.find(current_level);
    if (it != levels.end()) {
        it->second.collect_drawables(ctx, out);
    }
}

std::optional<SDL2pp::Point> MinesView::world_size() const {
    const auto it = levels.find(current_level);
    return it != levels.end() ? it->second.world_size() : std::nullopt;
}

SDL_Color MinesView::ambient_light(const RenderInfo&) { return lighting::dungeon_ambient(); }
