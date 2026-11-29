#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <toml++/toml.h>

#include "persistence_dto.h"
#include "persistence_index.h"

class PersistenceDeserializer {
public:
    static PersistenceDTO deserializeGame(const toml::table& table);
    static GameIndexDTO deserializeIndex(const toml::table& table);
};
