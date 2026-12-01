#pragma once
#include <map>
#include <optional>
#include <string>

#include "player/player_view.h"
#include "sdlGUI/camera.h"
#include "sdlGUI/render_info.h"
#include "sdlGUI/state.h"
#include "sdlGUI/sync_views.h"

#include "drawable.h"
#include "lighting.h"
#include "map_view.h"


class WorldView {
private:
    std::string local_name;
    std::map<std::string, PlayerView> player_views;
    LightMap light_map;
    MapView map;

    void update_players_and_list(const std::map<std::string, PlayerData>& players_data);

    static bool same_zone(const PlayerData& a, const PlayerData& b);

public:
    explicit WorldView(const std::string& local_name, const ConstMapData& map_data,
                       AssetManager& assets, Audio& audio);

    std::optional<SDL2pp::Point> world_size() const;

    void update(const State& state);

    void draw(const RenderInfo& ctx);
};
