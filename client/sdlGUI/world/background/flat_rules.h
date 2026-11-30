#pragma once

#include "protocol_types.h"
#include "dtos.h"

namespace flat_rules {
    inline constexpr bool is_flat(FurnitureId id) {
        return id == FurnitureId::Bed || id == FurnitureId::BeigeRug || id == FurnitureId::BlueRug;
    }

    inline constexpr bool is_flat(PortalId id) {
        return id == PortalId::ToNextLevel;
    }
}