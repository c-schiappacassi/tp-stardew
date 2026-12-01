#include "community_center_serializer.h"

#include "server_constants.h"
#include "persistence/utils/serialization_utils.h"
#include <stdexcept>
#include <utility>

toml::table CommunityCenterSerializer::serialize(const CommunitySaveData& values) {
    toml::table result;
    for (const auto& [task, actions] : values) {
        toml::table actionTable;
        for (const auto& [action, counters] : actions) {
            toml::table counterTable;
            for (const auto& [name, count] : counters) {
                counterTable.insert(name, static_cast<int64_t>(count));
            }
            actionTable.insert(action, std::move(counterTable));
        }
        result.insert(task, std::move(actionTable));
    }
    return result;
}
