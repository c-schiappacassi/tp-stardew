#pragma once

#include <filesystem>

#include "config_types.h"

namespace gameplay_toml {
GameConfig readFile(const std::filesystem::path& path);
}
