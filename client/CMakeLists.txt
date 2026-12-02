target_sources(taller_client
    PRIVATE
    # .cpp files
    main.cpp
    client.cpp
    client_protocol.cpp

    network.cpp
    recv_thread.cpp
    send_thread.cpp

    sdlGUI/game.cpp
    sdlGUI/utils.cpp
    sdlGUI/state.cpp
    sdlGUI/draw_helpers.cpp
    sdlGUI/clip_player.cpp
    sdlGUI/camera.cpp
    sdlGUI/animator.cpp
    sdlGUI/game_ui.cpp
    sdlGUI/asset_handling/asset_manager.cpp

    sdlGUI/audio/audio.cpp
    sdlGUI/audio/sound_emitter.cpp

    sdlGUI/sprites/scoped_alpha.cpp
    sdlGUI/sprites/scoped_tint.cpp
    sdlGUI/sprites/sprite.cpp
    sdlGUI/sprites/flippable_sprite.cpp
    sdlGUI/sprites/animated_frame.cpp
    sdlGUI/sprites/tool_frame.cpp


    sdlGUI/ui/input_event.cpp
    sdlGUI/ui/sdl_input.cpp
    sdlGUI/ui/hitboxes.cpp
    sdlGUI/ui/ui_layer.cpp
    sdlGUI/ui/ui_manager.cpp
    sdlGUI/ui/world_input.cpp
    sdlGUI/ui/layers/modal_layer.cpp
    sdlGUI/ui/layers/chat_layer.cpp
    sdlGUI/ui/layers/chest_layer.cpp
    sdlGUI/ui/layers/chat_prompt.cpp
    sdlGUI/ui/layers/game_code_layer.cpp
    sdlGUI/ui/layers/game_completed_layer.cpp
    sdlGUI/ui/layers/hud_layer.cpp
    sdlGUI/ui/layers/minimap_layer.cpp
    sdlGUI/ui/layers/night_sky_layer.cpp
    sdlGUI/ui/layers/quit_layer.cpp
    sdlGUI/ui/layers/ready_to_sleep_layer.cpp
    sdlGUI/ui/layers/volume_layer.cpp

    sdlGUI/world/background/furniture_view.cpp
    sdlGUI/world/background/chest_view.cpp
    sdlGUI/world/background/item_view.cpp
    sdlGUI/world/background/background.cpp
    sdlGUI/world/background/tile_view.cpp
    sdlGUI/world/background/static_sprite_view.cpp
    sdlGUI/world/background/background_zone_view.cpp

    sdlGUI/world/effects/listeners/health_listener.cpp

    sdlGUI/world/effects/triggers/rising_edge.cpp
    sdlGUI/world/effects/triggers/animal_call_trigger.cpp
    sdlGUI/world/effects/triggers/attack_trigger.cpp
    sdlGUI/world/effects/triggers/chest_trigger.cpp
    sdlGUI/world/effects/triggers/crop_trigger.cpp
    sdlGUI/world/effects/triggers/frenzy_trigger.cpp
    sdlGUI/world/effects/triggers/health_trigger.cpp
    sdlGUI/world/effects/triggers/soil_trigger.cpp
    sdlGUI/world/effects/triggers/step_trigger.cpp
    sdlGUI/world/effects/triggers/tool_trigger.cpp
    sdlGUI/world/effects/triggers/trap_trigger.cpp
    sdlGUI/world/effects/triggers/zone_trigger.cpp

    sdlGUI/world/effects/sounds/ambience_music.cpp
    sdlGUI/world/effects/sounds/animal_call_sound.cpp
    sdlGUI/world/effects/sounds/chest_sound.cpp
    sdlGUI/world/effects/sounds/enemy_hurt_sound.cpp
    sdlGUI/world/effects/sounds/footstep_sound.cpp
    sdlGUI/world/effects/sounds/ore_hit_sound.cpp
    sdlGUI/world/effects/sounds/player_hurt_sound.cpp
    sdlGUI/world/effects/sounds/skull_fire_sound.cpp
    sdlGUI/world/effects/sounds/sword_swing_sound.cpp
    sdlGUI/world/effects/sounds/tilled_sound.cpp
    sdlGUI/world/effects/sounds/trap_sound.cpp
    sdlGUI/world/effects/sounds/vampire_frenzy_sound.cpp
    sdlGUI/world/effects/sounds/watered_sound.cpp

    sdlGUI/world/effects/visual/tint_emitter.cpp
    sdlGUI/world/effects/visual/hit_flash.cpp

    sdlGUI/world/hud/ui_box.cpp
    sdlGUI/world/hud/hud_view.cpp
    sdlGUI/world/hud/dialog_view.cpp
    sdlGUI/world/hud/minimap_view.cpp
    sdlGUI/world/hud/chat_view.cpp
    sdlGUI/world/hud/slot_view.cpp
    sdlGUI/world/hud/hotbar_view.cpp
    sdlGUI/world/hud/chest_inventory_view.cpp
    sdlGUI/world/hud/bar_view.cpp
    sdlGUI/world/hud/night_sky_view.cpp
    sdlGUI/world/hud/game_completed_view.cpp
    sdlGUI/world/hud/dancing_junimo_view.cpp
    sdlGUI/world/hud/volume_view.cpp
    sdlGUI/world/hud/pixel_font.cpp
    sdlGUI/world/hud/chat_pixel_font.cpp
    sdlGUI/world/hud/info_view.cpp

    sdlGUI/world/player/player_view.cpp

    sdlGUI/world/interiors/interior_view.cpp
    sdlGUI/world/interiors/interiors_view.cpp

    sdlGUI/world/mines/ore_view.cpp
    sdlGUI/world/mines/level_view.cpp
    sdlGUI/world/mines/mine_view.cpp
    sdlGUI/world/mines/enemy_view.cpp
    sdlGUI/world/mines/trap_view.cpp
    sdlGUI/world/mines/projectile_view.cpp

    sdlGUI/world/farm/crop_view.cpp
    sdlGUI/world/farm/animal_view.cpp
    sdlGUI/world/farm/farm_view.cpp

    sdlGUI/world/town/town_view.cpp

    sdlGUI/world/lighting.cpp
    sdlGUI/world/map_view.cpp
    sdlGUI/world/world_view.cpp
    sdlGUI/world/zone_view.cpp

    ${CMAKE_SOURCE_DIR}/common/map/map_shapes.cpp

    PUBLIC
    # .h files

    network.h
    recv_thread.h
    send_thread.h

    client.h

    sdlGUI/state.h
    sdlGUI/game_ui.h
    sdlGUI/game.h

    sdlGUI/render_info.h
    sdlGUI/utils.h
    sdlGUI/animator.h
    sdlGUI/clip_player.h
    sdlGUI/camera.h
    sdlGUI/sync_views.h
    sdlGUI/draw_helpers.h
    sdlGUI/sprites/scoped_alpha.h
    sdlGUI/sprites/scoped_tint.h
    sdlGUI/sprites/sprite.h
    sdlGUI/sprites/flippable_sprite.h
    sdlGUI/sprites/animated_frame.h
    sdlGUI/sprites/tool_frame.h

    sdlGUI/asset_handling/sprite_defs.h
    sdlGUI/asset_handling/asset_manager.h
    sdlGUI/asset_handling/sound_defs.h

    sdlGUI/audio/audio.h
    sdlGUI/audio/sound_emitter.h

    sdlGUI/ui/input_event.h
    sdlGUI/ui/sdl_input.h
    sdlGUI/ui/hitboxes.h
    sdlGUI/ui/ui_layer.h
    sdlGUI/ui/ui_manager.h
    sdlGUI/ui/world_input.h
    sdlGUI/ui/layers/modal_layer.h
    sdlGUI/ui/layers/chat_layer.h
    sdlGUI/ui/layers/chat_prompt.h
    sdlGUI/ui/layers/chest_layer.h
    sdlGUI/ui/layers/game_code_layer.h
    sdlGUI/ui/layers/ready_to_sleep_layer.h
    sdlGUI/ui/layers/hud_layer.h
    sdlGUI/ui/layers/quit_layer.h
    sdlGUI/ui/layers/volume_layer.h
    sdlGUI/ui/layers/minimap_layer.h
    sdlGUI/ui/layers/night_sky_layer.h
    sdlGUI/ui/layers/game_completed_layer.h

    sdlGUI/world/lighting.h
    sdlGUI/world/world_view.h
    sdlGUI/world/map_view.h
    sdlGUI/world/zone_view.h
    sdlGUI/world/entity_view.h
    sdlGUI/world/drawable.h

    sdlGUI/world/effects/visual/tint_emitter.h
    sdlGUI/world/effects/visual/hit_flash.h

    sdlGUI/world/effects/listeners/animal_call_listener.h
    sdlGUI/world/effects/listeners/attack_listener.h
    sdlGUI/world/effects/listeners/chest_listener.h
    sdlGUI/world/effects/listeners/crop_listener.h
    sdlGUI/world/effects/listeners/frenzy_listener.h
    sdlGUI/world/effects/listeners/health_listener.h
    sdlGUI/world/effects/listeners/soil_listener.h
    sdlGUI/world/effects/listeners/step_listener.h
    sdlGUI/world/effects/listeners/tool_listener.h
    sdlGUI/world/effects/listeners/trap_listener.h
    sdlGUI/world/effects/listeners/zone_listener.h

    sdlGUI/world/effects/triggers/trigger.h
    sdlGUI/world/effects/triggers/rising_edge.h
    sdlGUI/world/effects/triggers/animal_call_trigger.h
    sdlGUI/world/effects/triggers/attack_trigger.h
    sdlGUI/world/effects/triggers/chest_trigger.h
    sdlGUI/world/effects/triggers/crop_trigger.h
    sdlGUI/world/effects/triggers/frenzy_trigger.h
    sdlGUI/world/effects/triggers/health_trigger.h
    sdlGUI/world/effects/triggers/soil_trigger.h
    sdlGUI/world/effects/triggers/step_trigger.h
    sdlGUI/world/effects/triggers/tool_trigger.h
    sdlGUI/world/effects/triggers/trap_trigger.h
    sdlGUI/world/effects/triggers/zone_trigger.h

    sdlGUI/world/effects/sounds/ambience_music.h
    sdlGUI/world/effects/sounds/animal_call_sound.h
    sdlGUI/world/effects/sounds/chest_sound.h
    sdlGUI/world/effects/sounds/enemy_hurt_sound.h
    sdlGUI/world/effects/sounds/footstep_sound.h
    sdlGUI/world/effects/sounds/ore_hit_sound.h
    sdlGUI/world/effects/sounds/player_hurt_sound.h
    sdlGUI/world/effects/sounds/skull_fire_sound.h
    sdlGUI/world/effects/sounds/sword_swing_sound.h
    sdlGUI/world/effects/sounds/tilled_sound.h
    sdlGUI/world/effects/sounds/trap_sound.h
    sdlGUI/world/effects/sounds/vampire_frenzy_sound.h
    sdlGUI/world/effects/sounds/watered_sound.h

    sdlGUI/world/background/item_view.h
    sdlGUI/world/background/furniture_view.h
    sdlGUI/world/background/furniture_views.h
    sdlGUI/world/background/flat_rules.h
    sdlGUI/world/background/chest_view.h
    sdlGUI/world/background/tile_view.h
    sdlGUI/world/background/static_sprite_view.h
    sdlGUI/world/background/background.h
    sdlGUI/world/background/background_zone_view.h

    sdlGUI/world/player/player_view.h

    sdlGUI/world/interiors/interior_view.h
    sdlGUI/world/interiors/interiors_view.h

    sdlGUI/world/hud/ui_box.h
    sdlGUI/world/hud/hud_view.h
    sdlGUI/world/hud/dialog_view.h
    sdlGUI/world/hud/minimap_view.h
    sdlGUI/world/hud/chat_view.h
    sdlGUI/world/hud/slot_view.h
    sdlGUI/world/hud/hotbar_view.h
    sdlGUI/world/hud/chest_inventory_view.h
    sdlGUI/world/hud/bar_view.h
    sdlGUI/world/hud/night_sky_view.h
    sdlGUI/world/hud/game_completed_view.h
    sdlGUI/world/hud/dancing_junimo_view.h
    sdlGUI/world/hud/volume_view.h
    sdlGUI/world/hud/pixel_font.h
    sdlGUI/world/hud/chat_pixel_font.h
    sdlGUI/world/hud/info_view.h

    sdlGUI/world/mines/level_view.h
    sdlGUI/world/mines/mine_view.h
    sdlGUI/world/mines/ore_view.h
    sdlGUI/world/mines/enemy_view.h
    sdlGUI/world/mines/trap_view.h
    sdlGUI/world/mines/projectile_view.h

    sdlGUI/world/farm/farm_view.h
    sdlGUI/world/farm/crop_view.h
    sdlGUI/world/farm/animal_view.h

    sdlGUI/world/town/town_view.h
    )

add_subdirectory(qt)
target_include_directories(taller_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(taller_client PRIVATE ASSETS_DIR="${PROJECT_SOURCE_DIR}/common/assets" MAPS_DIR="${PROJECT_SOURCE_DIR}/maps")