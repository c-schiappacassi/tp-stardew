target_sources(taller_editor
    PRIVATE
    # .cpp files
    main.cpp
    screens/main_window.cpp
    screens/map_editor_screen.cpp
    widgets/sprite_button.cpp
    screens/start_screen.cpp
    model/catalog.cpp
    zone/side_bar.cpp
    zone/sprites.cpp
    zone/zone_tab.cpp
    model/world_map.cpp
    model/zone_map.cpp
    zone/zone_canvas.cpp
    model/zone_options.cpp
    model/map_wriiter.cpp
    model/map_reader.cpp
    model/map_validator.cpp
    PUBLIC
    # .h files
    editor_constants.h
    screens/main_window.h
    screens/map_editor_screen.h
    widgets/sprite_button.h
    screens/start_screen.h
    model/catalog.h
    zone/side_bar.h
    zone/sprites.h
    zone/zone_tab.h
    model/world_map.h
    model/zone_map.h
    zone/tool.h
    zone/zone_canvas.h
    model/zone_options.h
    model/map_wriiter.h
    model/map_reader.h
    model/map_validator.h
    )

target_include_directories(taller_editor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_definitions(taller_editor PRIVATE
        ASSETS_DIR="${PROJECT_SOURCE_DIR}/common/assets"
        MAPS_DIR="${PROJECT_SOURCE_DIR}/maps"
)
