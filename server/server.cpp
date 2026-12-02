#include "server.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "config/gameplay_toml_reader.h"
#include "config/interior_toml_reader.h"

#include "server_constants.h"

GameManager Server::loadGameManager() {
    for (auto directory = std::filesystem::current_path();; directory = directory.parent_path()) {
        const auto interiors = directory / server_constants::INTERIORS_TOML_PATH;
        if (std::filesystem::is_regular_file(interiors)) {
            auto config = gameplay_toml::readFile(interiors.parent_path() / "gameplay.toml");
            config.interiors =
                    InteriorTomlReader::readFile(interiors.string(), config.player.rules.collision,
                                                 config.worldInteractions.bedRange);
            return GameManager(config);
        }
        if (directory == directory.root_path())
            break;
    }
    throw std::runtime_error(std::string(server_constants::INTERIORS_TOML_NOT_FOUND_PREFIX) +
                             server_constants::INTERIORS_TOML_PATH);
}

Server::Server(std::string port):
        port(std::move(port)),
        manager(loadGameManager()),
        listener(this->port.c_str()),
        acceptor(listener, manager) {}

Server::~Server() {
    if (started) {
        acceptor.stop();
        acceptor.join();
    }
}

void Server::exe() {
    if (started)
        return;

    acceptor.start();
    started = true;
    std::cout << server_constants::SERVER_LISTENING_ON_PREFIX << port << '\n';

    std::string command;
    while (std::getline(std::cin, command) && command != server_constants::Q) {}
}
