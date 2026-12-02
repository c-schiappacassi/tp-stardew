#include "player_vitals.h"

#include <algorithm>
#include <limits>
#include <stdexcept>

#include "dtos/player_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"
#include "server_constants.h"

namespace {
uint16_t improvedMaximum(uint16_t value, uint8_t percent) {
    const uint32_t improved = static_cast<uint32_t>(value) * (100 + percent) / 100;
    return static_cast<uint16_t>(
            std::min<uint32_t>(std::numeric_limits<uint16_t>::max(), improved));
}
}  // namespace

PlayerVitals::PlayerVitals(uint16_t maxHealth, uint16_t maxEnergy, const VitalsConfig& config):
        config(config),
        health(maxHealth),
        maxHealth(maxHealth),
        energy(maxEnergy),
        maxEnergy(maxEnergy) {
    config.validate();
    if (maxHealth == 0 || maxEnergy == 0) {
        throw std::invalid_argument(
                server_constants::MAXIMUM_HEALTH_AND_ENERGY_MUST_BE_GREATER_THAN_ZERO);
    }
}

uint16_t PlayerVitals::getHealth() const { return health; }

uint16_t PlayerVitals::getMaxHealth() const { return maxHealth; }

uint16_t PlayerVitals::getEnergy() const { return energy; }

uint16_t PlayerVitals::getMaxEnergy() const { return maxEnergy; }

bool PlayerVitals::hasResources() const { return health > 0 && energy > 0; }

bool PlayerVitals::hasLowHealth() const {
    return static_cast<uint32_t>(health) * 100 <=
           static_cast<uint32_t>(maxHealth) * config.lowHealthPercent;
}

int PlayerVitals::movementStep(int normalStep) const {
    if (normalStep <= 0)
        return 0;
    if (hasLowHealth() || static_cast<uint32_t>(energy) * 100 <=
                                  static_cast<uint32_t>(maxEnergy) * config.lowEnergyPercent) {
        return std::max(1, static_cast<int>(static_cast<int64_t>(normalStep) *
                                            config.tiredMovementPercent / 100));
    }
    return normalStep;
}

uint16_t PlayerVitals::swordDamage(uint16_t normalDamage) const {
    if (hasLowHealth() && normalDamage > 0)
        return static_cast<uint16_t>(std::max<uint32_t>(
                1, static_cast<uint32_t>(normalDamage) * config.lowHealthDamagePercent / 100));
    return normalDamage;
}

void PlayerVitals::consumeEnergy(uint16_t cost) {
    if (cost >= energy) {
        energy = 0;
    } else {
        energy -= cost;
    }
}

uint16_t PlayerVitals::receiveDamage(uint16_t damage, std::chrono::steady_clock::time_point now,
                                     std::chrono::milliseconds grace) {
    if (damage == 0 || now < nextDamageTime)
        return 0;
    const uint16_t applied = std::min(health, damage);
    health -= applied;
    nextDamageTime = now + grace;
    return applied;
}

void PlayerVitals::clearDamageGrace() { nextDamageTime = {}; }

void PlayerVitals::applyCombatBonus(uint8_t percent) {
    if (combatBonus)
        return;
    maxHealth = improvedMaximum(maxHealth, percent);
    maxEnergy = improvedMaximum(maxEnergy, percent);
    combatBonus = true;
}

void PlayerVitals::recover(bool rested) {
    if (rested) {
        health = maxHealth;
        energy = maxEnergy;
    } else {
        health = static_cast<uint16_t>(std::max<uint32_t>(
                1, static_cast<uint32_t>(maxHealth) * config.passoutRecoveryPercent / 100));
        energy = static_cast<uint16_t>(std::max<uint32_t>(
                1, static_cast<uint32_t>(maxEnergy) * config.passoutRecoveryPercent / 100));
    }
}

void PlayerVitals::set(uint16_t newHealth, uint16_t newEnergy) {
    health = newHealth;
    energy = newEnergy;
    maxHealth = std::max(maxHealth, health);
    maxEnergy = std::max(maxEnergy, energy);
}

void PlayerVitals::restoreData(const PlayerDataLocal& saved) {
    if (saved.maxHealth == 0 || saved.maxEnergy == 0 || saved.health > saved.maxHealth ||
        saved.energy > saved.maxEnergy) {
        throw std::invalid_argument(server_constants::INVALID_SAVED_PLAYER_STATS);
    }
    health = saved.health;
    maxHealth = saved.maxHealth;
    energy = saved.energy;
    maxEnergy = saved.maxEnergy;
}
