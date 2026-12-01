#include "client.h"

Client::Client(int& argc, char* argv[]):
        argc(argc), app(this->argc, argv), net(argv[1], argv[2]), menu(net) {}

int Client::exe() {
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
