#pragma once

#include <cstddef>
#include <string>

#include "modal_layer.h"

class ReadyToSleepLayer : public ModalLayer {
private:
    std::string player_name;
    bool open = false;
    bool confirmed = false;
    bool cancelled = false;
    FocusWish wish = FocusWish::None;
    bool unconscious = false;

    bool showing_wait() const;
    void confirm(Out& out);
    void cancel(Out& out);

protected:
    Focus on_key(Key key, Out& out) override;
    Focus on_button(std::size_t index, Out& out) override;

public:
    explicit ReadyToSleepLayer(std::string name);

    bool visible() const override;
    FocusWish focus_wish() const override;
    bool waiting() const;
    void update(const State& state) override;
    void draw(const RenderInfo& ctx) override;
};
