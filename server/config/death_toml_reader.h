#pragma once

#include "config/config_types.h"

#include <toml++/toml.hpp>

class DeathTomlReader {
public:
    DeathConfig read(const toml::table& root) const;
};
