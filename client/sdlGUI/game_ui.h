#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "dtos/command_dtos.h"
#include "dtos/map_dtos.h"
#include "dtos/player_dtos.h"
#include "sdlGUI/asset_handling/asset_manager.h"
#include "sdlGUI/audio/audio.h"
#include "sdlGUI/camera.h"
#include "sdlGUI/render_info.h"
#include "sdlGUI/ui/sdl_input.h"
#include "sdlGUI/ui/ui_manager.h"
#include "sdlGUI/world/world_view.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"
#include "state.h"

class GameUI {
private:
    SDL2pp::SDL sdl;
    SDL2pp::Window window;
    SDL2pp::Renderer renderer;
    Audio audio;
    AssetManager asset_manager;
    Camera cam;
    Zone currentZone = Zone::Farm;
    std::string local_player;
    WorldView world;
    SdlInput input;
    UiManager ui;

    void update_camera(const State& state);

public:
    GameUI(const std::string& local_player, const std::string& gameId,
           const ConstMapData& map_data);

    GameUI(const GameUI&) = delete;
    GameUI& operator=(const GameUI&) = delete;

    std::vector<std::shared_ptr<CommandDTO>> poll_input();
    bool quit_requested() const;

    void update(const State& state, long long it);
};
