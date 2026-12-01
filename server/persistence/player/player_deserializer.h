#pragma once

#include <toml++/toml.h>

#include "persistence/persistence_dto.h"
#include "persistence/persistence_index.h"

class PlayerDeserializer {
public:
    static GameIndexPlayerDTO indexPlayer(const toml::table& table);
    static void deserialize(const toml::table& table, PersistenceDTO& result);

private:
    static PlayerDataLocal player(const toml::table& table);
};
