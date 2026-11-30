#pragma once

#include <cstddef>

#include "../hitboxes.h"
#include "../ui_layer.h"

class ModalLayer : public UiLayer {
protected:
    Hitboxes hits;

    virtual Focus on_button(std::size_t index, Out& out) = 0;
    virtual Focus on_key(Key key, Out& out);

public:
    Focus handle(const InputEvent& e, Out& out) override;
};
