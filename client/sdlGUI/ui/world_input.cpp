#include "world_input.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>

namespace {
    constexpr int HOTBAR_SLOTS = 9;

    const std::map<Key, Direction> DIRECTION_KEYS{
        {Key::W, Direction::Up},    {Key::Up, Direction::Up},
        {Key::S, Direction::Down},  {Key::Down, Direction::Down},
        {Key::A, Direction::Left},  {Key::Left, Direction::Left},
        {Key::D, Direction::Right}, {Key::Right, Direction::Right},
    };

    std::optional<Direction> direction_of(Key key) {
        const auto it = DIRECTION_KEYS.find(key);
        return it != DIRECTION_KEYS.end() ? std::optional<Direction>{it->second} : std::nullopt;
    }

    std::optional<uint8_t> slot_of(Key key) {
        const int index = static_cast<int>(key) - static_cast<int>(Key::Num1);
        if (index < 0 || index >= HOTBAR_SLOTS) {
            return std::nullopt;
        }
        return static_cast<uint8_t>(index);
    }
}

WorldInput::WorldInput(std::string name): player_name(std::move(name)) {}

Direction WorldInput::current() const { return held.empty() ? Direction::None : held.back(); }

void WorldInput::release(Direction d) { held.erase(std::remove(held.begin(), held.end(), d), held.end()); }

void WorldInput::key_down(Key key, Out& out) {
    if (const auto dir = direction_of(key)) {
        release(*dir);
        held.push_back(*dir);
    } else if (const auto slot = slot_of(key)) {
        auto dto = std::make_shared<SelectSlotDTO>(player_name);
        dto->slot = *slot;
        out.push_back(dto);
    }
}

void WorldInput::interact(Out& out) {
    auto dto = std::make_shared<InteractDTO>(player_name);
    dto->dir = current();
    out.push_back(dto);
}

void WorldInput::handle(const InputEvent& e, Out& out) {
    switch (e.type) {
        case InputEvent::Type::KeyDown:
            if (!e.repeat) {
                key_down(e.key, out);
            }
            break;
        case InputEvent::Type::KeyUp:
            if (const auto dir = direction_of(e.key)) {
                release(*dir);
            }
            break;
        case InputEvent::Type::MouseDown:
            if (e.button == MouseButton::Left) {
                interact(out);
            }
            break;
        default: break;
    }
}

void WorldInput::release_all() { held.clear(); }

void WorldInput::end_frame(Out& out) {
    const Direction dir = current();
    if (dir == last_sent) {
        return;
    }
    auto dto = std::make_shared<MoveDTO>(player_name);
    dto->dir = dir;
    out.push_back(dto);
    last_sent = dir;
}
