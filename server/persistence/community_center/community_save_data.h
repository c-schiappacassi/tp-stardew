#pragma once

#include <cstdint>
#include <map>
#include <string>

using CommunitySaveData =
        std::map<std::string, std::map<std::string, std::map<std::string, uint32_t>>>;
