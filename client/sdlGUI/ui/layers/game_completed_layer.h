#pragma once

#include <string>

#include "../../world/hud/game_completed_view.h"
#include "../ui_layer.h"

class GameCompletedLayer : public UiLayer {
private:
    std::string player_name;
    GameCompletedView view;
    bool completed = false;
    bool exit_requested = false;
    FocusWish wish = FocusWish::None;

    void request_exit(Out& out);

public:
    explicit GameCompletedLayer(std::string name);

    bool visible() const override;
    bool wants_quit() const override;
    FocusWish focus_wish() const override;
    void update(const State& state) override;
    Focus handle(const InputEvent& e, Out& out) override;
    void draw(const RenderInfo& ctx) override;
};
