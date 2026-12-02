#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <toml++/toml.h>

#include "dtos/inventory_dtos.h"
#include "dtos/player_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class SerializationUtils {
public:
    static int64_t checkedInteger(uint64_t value);
    static toml::table uint64Map(const std::map<uint32_t, uint64_t>& values);
    static toml::table uint32Map(const std::map<uint32_t, uint32_t>& values);
    static toml::table boolMap(const std::map<uint32_t, bool>& values);
    static toml::table position(const Position& pos);
    static toml::table color(const Color& value);
    static toml::table stack(const Stack& value);
    static toml::array strings(const std::vector<std::string>& values);
};
