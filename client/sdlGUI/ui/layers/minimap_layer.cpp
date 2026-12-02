#include "minimap_layer.h"

#include <set>

#include "../../render_info.h"
#include "../../state.h"

namespace {
const std::set<Key> CLOSE_KEYS{Key::M, Key::Escape};
}

bool MinimapLayer::visible() const { return focused(); }

void MinimapLayer::update(const State& state) { view.update(state.get_players()); }

Focus MinimapLayer::handle(const InputEvent& e, Out&) {
    const bool clicked = e.type == InputEvent::Type::MouseDown;
    const bool closed =
            e.type == InputEvent::Type::KeyDown && !e.repeat && CLOSE_KEYS.contains(e.key);
    return (clicked || closed) ? Focus::Release : Focus::Keep;
}

void MinimapLayer::draw(const RenderInfo& ctx) { view.draw(ctx); }
