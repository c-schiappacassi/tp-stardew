#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <optional>
#include <string>
#include <vector>

#include "dtos/command_dtos.h"
#include "dtos/game_dtos.h"
#include "dtos/response_dtos.h"

class NetworkManager;
class QStackedWidget;
class UsernameScreen;
class StartMenuScreen;
class JoinScreen;
class JoinCharacterScreen;
class LoadScreen;
class NewGameScreen;

class MainWindow: public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(NetworkManager& net, QWidget* parent = nullptr);
    const std::optional<ServerStatus>& gameStatus() const { return entryStatus; }
    const std::string& userName() const { return username; }

private:
    void wireUsername(UsernameScreen* usernameScreen, StartMenuScreen* startMenu);
    void wireStartMenu(StartMenuScreen* startMenu, JoinScreen* joinScreen, LoadScreen* loadScreen,
                       NewGameScreen* newGameScreen);
    void wireJoin(JoinScreen* joinScreen, JoinCharacterScreen* joinCharacterScreen,
                  StartMenuScreen* startMenu);
    void wireLoad(LoadScreen* loadScreen, StartMenuScreen* startMenu);
    void wireNewGame(NewGameScreen* newGameScreen, StartMenuScreen* startMenu);
    ServerStatus send(const CommandDTO& dto);
    qtStatus sendQt(const CommandDTO& dto);
    void enterGame(const ServerStatus& status);

    QStackedWidget* stack;
    NetworkManager& net;
    std::string username;
    std::vector<GameInfoDTO> games;
    std::string joinCode;
    std::optional<ServerStatus> entryStatus;
};

#endif  // MAINWINDOW_H
