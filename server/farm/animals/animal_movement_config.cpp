#include "animal_movement_config.h"

#include <stdexcept>

#include "server_constants.h"

void AnimalMovementConfig::validate() const {
    if (stepPerTick <= 0 || decisionIntervalTicks == 0) {
        throw std::invalid_argument(server_constants::INVALID_MOVEMENT_STEP_OR_INTERVAL);
    }
    if (idleWeight == 0 && directionWeight == 0)
        throw std::invalid_argument("At least one animal movement weight must be positive");
}
