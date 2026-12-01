#include "night_sky_layer.h"

#include "../../render_info.h"
#include "../../state.h"

#include "ready_to_sleep_layer.h"

namespace {
bool out_for_the_day(PlayerState s) {
    return s == PlayerState::Unconscious || s == PlayerState::Sleeping;
}
}  // namespace

void NightSkyLayer::watch(const ReadyToSleepLayer& layer) { sleep_layer = &layer; }

bool NightSkyLayer::visible() const { return view.visible(); }

void NightSkyLayer::update(const State& state) {
    const bool waiting = sleep_layer != nullptr && sleep_layer->waiting();
    active = out_for_the_day(state.get_local().state) || waiting;

    view.update(active);
}

void NightSkyLayer::draw(const RenderInfo& ctx) { view.draw(ctx); }
