#pragma once

#include <cstddef>
#include <string>

#include "../../world/hud/dialog_view.h"
#include "modal_layer.h"

class GameCodeLayer : public ModalLayer {
private:
    DialogView::Spec dialog;

protected:
    Focus on_key(Key key, Out& out) override;
    Focus on_button(std::size_t index, Out& out) override;

public:
    explicit GameCodeLayer(const std::string& game_id);

    bool visible() const override;
    void draw(const RenderInfo& ctx) override;
};
