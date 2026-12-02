#pragma once

#include <cstdint>
#include <variant>

#include "../protocol_types.h"

#include "farm_dtos.h"
#include "interior_dtos.h"
#include "mine_dtos.h"

using ZoneData = std::variant<MineData, FarmData, InteriorData, std::monostate>;
