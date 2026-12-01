#include "persistence_serializer.h"

#include <stdexcept>
#include <utility>

#include "community_center/community_center_serializer.h"
#include "farm/farm_serializer.h"
#include "player/player_serializer.h"
#include "utils/serialization_utils.h"

#include "server_constants.h"

toml::table PersistenceSerializer::serialize(const GameIndexDTO& dto) {
    toml::table result;
    result.insert(server_constants::ID, dto.id);
    result.insert(server_constants::FARMNAME, dto.farmName);
    result.insert(server_constants::MAPPATH, dto.mapPath);
    result.insert(server_constants::USERS, SerializationUtils::strings(dto.users));
    result.insert(server_constants::ISMULTIPLAYER, dto.isMultiplayer);

    toml::table previews;
    for (const auto& [userName, player]: dto.playerPreviews) {
        previews.insert(userName, PlayerSerializer::indexPlayer(player));
    }
    result.insert(server_constants::PLAYERPREVIEWS, std::move(previews));
    return result;
}

toml::table PersistenceSerializer::serialize(const PersistenceDTO& dto) {
    toml::table result;
    result.insert(server_constants::ID, dto.id);
    result.insert(server_constants::FARMNAME, dto.farmName);
    result.insert(server_constants::MAPID, static_cast<int64_t>(dto.mapId));
    if (dto.worldSeed.has_value()) {
        result.insert(server_constants::WORLD_SEED, static_cast<int64_t>(*dto.worldSeed));
    }
    result.insert(server_constants::CURRENTDAY, static_cast<int64_t>(dto.currentDay));
    result.insert(server_constants::USERS, SerializationUtils::strings(dto.users));

    PlayerSerializer::serialize(result, dto);
    FarmSerializer::serialize(result, dto);
    result.insert(server_constants::COMMUNITYCENTERACTIONPROGRESS,
                  CommunityCenterSerializer::serialize(dto.communityCenterActionProgress));
    return result;
}
