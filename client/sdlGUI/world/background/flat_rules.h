#pragma once

#include "protocol_types.h"

#include "position.h"
#include "game_time.h"

namespace flat_rules {
    inline constexpr bool is_flat(FurnitureId id) {
        return id == FurnitureId::Bed || id == FurnitureId::BeigeRug || id == FurnitureId::BlueRug;
    }

    inline constexpr bool is_flat(PortalId id) {
        return id == PortalId::ToNextLevel;
    }
}