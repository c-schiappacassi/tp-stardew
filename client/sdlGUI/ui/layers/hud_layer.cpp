#include "hud_layer.h"

#include "../../render_info.h"
#include "../../state.h"

void HudLayer::update(const State& state) {
    hud.update(state.get_local(), state.get_local_time(), state.get_alerts());
}

void HudLayer::draw(const RenderInfo& ctx) { hud.draw(ctx); }
