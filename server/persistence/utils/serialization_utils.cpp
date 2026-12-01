#include "serialization_utils.h"

#include <algorithm>
#include <limits>
#include <stdexcept>

#include "server_constants.h"

int64_t SerializationUtils::checkedInteger(uint64_t value) {
    if (value > static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
        throw std::overflow_error(
                server_constants::TOML_CANNOT_REPRESENT_AN_UNSIGNED_INTEGER_ABOVE_INT64_MAX);
    }
    return static_cast<int64_t>(value);
}

toml::table SerializationUtils::uint64Map(const std::map<uint32_t, uint64_t>& values) {
    toml::table result;
    for (const auto& [id, value]: values) {
        result.insert(std::to_string(id), checkedInteger(value));
    }
    return result;
}

toml::table SerializationUtils::uint32Map(const std::map<uint32_t, uint32_t>& values) {
    toml::table result;
    for (const auto& [id, value]: values) {
        result.insert(std::to_string(id), static_cast<int64_t>(value));
    }
    return result;
}

toml::table SerializationUtils::boolMap(const std::map<uint32_t, bool>& values) {
    toml::table result;
    for (const auto& [id, value]: values) {
        result.insert(std::to_string(id), value);
    }
    return result;
}

toml::table SerializationUtils::position(const Position& pos) {
    return toml::table{{server_constants::X, pos.getX()}, {server_constants::Y, pos.getY()}};
}

toml::table SerializationUtils::color(const Color& value) {
    return toml::table{{server_constants::R, static_cast<int64_t>(value.r)},
                       {server_constants::G, static_cast<int64_t>(value.g)},
                       {server_constants::B, static_cast<int64_t>(value.b)}};
}

toml::table SerializationUtils::stack(const Stack& value) {
    return toml::table{{server_constants::ITEMID, static_cast<int64_t>(value.item_id)},
                       {server_constants::QUANTITY, static_cast<int64_t>(value.quantity)},
                       {server_constants::QUALITY, static_cast<int64_t>(value.qual)}};
}

toml::array SerializationUtils::strings(const std::vector<std::string>& values) {
    toml::array result;
    std::for_each(values.begin(), values.end(),
                  [&result](const std::string& value) { result.push_back(value); });
    return result;
}
