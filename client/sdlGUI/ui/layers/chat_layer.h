#pragma once

#include <chrono>
#include <cstddef>
#include <string>

#include "../../world/hud/chat_view.h"
#include "../ui_layer.h"

#include "chat_prompt.h"

class ChatLayer: public UiLayer {
private:
    using Clock = std::chrono::steady_clock;

    std::string player_name;
    ChatView view;
    ChatPrompt prompt;

    std::size_t seen_messages = 0;
    Clock::time_point peek_until{};

    std::size_t scroll = 0;
    std::size_t max_scroll = 0;

    bool peeking() const;
    Focus on_key(const InputEvent& e, Out& out);
    void send(Out& out);
    void scroll_by(int lines);

public:
    explicit ChatLayer(std::string name);

    bool visible() const override;
    void on_focus() override;
    void on_blur() override;
    void update(const State& state) override;
    Focus handle(const InputEvent& e, Out& out) override;
    void draw(const RenderInfo& ctx) override;
};
