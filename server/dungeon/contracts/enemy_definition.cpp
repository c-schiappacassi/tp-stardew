#include <array>
#include <limits>
#include <stdexcept>
#include <string>

#include "dungeon/dungeon_types.h"

#include "server_constants.h"

std::span<const std::pair<EnemyType, std::string_view>> dungeon_enemies::types() {
    static constexpr std::array<std::pair<EnemyType, std::string_view>, 5> names{{
            {EnemyType::Skeleton, server_constants::SKELETON},
            {EnemyType::Orc, server_constants::ORC},
            {EnemyType::VampireMale, server_constants::VAMPIRE_MALE},
            {EnemyType::VampireFemale, server_constants::VAMPIRE_FEMALE},
            {EnemyType::Skull, server_constants::SKULL},
    }};
    return names;
}

void EnemyConfig::validate() const {
    for (const auto& [type, name]: dungeon_enemies::types()) {
        const auto it = spawn.definitions.find(type);
        if (it == spawn.definitions.end() || it->second.health == 0 || it->second.damage == 0 ||
            it->second.attackMs == 0 || it->second.attackAnimationMs == 0 ||
            it->second.range == 0 || (type != EnemyType::Skull && it->second.speed == 0)) {
            throw std::invalid_argument(server_constants::INVALID_ENEMY_DEFINITION);
        }
    }
    const auto& vampire = spawn.definitions.at(EnemyType::VampireMale);
    const auto frenzySpeed = spawn.definitions.at(EnemyType::VampireFemale).frenzySpeedPercent;
    if (vampire.frenzyDamagePercent == 0 || frenzySpeed == 0 ||
        frenzySpeed > MAX_VAMPIRE_FRENZY_SPEED_PERCENT) {
        throw std::invalid_argument(server_constants::INVALID_ENEMY_DEFINITION);
    }
    if (dungeon_enemies::scaledDamage(vampire.damage, vampire.frenzyDamagePercent) >
        std::numeric_limits<uint16_t>::max()) {
        throw std::invalid_argument("dungeon.enemies.vampire_frenzy_damage_percent produces damage "
                                    "outside the supported range");
    }
    const auto skullDamage = spawn.definitions.at(EnemyType::Skull).damage;
    const auto greenFlameDamage =
            dungeon_enemies::scaledDamage(skullDamage, greenFlameDamagePercent);
    if (!spawn.collision.isValid() || !traps.spikeCollision.isValid() ||
        !traps.wallFlameCollision.isValid() || maxProjectilesPerRoom > MAX_PROJECTILES_PER_ROOM ||
        death.skeletonReviveMs == 0 || vampireReviveMs == 0 || flameSpeed < MIN_FLAME_SPEED ||
        flameLifetimeMs == 0 || traps.inactiveMs == 0 || traps.warningMs == 0 ||
        traps.activeMs == 0 || traps.hitMs == 0 || traps.damage == 0 || traps.wallFlameRange == 0 ||
        greenFlameChance > 100 || greenFlameSpeedPercent == 0 || greenFlameSpeedPercent > 100 ||
        greenFlameDamagePercent == 0 || greenFlameDamage > std::numeric_limits<uint16_t>::max() ||
        static_cast<unsigned>(traps.spikesPerRoom) + traps.wallFlamesPerRoom > MAX_TRAPS_PER_ROOM) {
        throw std::invalid_argument(server_constants::INVALID_COMBAT_CONFIGURATION);
    }
    if (orcSilverChance > 100 || orcSilverQuantity == 0 || miningAmbushChance > 100 ||
        goldChance > 100 || goldMin > goldMax || spawn.maxEnemiesPerRoom == 0 ||
        spawn.maxEnemiesPerRoom > MAX_ENEMIES_PER_ROOM ||
        spawn.skeletonsPerRoom > spawn.maxEnemiesPerRoom || spawn.orcGroupMin == 0 ||
        spawn.orcGroupMin > spawn.orcGroupMax || orcAmbushMin == 0 ||
        orcAmbushMin > spawn.orcGroupMax || spawn.orcGroupMax > spawn.maxEnemiesPerRoom) {
        throw std::invalid_argument(server_constants::INVALID_COMBAT_CONFIGURATION);
    }
    for (uint8_t room = 1; room <= DUNGEON_ROOM_COUNT; ++room) {
        const int orcs =
                spawn.orcGroupEvery && room % spawn.orcGroupEvery == 0 ? spawn.orcGroupMax : 0;
        const int vampires = spawn.vampirePairEvery && room % spawn.vampirePairEvery == 0 ? 2 : 0;
        const int skulls = spawn.skullEvery && room % spawn.skullEvery == 0 ? 1 : 0;
        if (spawn.skeletonsPerRoom + orcs + vampires + skulls > spawn.maxEnemiesPerRoom)
            throw std::invalid_argument("The enemy count for floor " + std::to_string(room) +
                                        " exceeds dungeon.enemies.spawn.max_per_room");
    }
}
