#pragma once

#include "interior.h"

class InteriorTown final: public Interior {
public:
    InteriorTown(const InteriorLayout& layout, const CollisionBox& playerBox);
    std::optional<NpcData> nearbyMerchant(const PlayerSnapshot& player, Direction direction,
                                          uint16_t merchantRange) const;
};
