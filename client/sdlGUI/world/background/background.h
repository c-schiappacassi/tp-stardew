#pragma once

#include <optional>
#include <vector>

#include "../../asset_handling/sprite_defs.h"
#include "../../utils.h"
#include "common/map/map_shapes.h"
#include "dtos/map_dtos.h"
#include "sdlGUI/world/drawable.h"

#include "flat_rules.h"
#include "game_time.h"
#include "position.h"
#include "protocol_types.h"
#include "static_sprite_view.h"
#include "tile_view.h"

class Background {
private:
    struct InteriorSprite {
        Position pos;
        const Sprite* sprite;
    };

    std::optional<InteriorSprite> interior;
    std::vector<TileView> floor;
    std::vector<StaticSpriteView> walls;
    std::vector<StaticSpriteView> wall_decor;
    std::vector<StaticSpriteView> flat_props;
    std::vector<StaticSpriteView> props;
    SDL2pp::Point world_size{0, 0};

    void grow_world(int right, int bottom);
    static void draw_layer(const RenderInfo& ctx, std::vector<StaticSpriteView>& layer);
    void add_interior(const BackgroundData& data, AssetManager& assets);
    void add_floor(const BackgroundData& data, AssetManager& assets);
    void add_decor(const BackgroundData& data, AssetManager& assets);
    void add_frame(const BackgroundData& data, AssetManager& assets);
    void add_buildings(const BackgroundData& data, AssetManager& assets);
    void add_furniture(const BackgroundData& data, AssetManager& assets);
    void add_npc(const BackgroundData& data, AssetManager& assets);
    void add_portals(const BackgroundData& data, AssetManager& assets);

public:
    Background(const BackgroundData& data, AssetManager& assets);

    SDL2pp::Point size() const;
    void draw(const RenderInfo& ctx);
    void collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out, uint64_t& tie);
};
