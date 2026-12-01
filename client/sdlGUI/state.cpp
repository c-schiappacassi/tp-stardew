#include "state.h"

#include <variant>

State::State() {
    // todo esto es para los alerts, abril dijo que en realidad se hace con el concepto de
    // "Subscriber", pero que acá es overkill
    crop_to_item.emplace(CropType::Potato, ItemId::Potato);
    crop_to_item.emplace(CropType::Pumpkin, ItemId::Pumpkin);
    crop_to_item.emplace(CropType::Scallion, ItemId::Scallion);
    crop_to_item.emplace(CropType::Strawberry, ItemId::Strawberry);
}

void State::refresh_alerts() {
    ready_harvest.clear();
    const auto* farm = std::get_if<FarmData>(&local.zoneData);
    if (!farm) {
        return;
    }
    for (const CropData& crop: farm->crops) {
        if (crop.state != CropState::Ready) {
            continue;
        }
        if (const auto it = crop_to_item.find(crop.type); it != crop_to_item.end()) {
            ready_harvest.insert(it->second);
        }
    }
}

void State::update(const ServerStatus& s) {
    players = s.players;
    local = s.localPlayer;
    day_confirmation = s.dayConfirmationRequired;
    completed = completed || s.gameCompleted;
    local_time = s.timeOfDayMinutes;
    completed_bundles = s.completedBundles;
    chat_session_history.insert(chat_session_history.end(), s.localPlayer.newMessages.begin(),
                                s.localPlayer.newMessages.end());
    refresh_alerts();
}

const std::map<std::string, PlayerData>& State::get_players() const { return players; }

const PlayerDataLocal& State::get_local() const { return local; }

const ZoneData& State::get_local_zone() const { return local.zoneData; }

const uint16_t& State::get_local_time() const { return local_time; }

const PlayerData* State::find_player(const std::string& name) const {
    auto it = players.find(name);
    return it == players.end() ? nullptr : &it->second;
}

bool State::day_confirmation_required() const { return day_confirmation; }

bool State::game_completed() const { return completed; }

uint8_t State::get_completed_bundles() const { return completed_bundles; }

const std::vector<ChatMessageData>& State::get_chat_history() const { return chat_session_history; }

const std::set<ItemId>& State::get_alerts() const { return ready_harvest; }
