#pragma once
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>
#include <tuple>

#include <SDL2pp/SDL2pp.hh>

#include "protocol_types.h"

#include "entity_view.h"

struct Drawable {
    float depth;
    uint64_t tiebreak;
    EntityView* view;
};
