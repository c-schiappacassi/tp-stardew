#pragma once

#include "interior.h"

class InteriorTown final: public Interior {
public:
    explicit InteriorTown(const InteriorLayout& layout);
    std::optional<NpcData> nearbyMerchant(const PlayerSnapshot& player, Direction direction) const;
};
