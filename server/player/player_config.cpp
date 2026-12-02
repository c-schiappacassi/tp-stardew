#include <algorithm>
#include <stdexcept>

#include "player/player_types.h"

#include "server_constants.h"

void VitalsConfig::validate() const {
    if (lowHealthPercent > 100 || lowEnergyPercent > 100 || tiredMovementPercent > 100 ||
        lowHealthDamagePercent > 100 || passoutRecoveryPercent > 100) {
        throw std::invalid_argument(server_constants::INVALID_PLAYER_CONFIGURATION);
    }
}

void PlayerRules::validate() const {
    if (!collision.isValid() || !hitbox.isValid() || swordDamage == 0 || swordRange == 0 ||
        miningPower == 0 || lowHealthMiningPower == 0 || passoutGoldPercent > 100 ||
        !tools.contains(ItemId::Sword) ||
        std::any_of(tools.begin(), tools.end(),
                    [](const auto& entry) { return entry.second.intervalMs == 0; })) {
        throw std::invalid_argument(server_constants::INVALID_PLAYER_CONFIGURATION);
    }
}
