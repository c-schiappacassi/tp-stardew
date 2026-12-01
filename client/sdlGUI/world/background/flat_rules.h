#pragma once

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

namespace flat_rules {
inline constexpr bool is_flat(FurnitureId id) {
    return id == FurnitureId::Bed || id == FurnitureId::BeigeRug || id == FurnitureId::BlueRug;
}

inline constexpr bool is_flat(PortalId id) { return id == PortalId::ToNextLevel; }
}  // namespace flat_rules
