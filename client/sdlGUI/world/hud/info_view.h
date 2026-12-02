#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <set>
#include <string>

#include <SDL2pp/SDL2pp.hh>

#include "../../state.h"

#include "game_time.h"
#include "protocol_types.h"
#include "ui_box.h"

class InfoView {
private:
    static constexpr int SPRITE_SCALE = 3;
    static constexpr int RIGHT_MARGIN = 8;
    static constexpr int TOP_MARGIN = 8;

    static constexpr int KNOB_X = 22, KNOB_Y = 20;
    static constexpr int ARROW_PIVOT_X = 3, ARROW_PIVOT_Y = 16;

    static constexpr int PANEL_X = 27, PANEL_W = 39;
    static constexpr int TIME_PANEL_Y = 27, TIME_PANEL_H = 10;

    static constexpr int GOLD_SLOTS = 8;
    static constexpr int SLOTS_X = 16, SLOTS_W = 49, SLOTS_Y = 48, SLOTS_H = 8;

    static constexpr int ALERT_ICON_BOX = 44;
    static constexpr int ALERT_GAP = 6;
    static constexpr int ALERT_TOP_GAP = 12;
    static constexpr double ALERT_BOB_PHASE = 0.8;

    static constexpr TextStyle TEXT{.size = 1, .color = {107, 33, 0, 255}};
    static constexpr TextStyle ALERT{.size = 4,
                                     .color = {220, 40, 30, 255},
                                     .shadow = pixel_font::SHADOW_COLOR,
                                     .shadow_offset = 1};

    uint32_t current_gold = 0;
    uint16_t current_time = game_time::START_MINUTES;
    std::set<ItemId> items_to_alert;

    static std::string format_time(uint16_t minutes);

    double hand_angle() const;

    void draw_gold(const RenderInfo& ctx, const UiBox& digits) const;

    void draw_alerts(const RenderInfo& ctx, const UiBox& screen, int top) const;

public:
    InfoView() = default;

    void update(const PlayerDataLocal& local, const uint16_t& time,
                const std::set<ItemId>& to_alert);

    void draw(const RenderInfo& ctx) const;
};
