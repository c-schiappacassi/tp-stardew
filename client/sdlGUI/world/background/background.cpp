#include "background.h"

#include <algorithm>
#include <iterator>

void Background::grow_world(int right, int bottom) {
    world_size.x = std::max(world_size.x, right);
    world_size.y = std::max(world_size.y, bottom);
}

void Background::draw_layer(const RenderInfo& ctx, std::vector<StaticSpriteView>& layer) {
    for (StaticSpriteView& p: layer) {
        if (p.visible(ctx))
            p.draw(ctx);
    }
}

void Background::add_interior(const BackgroundData& data, AssetManager& assets) {
    if (!data.interior)
        return;
    const Sprite& sprite = assets.get_sprite(data.interior->interior_id);
    interior.emplace(InteriorSprite{data.interior->pos, &sprite});
    grow_world(static_cast<int>(data.interior->pos.getX()) + sprite.get_width(),
               static_cast<int>(data.interior->pos.getY()) + sprite.get_height());
}

void Background::add_floor(const BackgroundData& data, AssetManager& assets) {
    floor.reserve(data.floor.size());
    for (const TileData& t: data.floor) {
        floor.emplace_back(t, assets);
        grow_world(static_cast<int>(t.pos.getX()) + TILE_TO_PIXEL,
                   static_cast<int>(t.pos.getY()) + TILE_TO_PIXEL);
    }
}

void Background::add_decor(const BackgroundData& data, AssetManager& assets) {
    for (const DecorData& d: data.decor) {
        auto& target = SpriteDefs::is_wall_decor(d.id) ? wall_decor : props;
        target.emplace_back(d.pos, assets.get_sprite(d.id));
    }
}

void Background::add_frame(const BackgroundData& data, AssetManager& assets) {
    walls.reserve(walls.size() + data.frame.size());
    std::transform(data.frame.begin(), data.frame.end(), std::back_inserter(walls),
                   [&assets](const FramePieceData& f) {
                       return decltype(walls)::value_type(f.pos, assets.get_sprite(f.id));
                   });
}

void Background::add_buildings(const BackgroundData& data, AssetManager& assets) {
    for (const BuildingData& b: data.buildings) {
        const int sort_y = map_rules::doorRowSortY(b.id, b.pos.getY(), TILE_TO_PIXEL);
        props.emplace_back(b.pos, assets.get_sprite(b.id), false, sort_y);
    }
}

void Background::add_furniture(const BackgroundData& data, AssetManager& assets) {
    for (const StaticFurnitureData& f: data.furniture) {
        const FlippableSprite& fs = assets.get_sprite(f.id, f.dir);
        if (flat_rules::is_flat(f.id)) {
            flat_props.emplace_back(f.pos, fs.get_sprite(), fs.is_flipped());
        } else {
            props.emplace_back(f.pos, fs.get_sprite(), fs.is_flipped());
        }
    }
}

void Background::add_npc(const BackgroundData& data, AssetManager& assets) {
    if (!data.interior || !data.interior->npc)
        return;
    const NpcData& npc = *data.interior->npc;
    props.emplace_back(npc.pos, assets.get_sprite(npc.id));
}

void Background::add_portals(const BackgroundData& data, AssetManager& assets) {
    for (const PortalData& p: data.portals) {
        auto& target = flat_rules::is_flat(p.id) ? flat_props : props;
        const int sort_y = map_rules::portalSortY(p.id, p.pos.getY(), TILE_TO_PIXEL);
        target.emplace_back(p.pos, assets.get_sprite(p.id), false, sort_y);
    }
}

Background::Background(const BackgroundData& data, AssetManager& assets) {
    props.reserve(data.decor.size() + data.buildings.size() + data.furniture.size() +
                  data.portals.size() + 1);

    add_interior(data, assets);
    add_floor(data, assets);
    add_decor(data, assets);
    add_frame(data, assets);
    add_buildings(data, assets);
    add_furniture(data, assets);
    add_npc(data, assets);
    add_portals(data, assets);
}

SDL2pp::Point Background::size() const { return world_size; }

void Background::draw(const RenderInfo& ctx) {
    if (interior)
        interior->sprite->draw_at(ctx, interior->pos);
    for (const TileView& t: floor) t.draw(ctx);
    draw_layer(ctx, walls);
    draw_layer(ctx, wall_decor);
    draw_layer(ctx, flat_props);
}

void Background::collect_drawables(const RenderInfo& ctx, std::vector<Drawable>& out,
                                   uint64_t& tie) {
    for (StaticSpriteView& p: props) {
        if (const auto depth = p.depth(ctx)) {
            out.push_back(Drawable{*depth, tie++, &p});
        }
    }
}
