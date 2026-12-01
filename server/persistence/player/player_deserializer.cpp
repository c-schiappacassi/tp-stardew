#include "player_deserializer.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "persistence/utils/deserialization_utils.h"

#include "server_constants.h"

PlayerDataLocal PlayerDeserializer::player(const toml::table& table) {
    PlayerDataLocal result;
    result.dir = Direction::Down;
    result.characterName = DeserializationUtils::string(table, server_constants::CHARACTERNAME);
    result.hairModel = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::HAIRMODEL, 0, UINT16_MAX));
    result.shirtModel = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::SHIRTMODEL, 0, UINT16_MAX));
    result.pantsModel = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::PANTSMODEL, 0, UINT16_MAX));
    result.hairColor = DeserializationUtils::color(
            DeserializationUtils::requiredTable(table, server_constants::HAIRCOLOR));
    result.pantsColor = DeserializationUtils::color(
            DeserializationUtils::requiredTable(table, server_constants::PANTSCOLOR));
    result.pos = DeserializationUtils::position(
            DeserializationUtils::requiredTable(table, server_constants::POS));
    result.currentZone = static_cast<Zone>(DeserializationUtils::integer(
            table, server_constants::CURRENTZONE, 0, static_cast<int64_t>(Zone::InsideHouse)));
    if (table.contains(server_constants::INTERIOR)) {
        const toml::table& location =
                DeserializationUtils::requiredTable(table, server_constants::INTERIOR);
        InteriorLocation interior;
        interior.interior_id = static_cast<InteriorId>(
                DeserializationUtils::integer(location, server_constants::INTERIORID, 0,
                                              static_cast<int64_t>(InteriorId::ComunityCenter)));
        interior.house_index = static_cast<uint8_t>(DeserializationUtils::integer(
                location, server_constants::HOUSEINDEX, 0, UINT8_MAX));
        result.interior = interior;
    }
    const toml::table& items = DeserializationUtils::requiredTable(table, server_constants::ITEMS);
    for (const auto& [key, node]: items) {
        if (!node.is_table())
            throw std::runtime_error(server_constants::INVALID_INVENTORY_STACK);
        uint32_t slot = DeserializationUtils::numericKey(std::string(key.str()));
        if (slot > UINT8_MAX)
            throw std::runtime_error(server_constants::INVENTORY_SLOT_OUT_OF_RANGE);
        result.items.emplace(static_cast<uint8_t>(slot),
                             DeserializationUtils::stack(*node.as_table()));
    }
    result.current_slot = server_constants::INITIAL_SLOT;
    result.cap_inventory = static_cast<uint8_t>(DeserializationUtils::integer(
            table, server_constants::INVENTORYCAPACITY, 1, UINT8_MAX));
    if (result.current_slot >= result.cap_inventory ||
        (!result.items.empty() && result.items.rbegin()->first >= result.cap_inventory)) {
        throw std::runtime_error(server_constants::INVENTORY_SLOT_EXCEEDS_SAVED_CAPACITY);
    }
    result.gold = static_cast<uint32_t>(
            DeserializationUtils::integer(table, server_constants::GOLD_2, 0, UINT32_MAX));
    result.health = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::HEALTH_2, 0, UINT16_MAX));
    result.maxHealth = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::MAXHEALTH, 0, UINT16_MAX));
    result.energy = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::ENERGY_2, 0, UINT16_MAX));
    result.maxEnergy = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::MAXENERGY, 0, UINT16_MAX));
    if (result.maxHealth == 0 || result.maxEnergy == 0 || result.health > result.maxHealth ||
        result.energy > result.maxEnergy)
        throw std::runtime_error(server_constants::INVALID_SAVED_PLAYER_STATS);
    const auto selected = result.items.find(result.current_slot);
    if (selected != result.items.end())
        result.heldItem = selected->second.item_id;
    return result;
}

GameIndexPlayerDTO PlayerDeserializer::indexPlayer(const toml::table& table) {
    GameIndexPlayerDTO result;
    if (table.contains(server_constants::INITIAL_PLAYER))
        result.initialPlayer = player(
                DeserializationUtils::requiredTable(table, server_constants::INITIAL_PLAYER));
    result.characterName = DeserializationUtils::string(table, server_constants::CHARACTERNAME);
    result.hairModel = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::HAIRMODEL, 0, UINT16_MAX));
    result.shirtModel = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::SHIRTMODEL, 0, UINT16_MAX));
    result.pantsModel = static_cast<uint16_t>(
            DeserializationUtils::integer(table, server_constants::PANTSMODEL, 0, UINT16_MAX));
    result.hairColor = DeserializationUtils::color(
            DeserializationUtils::requiredTable(table, server_constants::HAIRCOLOR));
    result.pantsColor = DeserializationUtils::color(
            DeserializationUtils::requiredTable(table, server_constants::PANTSCOLOR));
    return result;
}

void PlayerDeserializer::deserialize(const toml::table& table, PersistenceDTO& result) {
    const toml::table& players =
            DeserializationUtils::requiredTable(table, server_constants::PLAYERS);
    for (const auto& [username, data]: players) {
        if (!data.is_table())
            throw std::runtime_error(server_constants::INVALID_PLAYER_ENTRY);
        result.players.emplace(std::string(username.str()), player(*data.as_table()));
    }
}
