#pragma once

#include <optional>

class RisingEdge {
    std::optional<bool> last;

public:
    bool update(bool now);
};
