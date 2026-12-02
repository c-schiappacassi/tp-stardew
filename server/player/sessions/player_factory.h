#pragma once

#include "player/player.h"
#include "player/player_types.h"

class PlayerFactory {
private:
    PlayerStartingConfig starting;
    PlayerRules rules;
    VitalsConfig vitals;

public:
    PlayerFactory(const PlayerStartingConfig& starting, const PlayerRules& rules,
                  const VitalsConfig& vitals);
    Player create(const PlayerData& appearance) const;
    Player restore(const PlayerDataLocal& saved) const;
};
