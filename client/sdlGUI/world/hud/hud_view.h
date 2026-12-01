#pragma once

#include <set>

#include "../../render_info.h"
#include "../../state.h"

#include "bar_view.h"
#include "game_time.h"
#include "hotbar_view.h"
#include "info_view.h"

class HudView {
private:
    HotbarView hot_bar;
    BarView energy_bar{UiSpriteId::EnergyBar, 0};
    BarView health_bar{UiSpriteId::HealthBar, 1};
    InfoView player_informator;

public:
    void update(const PlayerDataLocal& player, const uint16_t& time,
                const std::set<ItemId>& to_alert);

    void draw(const RenderInfo& ctx);
};
