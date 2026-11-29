#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "server.h"
#include "server_constants.h"

static std::string readWorldPath(int argc, char* const argv[]) {
    std::string worldPath;
    for (int i = 2; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument != server_constants::OPTION_WORLD) {
            throw std::invalid_argument(server_constants::UNKNOWN_ARGUMENT_PREFIX + argument);
        }
        if (!worldPath.empty() || i + 1 == argc ||
            std::string(argv[i + 1]).starts_with(server_constants::OPTION_PREFIX)) {
            throw std::invalid_argument(argument + server_constants::REQUIRES_A_SINGLE_TOML_FILE_SUFFIX);
        }
        worldPath = argv[++i];
    }
    return worldPath;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << server_constants::USAGE_PREFIX << argv[0] << server_constants::PORT_WORLD_FILE_TOML_SEPARATOR;
        return 1;
    }

    try {
        Server server(argv[1], readWorldPath(argc, argv));
        server.exe();

        return 0;

    } catch (const std::exception& e) {
        std::cerr << server_constants::SERVER_ERROR_PREFIX<< e.what() << server_constants::NEWLINE;
        return 1;
    }
}
