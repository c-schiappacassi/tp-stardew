#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>

#include "../../camera.h"
#include "../../render_info.h"
#include "../../sync_views.h"
#include "../background/background_zone_view.h"
#include "../background/furniture_views.h"

#include "enemy_view.h"
#include "ore_view.h"
#include "position.h"
#include "projectile_view.h"
#include "trap_view.h"

class LevelView: public BackgroundZoneView {
    uint8_t number;
    Position stairs_up, stairs_down;
    std::unordered_map<uint32_t, OreView> ores;
    std::unordered_map<uint32_t, EnemyView> enemies;
    std::unordered_map<uint32_t, TrapView> traps;
    std::unordered_map<uint32_t, ProjectileView> projectiles;
    FurnitureViews furniture;

protected:
    void collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out,
                          uint64_t& tie) override;

public:
    LevelView(uint8_t number, const BackgroundData& data, AssetManager& assets);
    void update(const LevelData& level);
};
