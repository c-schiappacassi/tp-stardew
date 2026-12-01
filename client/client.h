#pragma once

#include <QApplication>
#include <iostream>

#include "qt/main_window.h"
#include "sdlGUI/game.h"

#include "network.h"

class Client {
private:
    int& argc;
    QApplication app;
    NetworkManager net;
    MainWindow menu;

public:
    explicit Client(int& argc, char* argv[]);

    int exe();
};
