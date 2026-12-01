#pragma once

#include <toml++/toml.h>

#include "persistence/persistence_dto.h"
#include "persistence/persistence_index.h"

class PlayerSerializer {
public:
    static toml::table indexPlayer(const GameIndexPlayerDTO& value);
    static void serialize(toml::table& result, const PersistenceDTO& dto);

private:
    static toml::table player(const PlayerDataLocal& value);
};
