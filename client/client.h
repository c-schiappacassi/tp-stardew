#pragma once

#include <QApplication>
#include <iostream>

#include "network.h"
#include "qt/main_window.h"
#include "sdlGUI/game.h"

class Client {
private:
    int& argc;
    QApplication app;
    NetworkManager net;
    MainWindow menu;

public:
    Client(int& argc, char* argv[]): argc(argc), app(this->argc, argv), net(argv[1], argv[2]), menu(net) {}

    int exe() {
        menu.showMaximized();
        const int result = QApplication::exec();
        if (menu.gameStatus()) {
            std::cout << "Partida: " << menu.gameStatus()->gameId << '\n';
            const ConstMapData map = net.recvMap();
            Game game(net, menu.userName(), *menu.gameStatus(), map);
            game.exe();
        }
        return result;
    }
};