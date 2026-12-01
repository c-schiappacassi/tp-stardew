#include <exception>
#include <iostream>

#include "server.h"
#include "server_constants.h"

int main(int argc, const char* argv[]) {
    if (argc != 2) {
        std::cerr << server_constants::USAGE_PREFIX << argv[0]
                  << server_constants::PORT_ARGUMENT_SUFFIX;
        return 1;
    }

    try {
        Server server(argv[1]);
        server.exe();

        return 0;
    } catch (const std::exception& e) {
        std::cerr << server_constants::SERVER_ERROR_PREFIX << e.what() << server_constants::NEWLINE;
        return 1;
    }
}
