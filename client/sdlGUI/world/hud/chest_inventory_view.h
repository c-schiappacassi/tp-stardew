#pragma once
#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../../state.h"
#include "../../ui/hitboxes.h"
#include "dtos/inventory_dtos.h"
#include "dtos/player_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"
#include "slot_view.h"
#include "ui_box.h"

class ChestInventoryView {
private:
    static constexpr int COLUMNS = 10;

    std::optional<uint32_t> open_id;
    std::vector<SlotView> slot_views;

public:
    ChestInventoryView() = default;

    void update(const PlayerDataLocal& local);

    void draw(const RenderInfo& ctx, Hitboxes& hits);

    bool is_open() const;
    std::optional<uint32_t> id() const;

    std::optional<Stack> stack_at(uint8_t slot) const;
};
