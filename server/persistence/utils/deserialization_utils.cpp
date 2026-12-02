#include "deserialization_utils.h"

#include <algorithm>
#include <limits>
#include <stdexcept>

#include "server_constants.h"

const toml::table& DeserializationUtils::requiredTable(const toml::table& table, const char* key) {
    const toml::table* result = table[key].as_table();
    if (!result) {
        throw std::runtime_error(
                std::string(server_constants::MISSING_OR_INVALID_TOML_TABLE_PREFIX) + key);
    }
    return *result;
}

const toml::array& DeserializationUtils::requiredArray(const toml::table& table, const char* key) {
    const toml::array* result = table[key].as_array();
    if (!result) {
        throw std::runtime_error(
                std::string(server_constants::MISSING_OR_INVALID_TOML_ARRAY_PREFIX) + key);
    }
    return *result;
}

int64_t DeserializationUtils::integer(const toml::table& table, const std::string& key, int64_t min,
                                      int64_t max) {
    auto value = table[key].value<int64_t>();
    if (!value || *value < min || *value > max) {
        throw std::runtime_error(server_constants::MISSING_OR_OUT_OF_RANGE_TOML_INTEGER_PREFIX +
                                 key);
    }
    return *value;
}

bool DeserializationUtils::boolean(const toml::table& table, const std::string& key) {
    auto value = table[key].value<bool>();
    if (!value) {
        throw std::runtime_error(server_constants::MISSING_OR_INVALID_TOML_BOOLEAN_PREFIX + key);
    }
    return *value;
}

std::string DeserializationUtils::string(const toml::table& table, const std::string& key) {
    auto value = table[key].value<std::string>();
    if (!value) {
        throw std::runtime_error(server_constants::MISSING_OR_INVALID_TOML_STRING_PREFIX + key);
    }
    return *value;
}

uint32_t DeserializationUtils::numericKey(const std::string& key) {
    if (key.empty()) {
        throw std::runtime_error(server_constants::EMPTY_NUMERIC_TOML_KEY);
    }
    if (std::any_of(key.begin(), key.end(),
                    [](char digit) { return digit < '0' || digit > '9'; })) {
        throw std::runtime_error(server_constants::INVALID_NUMERIC_TOML_KEY_PREFIX + key);
    }
    try {
        size_t length = 0;
        uint64_t value = std::stoull(key, &length);
        if (length != key.size() || value > std::numeric_limits<uint32_t>::max()) {
            throw std::runtime_error(server_constants::OUT_OF_RANGE_NUMERIC_TOML_KEY_PREFIX + key);
        }
        return static_cast<uint32_t>(value);
    } catch (const std::out_of_range&) {
        throw std::runtime_error(server_constants::OUT_OF_RANGE_NUMERIC_TOML_KEY_PREFIX + key);
    }
}

std::map<uint32_t, uint64_t> DeserializationUtils::uint64Map(const toml::table& table) {
    std::map<uint32_t, uint64_t> result;
    for (const auto& [key, node]: table) {
        std::string name(key.str());
        result.emplace(numericKey(name),
                       static_cast<uint64_t>(
                               integer(table, name, 0, std::numeric_limits<int64_t>::max())));
    }
    return result;
}

std::map<uint32_t, uint32_t> DeserializationUtils::uint32Map(const toml::table& table) {
    std::map<uint32_t, uint32_t> result;
    for (const auto& [key, node]: table) {
        std::string name(key.str());
        result.emplace(numericKey(name),
                       static_cast<uint32_t>(
                               integer(table, name, 0, std::numeric_limits<uint32_t>::max())));
    }
    return result;
}

std::map<uint32_t, bool> DeserializationUtils::boolMap(const toml::table& table) {
    std::map<uint32_t, bool> result;
    for (const auto& [key, node]: table) {
        std::string name(key.str());
        result.emplace(numericKey(name), boolean(table, name));
    }
    return result;
}

Position DeserializationUtils::position(const toml::table& table) {
    return Position(
            static_cast<int>(integer(table, server_constants::X, std::numeric_limits<int>::min(),
                                     std::numeric_limits<int>::max())),
            static_cast<int>(integer(table, server_constants::Y, std::numeric_limits<int>::min(),
                                     std::numeric_limits<int>::max())));
}

Color DeserializationUtils::color(const toml::table& table) {
    Color result;
    result.r = static_cast<uint8_t>(integer(table, server_constants::R, 0, UINT8_MAX));
    result.g = static_cast<uint8_t>(integer(table, server_constants::G, 0, UINT8_MAX));
    result.b = static_cast<uint8_t>(integer(table, server_constants::B, 0, UINT8_MAX));
    return result;
}

Stack DeserializationUtils::stack(const toml::table& table) {
    Stack result;
    result.item_id = static_cast<ItemId>(integer(table, server_constants::ITEMID, 0, UINT16_MAX));
    result.quantity =
            static_cast<uint16_t>(integer(table, server_constants::QUANTITY, 0, UINT16_MAX));
    result.qual = static_cast<Quality>(integer(table, server_constants::QUALITY, 0, UINT8_MAX));
    return result;
}

std::vector<std::string> DeserializationUtils::strings(const toml::array& array) {
    std::vector<std::string> result;
    for (const auto& node: array) {
        auto value = node.value<std::string>();
        if (!value) {
            throw std::runtime_error(server_constants::EXPECTED_A_STRING_IN_TOML_ARRAY);
        }
        result.push_back(*value);
    }
    return result;
}
