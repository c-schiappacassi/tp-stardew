#pragma once

namespace entity_dimensions {
struct Size {
    int width;
    int height;
};

inline constexpr int TILE_SIZE = 16;

inline constexpr Size NPC{8, 8};
inline constexpr Size MINERAL{16, 16};
inline constexpr Size CROP{16, 16};
inline constexpr Size DECORATION{16, 16};
}  // namespace entity_dimensions
