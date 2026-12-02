#include <stdexcept>

#include "player/player_types.h"

#include "server_constants.h"

void PlayerConfig::validate() const {
    const auto sword = tools.find(ItemId::Sword);
    if (!collision.isValid() || !hitbox.isValid() || swordDamage == 0 || swordRange == 0 ||
        passoutGoldPercent > 100 || dayDurationMs == 0 || sword == tools.end() ||
        sword->second.intervalMs == 0) {
        throw std::invalid_argument(server_constants::INVALID_PLAYER_CONFIGURATION);
    }
}
