#include "quit_layer.h"

#include <memory>
#include <string>
#include <utility>

#include "../../render_info.h"
#include "../../world/hud/dialog_view.h"
#include "dtos/command_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

namespace {
const DialogView::Spec DIALOG{
        {"Quit the game?"}, {UiSpriteId::OkButton, UiSpriteId::CancelButton}, 14};
}

QuitLayer::QuitLayer(std::string name): player_name(std::move(name)) {}

void QuitLayer::confirm(Out& out) {
    if (confirmed)
        return;
    confirmed = true;
    out.push_back(std::make_shared<DisconnectDTO>(player_name));
}

Focus QuitLayer::on_key(Key key, Out& out) {
    if (key == Key::Escape)
        return Focus::Release;
    if (key == Key::Enter)
        confirm(out);
    return Focus::Keep;
}

Focus QuitLayer::on_button(std::size_t index, Out& out) {
    if (index == 0) {
        confirm(out);
        return Focus::Keep;
    }
    return Focus::Release;
}

bool QuitLayer::visible() const { return focused(); }

bool QuitLayer::wants_quit() const { return confirmed; }

void QuitLayer::on_focus() { confirmed = false; }

void QuitLayer::draw(const RenderInfo& ctx) {
    hits.begin(ctx);
    DialogView::draw(ctx, DIALOG, hits);
}
