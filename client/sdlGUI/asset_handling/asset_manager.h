#pragma once

#include <filesystem>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../utils.h"

#include "protocol_types.h"
#include "sprite_defs.h"

namespace placeholders {
constexpr SpriteId PLACEHOLDER_SPRITE_ID = SpriteId::PlaceHolder;
constexpr Sprite PLACEHOLDER_SPRITE = {PLACEHOLDER_SPRITE_ID, 0, 0, 16, 16};
constexpr FlippableSprite PLACEHOLDER_FLIPPABLESPRITE{PLACEHOLDER_SPRITE, false};
constexpr ToolFrame PLACEHOLDER_TOOLFRAME = {PLACEHOLDER_SPRITE, 0, SDL2pp::Point{0, 0}};
inline const Clip PLACEHOLDER_CLIP = {{{{PLACEHOLDER_SPRITE, false, {}}, 100}}, false};
inline const Sound PLACEHOLDER_SOUND{};
}  // namespace placeholders

class AssetManager {
private:
    std::map<SpriteId, SDL2pp::Texture> textures;
    std::map<SoundId, Sound> sounds;

public:
    AssetManager(SDL2pp::Renderer& renderer, const std::filesystem::path& assets_root);

    static bool has_clip(const ClipId& id);

    SDL2pp::Texture& get_texture(SpriteId id);

    static const SpriteId& get_sprite_id(AnimalType type);
    static const SpriteId& get_sprite_id(EnemyType type, bool frenzied);
    static const SpriteId& get_sprite_id(TrapType type);

    static const Clip& get_clip(const ClipId& id);

    static const ToolFrame& get_tool_frame(ItemId item, Direction dir, std::size_t frame_index);

    static const int& get_height(EnemyType type);
    static const int& get_height(TrapType type);
    static const int& get_depth_offset(TrapType type);
    static Direction get_clip_dir(TrapType type, Direction facing);

    static const Sprite& get_sprite(ItemId id);
    static const Sprite& get_sprite(UiSpriteId id);
    static const Sprite& get_sprite(TileTextureId id);
    static const Sprite& get_sprite(DecorId id);
    static const Sprite& get_sprite(BuildingId id);
    static const Sprite& get_sprite(FramePieceId id);

    const Sprite& get_tile_sprite(TileTextureId id, int tile_x, int tile_y) const;
    static const Sprite& get_sprite(EmoteId id);
    static const Sprite& get_sprite(CropType type, CropState state);
    static const Sprite& get_sprite(ResourceType type, ResourceState state);
    static const Sprite& get_sprite(PortalId id);
    static const Sprite& get_sprite(InteriorId id);
    static const Sprite& get_sprite(NpcId id);
    static const Sprite& get_sprite(Quality type);
    static const FlippableSprite& get_sprite(FurnitureId id, Direction dir);

    const Sound& get_sound(SoundId id) const;


    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;
};
