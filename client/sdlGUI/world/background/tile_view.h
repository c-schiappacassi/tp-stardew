#pragma once

#include "../../utils.h"
#include "../../asset_handling/sprite_defs.h"
#include "../../draw_helpers.h"
#include "protocol_types.h"

#include "dtos/map_dtos.h"
#include "position.h"
#include "game_time.h"

class TileView {
private:
    Position pos;
    const Sprite& sprite;
    const Sprite* under;
    int center_x;
    int center_y;

    static const Sprite* under_for(TileTextureId id, AssetManager& assets);
public:
    TileView(Position pos, const Sprite& sprite, const Sprite* under = nullptr);
    TileView(const TileData& data, AssetManager& assets);
    void draw(const RenderInfo& ctx) const;
};