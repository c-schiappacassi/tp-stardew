#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <toml++/toml.h>

#include "persistence_dto.h"
#include "persistence_index.h"

class PersistenceSerializer {
public:
    static toml::table serialize(const PersistenceDTO& dto);
    static toml::table serialize(const GameIndexDTO& dto);
};
