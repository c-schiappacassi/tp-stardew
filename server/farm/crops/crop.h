#pragma once

#include <chrono>
#include <optional>
#include <stdexcept>

#include "dtos/farm_dtos.h"
#include "entities/entity_id.h"
#include "farm/farm_product.h"
#include "farm/farm_types.h"

#include "crop_quality.h"
#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class Crop {
private:
    EntityId id;
    Position position;
    CropDefinition definition;
    CropQuality quality;
    std::chrono::milliseconds growthElapsed{0};
    std::chrono::milliseconds growthDuration;
    std::chrono::milliseconds remainingWaterTime{0};
    std::chrono::milliseconds remainingDryTolerance;
    bool harvested = false;
    bool regrowing = false;

    ItemId getProduct() const;
    void resetCycle();

public:
    Crop(EntityId id, const Position& position, const CropDefinition& definition,
         std::chrono::milliseconds dayLength, const CropQualityThresholds& thresholds);
    EntityId getId() const;
    const Position& getPosition() const;
    CropType getType() const;
    CropState getState() const;
    bool isReady() const;
    bool isHarvested() const;
    bool isRegrowing() const;
    bool isWatered() const;
    std::chrono::milliseconds getGrowthElapsed() const;
    void restoreProgress(std::chrono::milliseconds growth, std::chrono::milliseconds water,
                         bool wasHarvested, bool wasRegrowing = false);
    std::chrono::milliseconds getRemainingWaterTime() const;
    CropData getPublicData() const;
    void update(std::chrono::milliseconds elapsed);
    void finishDay();
    bool water();
    void growFully();
    std::optional<FarmProduct> getHarvest(double luck = 1.0) const;
    std::optional<FarmProduct> harvest(double luck = 1.0);
};
