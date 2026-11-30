#pragma once

#include "../../world/hud/minimap_view.h"
#include "../ui_layer.h"

class MinimapLayer : public UiLayer {
private:
    MinimapView view;

public:
    bool visible() const override;
    void update(const State& state) override;
    Focus handle(const InputEvent& e, Out& out) override;
    void draw(const RenderInfo& ctx) override;
};
