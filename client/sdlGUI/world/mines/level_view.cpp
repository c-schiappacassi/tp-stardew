#include "level_view.h"

#include <vector>

LevelView::LevelView(uint8_t number, const BackgroundData& data, AssetManager& assets):
        BackgroundZoneView(data, assets),
        number(number),
        stairs_up(Position(0, 0)),
        stairs_down(Position(0, 0)) {}

void LevelView::update(const LevelData& level) {
    sync_views(ores, level.minerals, [](const MineralData& d) { return d.id; });
    sync_views(enemies, level.combat.enemies, [](const EnemySnapshot& d) { return d.id; });
    sync_views(traps, level.combat.traps, [](const TrapData& d) { return d.id; });
    sync_views(projectiles, level.combat.projectiles, [](const ProjectileData& d) { return d.id; });
    furniture.update(level.furniture);
    update_loot(level.combat.loot);
}

void LevelView::collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out, uint64_t& tie) {
    collect_from(ctx, ores, out, tie);
    collect_from(ctx, enemies, out, tie);
    collect_from(ctx, traps, out, tie);
    collect_from(ctx, projectiles, out, tie);
    furniture.collect(ctx, out, tie);
}
