#pragma once

#include <map>
#include <utility>

#include "furniture_definition.h"
#include "protocol_types.h"

class FurnitureManager {
private:
    using DefinitionMap = std::map<std::pair<FurnitureId, Direction>, FurnitureDefinition>;
    static const DefinitionMap& definitions();

public:
    static const FurnitureDefinition& definitionFor(FurnitureId type, Direction direction);
};
