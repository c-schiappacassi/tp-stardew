#include "chest_layer.h"

#include <memory>
#include <utility>

#include <SDL2pp/SDL2pp.hh>

#include "../../render_info.h"
#include "../../state.h"
#include "../../world/hud/hotbar_view.h"

#include <string>
#include <map>
#include "dtos/command_dtos.h"
#include "dtos/inventory_dtos.h"
#include "dtos/player_dtos.h"
#include "protocol_types.h"
#include "position.h"
#include "game_time.h"

ChestLayer::ChestLayer(std::string name): player_name(std::move(name)) {}

void ChestLayer::request_close(Out& out) {
    out.push_back(std::make_shared<CloseChestDTO>(player_name));
}

void ChestLayer::withdraw(uint8_t slot, Out& out) {
    const auto stack = view.stack_at(slot);
    if (!stack || !view.id()) {
        return;
    }
    auto dto = std::make_shared<SelectItemDTO>(player_name);
    dto->chestId = *view.id();
    dto->slot = slot;
    dto->quantity = stack->quantity;
    out.push_back(dto);
}

void ChestLayer::deposit(uint8_t slot, Out& out) {
    const auto it = inventory.find(slot);
    if (it == inventory.end() || !view.id()) {
        return;
    }
    auto dto = std::make_shared<ItemTransferDTO>(player_name);
    dto->chestId = *view.id();
    dto->slot = slot;
    dto->quantity = it->second.quantity;
    out.push_back(dto);
}

Focus ChestLayer::on_key(Key key, Out& out) {
    if (key == Key::Escape) {
        request_close(out);
        return Focus::Keep;
    }

    const int index = static_cast<int>(key) - static_cast<int>(Key::Num1);
    if (index >= 0 && index < HotbarView::COUNT) {
        deposit(static_cast<uint8_t>(index), out);
    }
    return Focus::Keep;
}

Focus ChestLayer::on_button(std::size_t index, Out& out) {
    if (index < chest_slots) {
        withdraw(static_cast<uint8_t>(index), out);
    } else {
        deposit(static_cast<uint8_t>(index - chest_slots), out);
    }
    return Focus::Keep;
}

bool ChestLayer::visible() const { return view.is_open(); }

FocusWish ChestLayer::focus_wish() const { return wish; }

void ChestLayer::update(const State& state) {
    const PlayerDataLocal& local = state.get_local();
    const bool was_open = view.is_open();

    view.update(local);
    inventory = local.items;

    wish = FocusWish::None;
    if (view.is_open() && !was_open) {
        wish = FocusWish::Acquire;
    } else if (!view.is_open() && was_open) {
        wish = FocusWish::Release;
    }
}

void ChestLayer::draw(const RenderInfo& ctx) {
    hits.begin(ctx);
    view.draw(ctx, hits);
    chest_slots = hits.size();
    for (const SDL2pp::Rect& slot : HotbarView::slot_rects(ctx)) hits.add(slot);
}
