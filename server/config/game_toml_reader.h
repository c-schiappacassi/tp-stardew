#pragma once

#include <string>

#include "config/config_types.h"

class GameTomlReader {
public:
    WorldData read(const std::string& path) const;
};
