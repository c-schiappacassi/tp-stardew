cmake_minimum_required(VERSION 3.24)

# Also accept the former Qt-only build entry point.
if(NOT TARGET taller_client)
    project(stardew_client_qt LANGUAGES C CXX)
    set(TALLER_SERVER OFF CACHE BOOL "" FORCE)
    set(TALLER_EDITOR OFF CACHE BOOL "" FORCE)
    set(TALLER_TESTS OFF CACHE BOOL "" FORCE)
    add_subdirectory(../.. stardew)
    add_custom_target(stardew_client_qt DEPENDS taller_client)
    return()
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets GLOBAL)
set_target_properties(taller_client PROPERTIES AUTOMOC ON)

target_sources(taller_client PRIVATE
    main_window.h main_window.cpp
    screens/username_screen.h screens/username_screen.cpp
    screens/start_menu_screen.h screens/start_menu_screen.cpp
    screens/character_screen.h screens/character_screen.cpp
    screens/new_game_screen.h screens/new_game_screen.cpp
    screens/load_screen.h screens/load_screen.cpp
    screens/join_screen.h screens/join_screen.cpp
    screens/join_character_screen.h screens/join_character_screen.cpp
    widgets/sprite_button.h widgets/sprite_button.cpp
    widgets/map_selector.h widgets/map_selector.cpp
    common/farmer_sprites.h common/farmer_sprites.cpp
    common/color_palette.h common/color_palette.cpp
    common/menu_helpers.h common/menu_helpers.cpp
)
target_link_libraries(taller_client PRIVATE Qt6::Core Qt6::Widgets)
