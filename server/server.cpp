#include "server.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "config/game_toml_reader.h"
#include "config/interior_toml_reader.h"
#include "server_constants.h"

GameManager Server::loadGameManager(const std::string& worldPath) {
    WorldData world;
    if (!worldPath.empty()) {
        world = GameTomlReader{}.read(worldPath);
    }
    for (auto directory = std::filesystem::current_path();; directory = directory.parent_path()) {
        const auto candidate = directory / server_constants::INTERIORS_TOML_PATH;
        if (std::filesystem::is_regular_file(candidate)) {
            world.config.interiors = InteriorTomlReader{}.readFile(candidate.string());
            return GameManager(world.config, world.farm);
        }
        if (directory == directory.root_path())
            break;
    }
    throw std::runtime_error(std::string(server_constants::INTERIORS_TOML_NOT_FOUND_PREFIX) + server_constants::INTERIORS_TOML_PATH);
}

Server::Server(std::string port, const std::string& worldPath):
    port(std::move(port)), manager(loadGameManager(worldPath)), listener(this->port.c_str()),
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
    while (std::getline(std::cin, command) && command != server_constants::Q) {
    }
}
