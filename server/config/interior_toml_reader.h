#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include <toml++/toml.hpp>

#include "world/world_types.h"

class CollisionBox;

class InteriorTomlReader {
private:
    static const toml::array& arrayAt(const toml::node* node, std::string_view field);
    static const toml::array& tupleAt(const toml::node* node, std::size_t size,
                                      std::string_view field);
    static int numberAt(const toml::node* node, int maximum, const std::string& field);
    static Position baseAt(const toml::array& tuple, const ZoneMap& terrain, int width, int height,
                           const std::string& field);
    static Position positionAt(const toml::node* node, const ZoneMap& terrain, int width,
                               int height, const std::string& field);
    static InteriorTemplate readTemplate(const toml::table& table, InteriorId id,
                                         const std::string& field, const CollisionBox& playerBox,
                                         uint16_t bedRange);

public:
    static InteriorTemplates readFile(const std::string& path, const CollisionBox& playerBox,
                                      uint16_t bedRange);
    static InteriorTemplates read(const toml::table& root, const CollisionBox& playerBox,
                                  uint16_t bedRange);
};
