#include "chat_layer.h"

#include <algorithm>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>

#include "../../render_info.h"
#include "../../state.h"
#include "dtos/command_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

namespace {
using PromptEdit = void (ChatPrompt::*)();

constexpr std::chrono::milliseconds PEEK_DURATION{5000};
constexpr int WHEEL_LINES = 2;

const std::map<Key, PromptEdit> EDIT_KEYS{
        {Key::Backspace, &ChatPrompt::erase},
        {Key::Up, &ChatPrompt::previous},
        {Key::Down, &ChatPrompt::next},
};

const std::set<Key> CLOSE_KEYS{Key::Enter, Key::Escape};
}  // namespace

ChatLayer::ChatLayer(std::string name): player_name(std::move(name)) {}

bool ChatLayer::peeking() const { return Clock::now() < peek_until; }

Focus ChatLayer::handle(const InputEvent& e, Out& out) {
    switch (e.type) {
        case InputEvent::Type::Text:
            prompt.type(e.text);
            break;
        case InputEvent::Type::Paste:
            prompt.paste(e.text);
            break;
        case InputEvent::Type::MouseWheel:
            scroll_by(e.y_wheel * WHEEL_LINES);
            break;
        case InputEvent::Type::KeyDown:
            return on_key(e, out);
        default:
            break;
    }
    return Focus::Keep;
}

Focus ChatLayer::on_key(const InputEvent& e, Out& out) {
    if (const auto edit = EDIT_KEYS.find(e.key); edit != EDIT_KEYS.end()) {
        (prompt.*edit->second)();
        return Focus::Keep;
    }
    if (e.repeat || !CLOSE_KEYS.contains(e.key)) {
        return Focus::Keep;
    }
    if (e.key == Key::Enter) {
        send(out);
    }
    return Focus::Release;
}

void ChatLayer::send(Out& out) {
    const auto text = prompt.submit();
    if (!text) {
        return;
    }
    auto dto = std::make_shared<ChatDTO>(player_name);
    dto->text = *text;
    out.push_back(dto);
}

void ChatLayer::scroll_by(int lines) {
    const int64_t next = static_cast<int64_t>(scroll) + lines;
    scroll = static_cast<std::size_t>(
            std::clamp<int64_t>(next, 0, static_cast<int64_t>(max_scroll)));
}

bool ChatLayer::visible() const { return focused() || peeking(); }

void ChatLayer::on_focus() {
    prompt.reset();
    scroll = 0;
}

void ChatLayer::on_blur() {
    prompt.clear();
    scroll = 0;
    peek_until = Clock::time_point{};
}

void ChatLayer::update(const State& state) {
    const std::size_t total = state.get_chat_history().size();
    if (total > seen_messages) {
        peek_until = Clock::now() + PEEK_DURATION;
    }
    seen_messages = total;
}

void ChatLayer::draw(const RenderInfo& ctx) {
    max_scroll = view.draw(ctx, prompt.text(), focused(), scroll);
}
