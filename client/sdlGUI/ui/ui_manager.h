#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "input_event.h"
#include "ui_layer.h"
#include "world_input.h"

class Audio;

class UiManager {
public:
    using Out = UiLayer::Out;

private:
    WorldInput world;
    std::vector<std::unique_ptr<UiLayer>> layers;
    std::map<Key, UiLayer*> openers;
    UiLayer* focused = nullptr;

    char swallow = 0;
    bool quit = false;

    void route_to_focused(const InputEvent& e, Out& out);
    void focus(UiLayer& layer);
    void release_focus();
    void release(const UiLayer& layer);

public:
    UiManager(const std::string& player_name, const std::string& game_id, Audio& audio);
    ~UiManager();

    UiManager(const UiManager&) = delete;
    UiManager& operator=(const UiManager&) = delete;

    void dispatch(const InputEvent& e, Out& out);
    void end_frame(Out& out);
    void update(const State& state);
    void draw(const RenderInfo& ctx);

    bool input_captured() const;
    bool quit_requested() const;
};
