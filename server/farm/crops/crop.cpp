#include "crop.h"

#include <algorithm>
#include <limits>
#include <stdexcept>

#include "server_constants.h"

Crop::Crop(EntityId id, const Position& position, const CropDefinition& definition,
           std::chrono::milliseconds dayLength, const CropQualityThresholds& thresholds):
        id(id),
        position(position),
        definition(definition),
        quality(dayLength, definition.wateringInterval, thresholds),
        growthDuration(definition.growthTime),
        remainingDryTolerance(0) {
    const bool invalidTolerance =
            definition.toleratedMissedWaterings != 0 &&
            definition.wateringInterval.count() >
                    std::numeric_limits<int64_t>::max() / definition.toleratedMissedWaterings;
    if (id == 0 || position.getX() < 0 || position.getY() <= 0 ||
        definition.growthTime.count() <= 0 || definition.regrowthTime.count() < 0 ||
        invalidTolerance || definition.yield == 0) {
        throw std::invalid_argument(server_constants::INVALID_CROP_IDENTIFIER_POSITION_OR_TIMES);
    }
    remainingDryTolerance = definition.wateringInterval * definition.toleratedMissedWaterings;
    getProduct();
}

EntityId Crop::getId() const { return id; }
const Position& Crop::getPosition() const { return position; }
CropType Crop::getType() const { return definition.type; }
bool Crop::isReady() const { return !harvested && growthElapsed >= growthDuration; }
bool Crop::isHarvested() const { return harvested; }
bool Crop::isRegrowing() const { return regrowing; }
bool Crop::isWatered() const { return remainingWaterTime.count() > 0 && !isReady() && !harvested; }
std::chrono::milliseconds Crop::getGrowthElapsed() const { return growthElapsed; }
std::chrono::milliseconds Crop::getRemainingWaterTime() const { return remainingWaterTime; }

CropState Crop::getState() const {
    if (isReady()) {
        return CropState::Ready;
    }
    if (regrowing) {
        return CropState::Growing;
    }
    const double progress = static_cast<double>(growthElapsed.count()) / growthDuration.count();
    if (progress < 1.0 / 3.0) {
        return CropState::JustPlanted;
    } else if (progress < 2.0 / 3.0) {
        return CropState::Sprouting;
    } else {
        return CropState::Growing;
    }
}

CropData Crop::getPublicData() const {
    return CropData{id, position, getType(), getState(), isWatered()};
}

ItemId Crop::getProduct() const {
    const auto item = farm_products::cropItem(definition.type);
    if (!item)
        throw std::invalid_argument(server_constants::UNKNOWN_CROP_TYPE);
    return *item;
}

void Crop::update(std::chrono::milliseconds elapsed) {
    if (elapsed.count() < 0) {
        throw std::invalid_argument(server_constants::NEGATIVE_TIME);
    }
    if (harvested) {
        return;
    }
    while (elapsed.count() > 0) {
        if (isReady()) {
            quality.addHarvestDelay(elapsed);
            return;
        }
        const bool watered = remainingWaterTime.count() > 0;
        auto availableGrowthTime = remainingDryTolerance;
        if (watered) {
            availableGrowthTime = remainingWaterTime;
        }
        if (availableGrowthTime.count() == 0) {
            quality.addWateringDelay(elapsed);
            return;
        }
        const auto remainingGrowth = growthDuration - growthElapsed;
        const auto growthStep = std::min({elapsed, availableGrowthTime, remainingGrowth});
        if (watered) {
            remainingWaterTime -= growthStep;
        } else {
            remainingDryTolerance -= growthStep;
        }
        growthElapsed += growthStep;
        elapsed -= growthStep;
        if (watered && remainingWaterTime.count() == 0 && !isReady()) {
            quality.recordWaterRequest();
        }
    }
}

void Crop::finishDay() {
    if (isWatered())
        quality.recordWaterRequest();
    remainingWaterTime = std::chrono::milliseconds{0};
}

bool Crop::water() {
    if (harvested || isReady() || isWatered()) {
        return false;
    }
    remainingWaterTime = definition.wateringInterval;
    return true;
}

void Crop::growFully() {
    if (harvested)
        return;
    growthElapsed = growthDuration;
    remainingWaterTime = std::chrono::milliseconds{0};
    quality.reset();
}

std::optional<FarmProduct> Crop::getHarvest(double luck) const {
    const auto result = quality.evaluate(luck);
    if (!isReady()) {
        return std::nullopt;
    }
    return FarmProduct{getProduct(), definition.yield, result};
}

void Crop::resetCycle() {
    regrowing = true;
    growthElapsed = std::chrono::milliseconds{0};
    growthDuration = definition.regrowthTime;
    remainingWaterTime = std::chrono::milliseconds{0};
    remainingDryTolerance = definition.wateringInterval * definition.toleratedMissedWaterings;
    quality.reset();
}

std::optional<FarmProduct> Crop::harvest(double luck) {
    auto product = getHarvest(luck);
    if (product) {
        if (definition.regrowthTime.count() > 0) {
            resetCycle();
        } else {
            harvested = true;
        }
    }
    return product;
}

void Crop::restoreProgress(std::chrono::milliseconds growth, std::chrono::milliseconds water,
                           bool wasHarvested, bool wasRegrowing) {
    if (growth.count() < 0 || water.count() < 0 ||
        (wasRegrowing && definition.regrowthTime.count() == 0)) {
        throw std::invalid_argument(server_constants::INVALID_SAVED_CROP_PROGRESS);
    }
    regrowing = wasRegrowing;
    growthDuration = regrowing ? definition.regrowthTime : definition.growthTime;
    growthElapsed = std::min(growth, growthDuration);
    remainingWaterTime = std::min(water, definition.wateringInterval);
    harvested = wasHarvested;
}
