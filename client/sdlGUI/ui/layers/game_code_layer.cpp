#include "game_code_layer.h"

#include <set>

#include "../../render_info.h"

namespace {
    const std::set<Key> CLOSE_KEYS{Key::C, Key::Escape, Key::Enter};
}

GameCodeLayer::GameCodeLayer(const std::string& game_id):
        dialog{{"Game code: " + game_id}, {UiSpriteId::OkButton}} {}

Focus GameCodeLayer::on_key(Key key, Out&) {
    return CLOSE_KEYS.contains(key) ? Focus::Release : Focus::Keep;
}

Focus GameCodeLayer::on_button(std::size_t, Out&) { return Focus::Release; }

bool GameCodeLayer::visible() const { return focused(); }

void GameCodeLayer::draw(const RenderInfo& ctx) {
    hits.begin(ctx);
    DialogView::draw(ctx, dialog, hits);
}
