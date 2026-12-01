#pragma once

#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "dtos/farm_dtos.h"
#include "dtos/player_dtos.h"
#include "dtos/response_dtos.h"
#include "dtos/zone_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class State {
private:
    std::map<std::string, PlayerData> players;
    std::vector<ChatMessageData> chat_session_history;
    PlayerDataLocal local;
    std::set<ItemId> ready_harvest;
    uint16_t local_time = game_time::START_MINUTES;
    std::unordered_map<CropType, ItemId> crop_to_item;
    bool day_confirmation = false;
    bool completed = false;
    uint8_t completed_bundles = 0;

    void refresh_alerts();

public:
    State();

    void update(const ServerStatus& s);

    const std::map<std::string, PlayerData>& get_players() const;
    const PlayerDataLocal& get_local() const;
    const ZoneData& get_local_zone() const;
    const uint16_t& get_local_time() const;
    const PlayerData* find_player(const std::string& name) const;
    bool day_confirmation_required() const;
    bool game_completed() const;
    uint8_t get_completed_bundles() const;
    const std::vector<ChatMessageData>& get_chat_history() const;
    const std::set<ItemId>& get_alerts() const;
};
