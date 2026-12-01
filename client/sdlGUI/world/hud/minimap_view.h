#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../../state.h"
#include "../player/player_view.h"

#include "ui_box.h"

class MinimapView {
private:
    enum class Area : std::size_t { Farm, Town, Mines, Count };

    struct Marker {
        uint16_t hair_model;
        SDL_Color hair_color;
    };
    std::array<std::vector<Marker>, static_cast<std::size_t>(Area::Count)> markers;

    static std::optional<Area> area_of(const PlayerData& p);
    static SDL2pp::Rect to_screen(const SDL2pp::Rect& r, const SDL2pp::Rect& map,
                                  const SDL2pp::Point& tex);
    static void draw_head(const RenderInfo& ctx, const SDL2pp::Point& center, int size,
                          const Marker& m, const Sprite& head);

public:
    void update(const std::map<std::string, PlayerData>& players);
    void draw(const RenderInfo& ctx) const;
};
