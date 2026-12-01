#include "world_persistence.h"

#include <algorithm>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <utility>

#include "farm/farm_manager.h"
#include "persistence/persistence_dto.h"
#include "world/interiors/interior_rooms.h"

#include "server_constants.h"

namespace {
template <typename Container>
uint32_t maxEntityId(const Container& items, uint32_t current) {
    return std::accumulate(items.begin(), items.end(), current,
                           [](uint32_t acc, const auto& item) { return std::max(acc, item.id); });
}
}  // namespace

WorldPersistence::WorldPersistence(FarmManager& farm, InteriorRooms& interiors,
                                   EntityIdGenerator& ids):
        farm(farm), interiors(interiors), entityIds(ids) {}

void WorldPersistence::restoreFarm(const PersistenceDTO& saved) {
    farm.restoreData(FarmRestoreData{
            saved.farm, saved.cropGrowthProgress, saved.cropWaterRemainingTime,
            saved.harvestedCrops, saved.regrowingCrops, saved.animalProductionProgress,
            saved.animalAvailableProducts, saved.emptySoilElapsed, saved.chestInventories});
    uint32_t maximum = 0;
    maximum = maxEntityId(saved.farm.crops, maximum);
    maximum = maxEntityId(saved.farm.animals, maximum);
    maximum = maxEntityId(saved.farm.furniture, maximum);
    maximum = maxEntityId(saved.farm.loot, maximum);
    interiors.restoreStorage(saved.interiors, saved.chestInventories);
    for (const auto& room: saved.interiors) {
        maximum = maxEntityId(room.furniture, maximum);
        maximum = maxEntityId(room.loot, maximum);
    }
    if (maximum == UINT32_MAX)
        throw std::runtime_error(server_constants::SAVED_ENTITY_ID_EXHAUSTED);
    entityIds.ensureNextId(maximum + 1);
}

void WorldPersistence::saveFarmAndStorage(PersistenceDTO& saved) const {
    auto farmData = farm.getPersistenceData();
    saved.farm = std::move(farmData.farm);
    saved.cropGrowthProgress = std::move(farmData.cropGrowthProgress);
    saved.cropWaterRemainingTime = std::move(farmData.cropWaterRemainingTime);
    saved.harvestedCrops = std::move(farmData.harvestedCrops);
    saved.regrowingCrops = std::move(farmData.regrowingCrops);
    saved.animalProductionProgress = std::move(farmData.animalProductionProgress);
    saved.animalAvailableProducts = std::move(farmData.animalAvailableProducts);
    saved.emptySoilElapsed = std::move(farmData.emptySoilElapsed);
    saved.chestInventories = std::move(farmData.chestInventories);
    saved.interiors = interiors.storageData();
    interiors.saveInventories(saved.chestInventories);
}
