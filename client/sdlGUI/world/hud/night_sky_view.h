#pragma once

#include <algorithm>

#include "ui_box.h"

class NightSkyView {
private:
    static constexpr int FADE_STEP = 8;
    int alpha = 0;

public:
    bool visible() const;

    void update(const bool& active);

    void draw(const RenderInfo& ctx) const;
};
