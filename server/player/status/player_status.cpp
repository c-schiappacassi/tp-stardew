#include "player_status.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "player/sessions/player_roster.h"
#include "player/time/day_cycle.h"

#include "server_constants.h"

PlayerStatus::PlayerStatus(const ZoneDataSource& zones): zones(zones) {}

ServerStatus PlayerStatus::registrationFailure(const std::string& message) {
    ServerStatus status;
    status.status = StatusCode::Error;
    status.errorMsg = message;
    return status;
}

std::map<std::string, PlayerDataLocal> PlayerStatus::getPersistencePlayers(
        const PlayerRoster& players, const PlayerSpawnSource& spawns) {
    std::map<std::string, PlayerDataLocal> result;
    for (const auto& [id, record]: players) {
        auto data = record.getPlayer().getLocalData();
        if (data.currentZone == Zone::Dungeon) {
            const auto spawn = spawns.spawnFor(record.getPlayer().snapshot());
            if (!spawn || spawn->zone == Zone::Dungeon)
                throw std::runtime_error(
                        server_constants::NO_POSITION_IS_AVAILABLE_TO_RESUME_THE_GAME);
            data.currentZone = spawn->zone;
            data.pos = spawn->position;
            data.dungeonLevel = spawn->level;
            data.interior = spawn->interior;
        }
        result.emplace(record.getName(), std::move(data));
    }
    return result;
}

ServerStatus PlayerStatus::buildForPlayer(const PlayerRoster& players, const PlayerRecord& record,
                                          const DayCycle* day) const {
    ServerStatus status{};
    status.status = StatusCode::Ok;

    fillPublicData(status, players);
    completeLocalData(status, record, false, day, players.size() > 1);

    return status;
}

void PlayerStatus::publish(PlayerRoster& players, const ServerStatus& base,
                           const DayCycle* day) const {
    ServerStatus shared = base;
    fillPublicData(shared, players);
    for (auto& [id, record]: players) {
        if (!record.isConnected()) {
            continue;
        }
        ServerStatus status = shared;
        completeLocalData(status, record, true, day, players.size() > 1);

        record.publishStatus(status);
    }
}

void PlayerStatus::fillPublicData(ServerStatus& status, const PlayerRoster& players) const {
    status.players.clear();
    for (const auto& [id, record]: players) {
        if (!record.isConnected()) {
            continue;
        }

        status.players.emplace(record.getName(), record.getPlayer().getPublicData());
    }
}

void PlayerStatus::completeLocalData(ServerStatus& status, const PlayerRecord& record,
                                     bool includeBroken, const DayCycle* day,
                                     bool multiplayer) const {
    status.playerId = record.getId();
    status.localPlayer = record.getPlayer().getLocalData();
    zones.completeZoneData(record.getPlayer().snapshot(), status.localPlayer, includeBroken);
    const auto community = record.getCommunityData();
    status.completedBundles = static_cast<uint8_t>(
            std::count_if(community.bundles.begin(), community.bundles.end(),
                          [](const CommunityBundleData& bundle) { return bundle.completed; }));
    status.gameCompleted = status.gameCompleted || community.completed;
    status.dayConfirmationRequired =
            !status.gameCompleted && day &&
            day->requiresConfirmation(record.getId(), record.getPlayer(), multiplayer);
    if (status.gameCompleted)
        status.dayEnded = false;
    if (day)
        status.timeOfDayMinutes = day->timeOfDayMinutes();
}
