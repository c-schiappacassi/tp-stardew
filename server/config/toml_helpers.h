#pragma once

#include <string>
#include <string_view>

#include <toml++/toml.hpp>

namespace toml_helpers {

[[noreturn]] void invalid(const std::string& field,
                          const std::string& reason);

const toml::table& tableAt(const toml::node* node,
                           std::string_view field);

}  // namespace toml_helpers
