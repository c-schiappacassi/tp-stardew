#pragma once
#include <cstddef>
#include <string>

#include "../../world/hud/dialog_view.h"
#include "modal_layer.h"

class GameCodeLayer : public ModalLayer {
private:
    DialogView::Spec dialog;

protected:
    Focus on_key(Key key, Out&) override {
        switch (key) {
            case Key::C:
            case Key::Escape:
            case Key::Enter: return Focus::Release;
            default: return Focus::Keep;
        }
    }

    Focus on_button(std::size_t, Out&) override { return Focus::Release; }

public:
    explicit GameCodeLayer(const std::string& game_id): dialog{{"Game code: " + game_id}, {UiSpriteId::OkButton}} {}

    bool visible() const override { return focused(); }

    void draw(const RenderInfo& ctx) override {
        hits.begin(ctx);
        DialogView::draw(ctx, dialog, hits);
    }
};
