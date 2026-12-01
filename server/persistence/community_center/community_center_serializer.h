#pragma once

#include <toml++/toml.h>

#include "community_save_data.h"

class CommunityCenterSerializer {
public:
    static toml::table serialize(const CommunitySaveData& values);
};
