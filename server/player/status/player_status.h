#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <utility>

#include "dtos/community_dtos.h"
#include "dtos/player_dtos.h"
#include "dtos/response_dtos.h"
#include "player/ports/zone_data_source.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class DayCycle;
class PlayerRecord;
class PlayerRoster;
class PlayerSpawnSource;

class PlayerStatus {
private:
    const ZoneDataSource& zones;

    static void fillPublicData(ServerStatus& status, const PlayerRoster& players);
    void completeLocalData(ServerStatus& status, const PlayerRecord& record, bool includeBroken,
                           const DayCycle* day, bool multiplayer) const;

public:
    explicit PlayerStatus(const ZoneDataSource& zones);

    static ServerStatus registrationFailure(const std::string& message);
    static std::map<std::string, PlayerDataLocal> getPersistencePlayers(
            const PlayerRoster& players, const PlayerSpawnSource& spawns);
    ServerStatus buildForPlayer(const PlayerRoster& players, const PlayerRecord& record,
                                const DayCycle* day = nullptr) const;
    void publish(PlayerRoster& players, const ServerStatus& base,
                 const DayCycle* day = nullptr) const;
};
