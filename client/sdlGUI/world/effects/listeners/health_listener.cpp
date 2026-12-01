#include "health_listener.h"

int HealthChange::delta() const { return static_cast<int>(current) - static_cast<int>(previous); }
