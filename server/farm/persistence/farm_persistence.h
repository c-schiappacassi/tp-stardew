#pragma once

#include "farm/farm_types.h"

struct FarmCropConfig;
struct FarmAnimalConfig;
class FarmTerrain;
class CropManager;
class AnimalManager;
class DecorationManager;
class ChestManager;
class GroundItems;

class FarmPersistence {
public:
    static FarmSaveData save(const FarmTerrain& terrain, const CropManager& crops,
                             const AnimalManager& animals, const DecorationManager& decorations,
                             const ChestManager& chests, const GroundItems& groundItems);
    static void restore(const FarmRestoreData& saved, const FarmCropConfig& cropConfig,
                        const FarmAnimalConfig& animalConfig, uint32_t seed, FarmTerrain& terrain,
                        CropManager& crops, AnimalManager& animals, DecorationManager& decorations,
                        ChestManager& chests, GroundItems& groundItems);
};
