#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>

#include "../../world/hud/chest_inventory_view.h"

#include "modal_layer.h"

class ChestLayer: public ModalLayer {
private:
    std::string player_name;
    ChestInventoryView view;
    std::map<uint8_t, Stack> inventory;

    FocusWish wish = FocusWish::None;
    std::size_t chest_slots = 0;

    void request_close(Out& out);
    void withdraw(uint8_t slot, Out& out);
    void deposit(uint8_t slot, Out& out);

protected:
    Focus on_key(Key key, Out& out) override;
    Focus on_button(std::size_t index, Out& out) override;

public:
    explicit ChestLayer(std::string name);

    bool visible() const override;
    FocusWish focus_wish() const override;
    void update(const State& state) override;
    void draw(const RenderInfo& ctx) override;
};
