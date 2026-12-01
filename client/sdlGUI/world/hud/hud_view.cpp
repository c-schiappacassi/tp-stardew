#include "hud_view.h"

void HudView::update(const PlayerDataLocal& player, const uint16_t& time,
                     const std::set<ItemId>& to_alert) {
    hot_bar.update(player);
    energy_bar.update(player.energy, player.maxEnergy);
    health_bar.update(player.health, player.maxHealth);
    player_informator.update(player, time, to_alert);
}

void HudView::draw(const RenderInfo& ctx) {
    hot_bar.draw(ctx);
    energy_bar.draw(ctx);
    health_bar.draw(ctx);
    player_informator.draw(ctx);
}
