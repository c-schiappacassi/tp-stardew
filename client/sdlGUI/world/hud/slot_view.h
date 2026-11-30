#pragma once
#include <cstdint>
#include <optional>
#include <string>

#include <SDL2pp/SDL2pp.hh>

#include "ui_box.h"

#include <utility>
#include "dtos/inventory_dtos.h"
#include "position.h"
#include "game_time.h"
#include "protocol_types.h"

namespace slot_layout {
    constexpr int SLOT_PX = 64;
    constexpr int PANEL_CORNER = 16;
}

class SlotView {
private:
    std::optional<Stack> stack;
    bool selected = false;
    std::string label;

public:
    SlotView() = default;

    void set_stack(const std::optional<Stack>& new_stack) { stack = new_stack; }
    void set_selected(bool value) { selected = value; }
    void set_label(std::string text) { label = std::move(text); }

    const std::optional<Stack>& get_stack() const { return stack; }
    bool empty() const { return !stack.has_value(); }

    void draw(const UiBox& slot) const;
};
