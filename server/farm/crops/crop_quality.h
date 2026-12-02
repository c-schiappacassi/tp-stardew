#pragma once

#include <chrono>
#include <cstdint>

#include "protocol_types.h"

struct CropQualityThresholds {
    uint8_t good{};
    uint8_t excellent{};
    uint8_t incredible{};
    uint8_t perfect{};
};

class CropQuality {
private:
    std::chrono::milliseconds dayLength;
    std::chrono::milliseconds wateringInterval;
    CropQualityThresholds thresholds;
    std::chrono::milliseconds wateringDelay{0};
    std::chrono::milliseconds harvestDelay{0};
    uint64_t waterRequests = 1;

    static void accumulate(std::chrono::milliseconds& total, std::chrono::milliseconds elapsed);

public:
    CropQuality(std::chrono::milliseconds dayLength, std::chrono::milliseconds wateringInterval,
                const CropQualityThresholds& thresholds);
    void addWateringDelay(std::chrono::milliseconds elapsed);
    void addHarvestDelay(std::chrono::milliseconds elapsed);
    void recordWaterRequest();
    void reset();
    Quality evaluate(double luck) const;
};
