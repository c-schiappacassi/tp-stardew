#include "ui_manager.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <utility>

#include "layers/chat_layer.h"
#include "layers/chest_layer.h"
#include "layers/game_code_layer.h"
#include "layers/game_completed_layer.h"
#include "layers/hud_layer.h"
#include "layers/minimap_layer.h"
#include "layers/night_sky_layer.h"
#include "layers/quit_layer.h"
#include "layers/ready_to_sleep_layer.h"
#include "layers/volume_layer.h"

namespace {

template <class Layer, class... Args>
Layer& emplace(std::vector<std::unique_ptr<UiLayer>>& layers, Args&&... args) {
    auto layer = std::make_unique<Layer>(std::forward<Args>(args)...);
    Layer& ref = *layer;
    layers.push_back(std::move(layer));
    return ref;
}

char printable_char(Key key) {
    const auto code = static_cast<int32_t>(key);
    return (code >= 32 && code < 127) ? static_cast<char>(code) : '\0';
}

}  // namespace

UiManager::UiManager(const std::string& player_name, const std::string& game_id, Audio& audio):
        world(player_name) {
    emplace<HudLayer>(layers);
    emplace<ChestLayer>(layers, player_name);

    NightSkyLayer& sky = emplace<NightSkyLayer>(layers);

    openers[Key::M] = &emplace<MinimapLayer>(layers);
    openers[Key::T] = &emplace<ChatLayer>(layers, player_name);
    openers[Key::Escape] = &emplace<QuitLayer>(layers, player_name);
    openers[Key::V] = &emplace<VolumeLayer>(layers, audio);
    openers[Key::C] = &emplace<GameCodeLayer>(layers, game_id);

    ReadyToSleepLayer& sleep = emplace<ReadyToSleepLayer>(layers, player_name);
    sky.watch(sleep);

    emplace<GameCompletedLayer>(layers, player_name);
}

UiManager::~UiManager() = default;

void UiManager::route_to_focused(const InputEvent& e, Out& out) {
    if (e.type == InputEvent::Type::Text && swallow != 0) {
        const bool is_opener = e.text.size() == 1 &&
                               std::tolower(static_cast<unsigned char>(e.text[0])) == swallow;
        swallow = 0;
        if (is_opener) {
            return;
        }
    }
    if (focused->handle(e, out) == Focus::Release) {
        release_focus();
    }
}

void UiManager::focus(UiLayer& layer) {
    if (focused == &layer) {
        return;
    }
    release_focus();
    focused = &layer;
    layer.has_focus = true;
    world.release_all();
    layer.on_focus();
}

void UiManager::release_focus() {
    if (focused == nullptr) {
        return;
    }
    UiLayer* layer = focused;
    focused = nullptr;
    layer->has_focus = false;
    layer->on_blur();
}

void UiManager::release(const UiLayer& layer) {
    if (focused == &layer) {
        release_focus();
    }
}

void UiManager::dispatch(const InputEvent& e, Out& out) {
    switch (e.type) {
        case InputEvent::Type::Quit:
            quit = true;
            return;
        case InputEvent::Type::FocusLost:
            world.release_all();
            return;
        default:
            break;
    }

    if (focused != nullptr) {
        route_to_focused(e, out);
        return;
    }

    if (e.type == InputEvent::Type::KeyDown && !e.repeat) {
        const auto opener = openers.find(e.key);
        if (opener != openers.end()) {
            focus(*opener->second);
            swallow = printable_char(e.key);
            return;
        }
    }

    world.handle(e, out);
}

void UiManager::end_frame(Out& out) {
    world.end_frame(out);
    swallow = 0;
}

void UiManager::draw(const RenderInfo& ctx) {
    for (auto& layer: layers) {
        if (layer->visible()) {
            layer->draw(ctx);
        }
    }
}

bool UiManager::input_captured() const { return focused != nullptr; }

bool UiManager::quit_requested() const {
    return quit || std::any_of(layers.begin(), layers.end(),
                               [](const auto& layer) { return layer->wants_quit(); });
}

void UiManager::update(const State& state) {
    for (auto& layer: layers) {
        layer->update(state);
        switch (layer->focus_wish()) {
            case FocusWish::Acquire:
                focus(*layer);
                break;
            case FocusWish::Release:
                release(*layer);
                break;
            case FocusWish::None:
                break;
        }
    }
}
