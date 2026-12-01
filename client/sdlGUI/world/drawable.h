#pragma once
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <tuple>
#include <variant>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "entity_view.h"
#include "protocol_types.h"

struct Drawable {
    float depth;
    uint64_t tiebreak;
    EntityView* view;
};
