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

    static GameManager loadGameManager(const std::string& worldPath);

public:
    Server(std::string port, const std::string& worldPath);
    ~Server();

    void exe();
};
