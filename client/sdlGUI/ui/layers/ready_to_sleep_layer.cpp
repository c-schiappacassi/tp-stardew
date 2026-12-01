#include "ready_to_sleep_layer.h"

#include <memory>
#include <string>
#include <utility>

#include "../../render_info.h"
#include "../../state.h"
#include "../../world/hud/dialog_view.h"
#include "dtos/command_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

namespace {
constexpr std::size_t BTN_OK = 0;
constexpr std::size_t BTN_CANCEL = 1;

const DialogView::Spec WAIT{{"Waiting for other players..."}, {}, 0};
const DialogView::Spec ASK{{"The day is over.", "Ready to go to sleep?"},
                           {UiSpriteId::OkButton, UiSpriteId::CancelButton}};
}  // namespace

ReadyToSleepLayer::ReadyToSleepLayer(std::string name): player_name(std::move(name)) {}

bool ReadyToSleepLayer::showing_wait() const { return confirmed || unconscious; }

void ReadyToSleepLayer::confirm(Out& out) {
    if (confirmed)
        return;
    confirmed = true;
    cancelled = false;
    out.push_back(std::make_shared<DayOkDTO>(player_name));
}

void ReadyToSleepLayer::cancel(Out& out) {
    if (cancelled)
        return;
    cancelled = true;
    confirmed = false;
    out.push_back(std::make_shared<DayCancelDTO>(player_name));
}

Focus ReadyToSleepLayer::on_key(Key key, Out& out) {
    if (unconscious)
        return Focus::Keep;
    if (key == Key::Enter || key == Key::Space)
        confirm(out);
    else if (key == Key::Escape)
        cancel(out);
    return Focus::Keep;
}

Focus ReadyToSleepLayer::on_button(std::size_t index, Out& out) {
    if (unconscious)
        return Focus::Keep;
    if (index == BTN_OK)
        confirm(out);
    else if (index == BTN_CANCEL)
        cancel(out);
    return Focus::Keep;
}

bool ReadyToSleepLayer::visible() const { return open; }

FocusWish ReadyToSleepLayer::focus_wish() const { return wish; }

bool ReadyToSleepLayer::waiting() const { return open && showing_wait(); }

void ReadyToSleepLayer::update(const State& state) {
    wish = FocusWish::None;
    const bool required = state.day_confirmation_required();

    const PlayerState s = state.get_local().state;
    const bool resting = s == PlayerState::Sleeping || s == PlayerState::Unconscious;
    unconscious = (s == PlayerState::Unconscious) && !required;
    const bool keep_waiting = confirmed && resting;
    const bool want_open = required || keep_waiting || unconscious;

    if (want_open && !open) {
        open = true;
        confirmed = false;
        cancelled = false;
        wish = unconscious ? FocusWish::None : FocusWish::Acquire;
    } else if (!want_open && open) {
        open = false;
        confirmed = false;
        cancelled = false;
        wish = FocusWish::Release;
    }
}

void ReadyToSleepLayer::draw(const RenderInfo& ctx) {
    hits.begin(ctx);
    DialogView::draw(ctx, showing_wait() ? WAIT : ASK, hits);
}
