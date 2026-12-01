#pragma once

#include <toml++/toml.h>

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <stdexcept>
#include "dtos/inventory_dtos.h"
#include "dtos/player_dtos.h"
#include "protocol_types.h"
#include "position.h"
#include "game_time.h"

class DeserializationUtils {
public:
    static const toml::table& requiredTable(const toml::table& table,
                                                          const char* key);
    static const toml::array& requiredArray(const toml::table& table,
                                                          const char* key);
    static int64_t integer(const toml::table& table, const std::string& key,
                                         int64_t min, int64_t max);
    static bool boolean(const toml::table& table, const std::string& key);
    static std::string string(const toml::table& table,
                                            const std::string& key);
    static uint32_t numericKey(const std::string& key);
    static std::map<uint32_t, uint64_t> uint64Map(const toml::table& table);
    static std::map<uint32_t, uint32_t> uint32Map(const toml::table& table);
    static std::map<uint32_t, bool> boolMap(const toml::table& table);
    static Position position(const toml::table& table);
    static Color color(const toml::table& table);
    static Stack stack(const toml::table& table);
    static std::vector<std::string> strings(const toml::array& array);
};
