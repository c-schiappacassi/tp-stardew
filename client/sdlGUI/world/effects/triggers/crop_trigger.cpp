#include "crop_trigger.h"

void CropTrigger::observe(bool watered, CropType type, const Position& pos) {
    if (last_watered && !*last_watered && watered) {
        const CropWatering watering{type, pos};
        notify([&](CropListener& l) { l.on_watered(watering); });
    }
    last_watered = watered;
}
