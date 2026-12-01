#pragma once

#include <string>

#include "game/game_manager.h"
#include "network/acceptor.h"

#include "socket.h"

class Server {
private:
    const std::string port;
    GameManager manager;
    Socket listener;
    Acceptor acceptor;
    bool started = false;

    static GameManager loadGameManager();

public:
    explicit Server(std::string port);
    ~Server();

    void exe();
};
