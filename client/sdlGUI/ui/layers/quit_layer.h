#pragma once

#include <cstddef>
#include <string>

#include "modal_layer.h"

class QuitLayer : public ModalLayer {
private:
    std::string player_name;
    bool confirmed = false;

    void confirm(Out& out);

protected:
    Focus on_key(Key key, Out& out) override;
    Focus on_button(std::size_t index, Out& out) override;

public:
    explicit QuitLayer(std::string name);

    bool visible() const override;
    bool wants_quit() const override;
    void on_focus() override;
    void draw(const RenderInfo& ctx) override;
};
