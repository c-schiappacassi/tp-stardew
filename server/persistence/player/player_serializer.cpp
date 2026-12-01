#include "player_serializer.h"

#include <stdexcept>
#include <utility>

#include "persistence/utils/serialization_utils.h"

#include "server_constants.h"

toml::table PlayerSerializer::player(const PlayerDataLocal& value) {
    toml::table result;
    result.insert(server_constants::CHARACTERNAME, value.characterName);
    result.insert(server_constants::HAIRMODEL, static_cast<int64_t>(value.hairModel));
    result.insert(server_constants::SHIRTMODEL, static_cast<int64_t>(value.shirtModel));
    result.insert(server_constants::PANTSMODEL, static_cast<int64_t>(value.pantsModel));
    result.insert(server_constants::HAIRCOLOR, SerializationUtils::color(value.hairColor));
    result.insert(server_constants::PANTSCOLOR, SerializationUtils::color(value.pantsColor));
    result.insert(server_constants::POS, SerializationUtils::position(value.pos));
    result.insert(server_constants::CURRENTZONE, static_cast<int64_t>(value.currentZone));
    if (value.interior) {
        result.insert(server_constants::INTERIOR,
                      toml::table{{server_constants::INTERIORID,
                                   static_cast<int64_t>(value.interior->interior_id)},
                                  {server_constants::HOUSEINDEX,
                                   static_cast<int64_t>(value.interior->house_index)}});
    }
    toml::table items;
    for (const auto& [slot, item]: value.items) {
        items.insert(std::to_string(slot), SerializationUtils::stack(item));
    }
    result.insert(server_constants::ITEMS, std::move(items));
    result.insert(server_constants::INVENTORYCAPACITY, static_cast<int64_t>(value.cap_inventory));
    result.insert(server_constants::GOLD_2, static_cast<int64_t>(value.gold));
    result.insert(server_constants::HEALTH_2, static_cast<int64_t>(value.health));
    result.insert(server_constants::MAXHEALTH, static_cast<int64_t>(value.maxHealth));
    result.insert(server_constants::ENERGY_2, static_cast<int64_t>(value.energy));
    result.insert(server_constants::MAXENERGY, static_cast<int64_t>(value.maxEnergy));
    return result;
}

toml::table PlayerSerializer::indexPlayer(const GameIndexPlayerDTO& value) {
    toml::table result;
    if (value.initialPlayer)
        result.insert(server_constants::INITIAL_PLAYER, player(*value.initialPlayer));
    result.insert(server_constants::CHARACTERNAME, value.characterName);
    result.insert(server_constants::HAIRMODEL, static_cast<int64_t>(value.hairModel));
    result.insert(server_constants::SHIRTMODEL, static_cast<int64_t>(value.shirtModel));
    result.insert(server_constants::PANTSMODEL, static_cast<int64_t>(value.pantsModel));
    result.insert(server_constants::HAIRCOLOR, SerializationUtils::color(value.hairColor));
    result.insert(server_constants::PANTSCOLOR, SerializationUtils::color(value.pantsColor));
    return result;
}

void PlayerSerializer::serialize(toml::table& result, const PersistenceDTO& dto) {
    toml::table players;
    for (const auto& [username, data]: dto.players) {
        players.insert(username, player(data));
    }
    result.insert(server_constants::PLAYERS, std::move(players));
}
