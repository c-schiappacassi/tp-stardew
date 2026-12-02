#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

#include "../../render_info.h"

#include "ui_box.h"

class BarView {
private:
    UiSpriteId frame_sprite;
    int order;
    bool hide_when_full;

    uint16_t value = 0;
    uint16_t max_value = 0;

public:
    explicit BarView(UiSpriteId frame_sprite, int order = 0, bool hide_when_full = false);

    void update(uint16_t current, uint16_t maximum);

    void draw(const RenderInfo& ctx) const;
};
