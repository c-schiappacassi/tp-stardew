#pragma once

#include "../../world/hud/night_sky_view.h"
#include "../ui_layer.h"

class ReadyToSleepLayer;

class NightSkyLayer : public UiLayer {
private:
    const ReadyToSleepLayer* sleep_layer = nullptr;
    NightSkyView view;
    bool active = false;

public:
    void watch(const ReadyToSleepLayer& layer);

    bool visible() const override;
    void update(const State& state) override;
    void draw(const RenderInfo& ctx) override;
};
