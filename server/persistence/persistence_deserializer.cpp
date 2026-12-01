#include "persistence_deserializer.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "community_center/community_center_deserializer.h"
#include "farm/farm_deserializer.h"
#include "player/player_deserializer.h"
#include "utils/deserialization_utils.h"

#include "server_constants.h"

GameIndexDTO PersistenceDeserializer::deserializeIndex(const toml::table& table) {
    GameIndexDTO result;
    result.id = DeserializationUtils::string(table, server_constants::ID);
    result.farmName = DeserializationUtils::string(table, server_constants::FARMNAME);
    result.mapPath =
            table[server_constants::MAPPATH].value<std::string>().value_or(server_constants::EMPTY);
    result.users = DeserializationUtils::strings(
            DeserializationUtils::requiredArray(table, server_constants::USERS));
    result.isMultiplayer = DeserializationUtils::boolean(table, server_constants::ISMULTIPLAYER);
    const toml::table& previews =
            DeserializationUtils::requiredTable(table, server_constants::PLAYERPREVIEWS);
    for (const auto& [userName, node]: previews) {
        if (!node.is_table()) {
            throw std::runtime_error(server_constants::INVALID_PLAYER_PREVIEW_IN_PERSISTENCE_INDEX);
        }
        result.playerPreviews.emplace(std::string(userName.str()),
                                      PlayerDeserializer::indexPlayer(*node.as_table()));
    }
    const auto missing = std::find_if(
            result.users.begin(), result.users.end(), [&result](const std::string& userName) {
                return result.playerPreviews.find(userName) == result.playerPreviews.end();
            });
    if (missing != result.users.end()) {
        throw std::runtime_error(server_constants::MISSING_PLAYER_PREVIEW_IN_INDEX_FOR_PREFIX +
                                 *missing);
    }
    return result;
}

PersistenceDTO PersistenceDeserializer::deserializeGame(const toml::table& table) {
    PersistenceDTO result;
    result.id = DeserializationUtils::string(table, server_constants::ID);
    result.farmName = DeserializationUtils::string(table, server_constants::FARMNAME);
    result.mapId = static_cast<uint8_t>(
            DeserializationUtils::integer(table, server_constants::MAPID, 0, UINT8_MAX));
    if (table.contains(server_constants::WORLD_SEED)) {
        result.worldSeed = static_cast<uint32_t>(
                DeserializationUtils::integer(table, server_constants::WORLD_SEED, 0, UINT32_MAX));
    }
    result.currentDay = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::CURRENTDAY, 0, UINT32_MAX));
    result.users = DeserializationUtils::strings(
            DeserializationUtils::requiredArray(table, server_constants::USERS));
    PlayerDeserializer::deserialize(table, result);
    FarmDeserializer::deserialize(table, result);
    result.communityCenterActionProgress =
            CommunityCenterDeserializer::deserialize(DeserializationUtils::requiredTable(
                    table, server_constants::COMMUNITYCENTERACTIONPROGRESS));
    return result;
}
