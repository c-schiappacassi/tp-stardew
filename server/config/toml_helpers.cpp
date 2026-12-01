#include "config/toml_helpers.h"

#include "server_constants.h"

#include <stdexcept>

namespace toml_helpers {

[[noreturn]] void invalid(const std::string& field,
                          const std::string& reason) {
    throw std::invalid_argument(field + server_constants::COLON_SPACE + reason);
}

const toml::table& tableAt(const toml::node* node,
                           std::string_view field) {
    if (!node || !node->is_table()) {
        invalid(std::string(field), server_constants::EXPECTED_A_TABLE);
    }

    return *node->as_table();
}

}  // namespace toml_helpers
