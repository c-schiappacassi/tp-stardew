target_sources(taller_tests
    PRIVATE
    # .cpp files
        protocol/protocol_connection.cpp
        protocol/lobby_protocol_test.cpp
        protocol/commands_protocol_test.cpp
        protocol/status_protocol_test.cpp
        protocol/map_protocol_test.cpp
        protocol/buffer_protocol_test.cpp
        protocol/farm_protocol_test.cpp
        protocol/mine_protocol_test.cpp
        protocol/chest_protocol_test.cpp
        protocol/community_protocol_test.cpp
        protocol/interior_protocol_test.cpp
        ../client/client_protocol.cpp
        ../server/network/server_protocol.cpp

    PUBLIC
    # .h files
        protocol/protocol_connection.h
)

target_include_directories(taller_tests
    PUBLIC
    ../client
    ../server
)

target_compile_definitions(taller_tests PRIVATE WORLD_EXAMPLE_PATH="${PROJECT_SOURCE_DIR}/server/config/world.toml")
