#pragma once

#include <cstdint>

class AnimalMovementConfig {
public:
    int stepPerTick{};
    uint32_t decisionIntervalTicks{};
    uint16_t idleWeight{};
    uint16_t directionWeight{};

    void validate() const;
};
