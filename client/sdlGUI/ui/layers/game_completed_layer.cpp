#include "game_completed_layer.h"

#include <memory>
#include <string>
#include <utility>

#include "../../render_info.h"
#include "../../state.h"
#include "dtos/command_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

GameCompletedLayer::GameCompletedLayer(std::string name): player_name(std::move(name)) {}

void GameCompletedLayer::request_exit(Out& out) {
    if (exit_requested)
        return;
    exit_requested = true;
    out.push_back(std::make_shared<DisconnectDTO>(player_name));
}

bool GameCompletedLayer::visible() const { return view.visible(); }

bool GameCompletedLayer::wants_quit() const { return exit_requested; }

FocusWish GameCompletedLayer::focus_wish() const { return wish; }

void GameCompletedLayer::update(const State& state) {
    wish = FocusWish::None;
    const bool now = state.game_completed();
    if (now && !completed) {
        wish = FocusWish::Acquire;
    } else if (!now && completed) {
        wish = FocusWish::Release;
    }
    completed = now;
    view.update(completed);
}

Focus GameCompletedLayer::handle(const InputEvent& e, Out& out) {
    if (e.type == InputEvent::Type::KeyDown && !e.repeat && view.accepts_input() &&
        (e.key == Key::Enter || e.key == Key::Escape)) {
        request_exit(out);
    }
    return Focus::Keep;
}

void GameCompletedLayer::draw(const RenderInfo& ctx) { view.draw(ctx); }
