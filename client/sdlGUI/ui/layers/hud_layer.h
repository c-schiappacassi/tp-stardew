#pragma once

#include "../../world/hud/hud_view.h"
#include "../ui_layer.h"

class HudLayer : public UiLayer {
private:
    HudView hud;

public:
    void update(const State& state) override;
    void draw(const RenderInfo& ctx) override;
};
