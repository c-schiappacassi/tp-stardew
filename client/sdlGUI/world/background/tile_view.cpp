#include "tile_view.h"

const Sprite* TileView::under_for(TileTextureId id, AssetManager& assets) {
    if (!SpriteDefs::is_over_dungeon_floor(id))
        return nullptr;
    return &assets.get_tile_sprite(TileTextureId::DungeonFloor, 0, 0);
}

TileView::TileView(Position pos, const Sprite& sprite, const Sprite* under):
        pos(pos),
        sprite(sprite),
        under(under),
        center_x(static_cast<int>(pos.getX()) + TILE_TO_PIXEL / 2),
        center_y(static_cast<int>(pos.getY()) + TILE_TO_PIXEL / 2) {}

TileView::TileView(const TileData& data, AssetManager& assets):
        TileView(data.pos,
                 assets.get_tile_sprite(data.id, data.pos.getX() / TILE_TO_PIXEL,
                                        data.pos.getY() / TILE_TO_PIXEL),
                 under_for(data.id, assets)) {}

void TileView::draw(const RenderInfo& ctx) const {
    if (!on_screen(ctx, center_x, center_y, TILE_TO_PIXEL))
        return;
    if (under)
        under->draw_at(ctx, pos);
    sprite.draw_at(ctx, pos);
}
