#pragma once

#include <toml++/toml.h>

#include "community_save_data.h"

class CommunityCenterDeserializer {
public:
    static CommunitySaveData deserialize(const toml::table& table);
};
