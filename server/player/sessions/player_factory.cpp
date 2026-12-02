#include "player_factory.h"

#include <random>
#include <stdexcept>

#include "entities/entity_dimensions.h"

#include "constants.h"
#include "server_constants.h"

PlayerFactory::PlayerFactory(const PlayerStartingConfig& starting, const PlayerRules& rules,
                             const VitalsConfig& vitals):
        starting(starting), rules(rules), vitals(vitals) {
    if (starting.initialHealth == 0 || starting.initialEnergy == 0 ||
        starting.startingGoldMin > starting.startingGoldMax)
        throw std::invalid_argument(server_constants::INVALID_PLAYER_CONFIGURATION);
}

Player PlayerFactory::create(const PlayerData& appearance) const {
    PlayerData spawn = appearance;

    const int tileSize = entity_dimensions::TILE_SIZE;
    spawn.pos = Position{3 * tileSize + tileSize / 2, 4 * tileSize};
    spawn.currentZone = Zone::Farm;
    spawn.dungeonLevel = 0;

    std::mt19937 generator{std::random_device()()};
    std::uniform_int_distribution<uint32_t> goldDistribution(starting.startingGoldMin,
                                                             starting.startingGoldMax);

    Player player(spawn, PLAYER_INVENTORY_CAPACITY, starting.initialHealth, starting.initialEnergy,
                  goldDistribution(generator), rules, vitals);

    for (const auto& stack: starting.startingItems) {
        if (!player.addItem(stack))
            throw std::invalid_argument("Starting items exceed the player inventory capacity");
    }

    return player;
}

Player PlayerFactory::restore(const PlayerDataLocal& saved) const {
    Player player(saved, PLAYER_INVENTORY_CAPACITY, starting.initialHealth, starting.initialEnergy,
                  0, rules, vitals);
    player.restoreData(saved);
    return player;
}
