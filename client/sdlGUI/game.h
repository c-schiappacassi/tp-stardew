#pragma once

#include <string>

#include "game_ui.h"
#include "network.h"
#include "state.h"

class Game {
private:
    bool running = true;
    std::string player_name;
    NetworkManager& net;
    State currentState;
    GameUI ui;

    void loopInternalLogic(int64_t it);

public:
    Game(NetworkManager& net, const std::string& player_name, const ServerStatus& initialStatus,
         const ConstMapData& map);

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void exe();
};
