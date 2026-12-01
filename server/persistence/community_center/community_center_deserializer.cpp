#include "community_center_deserializer.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "persistence/utils/deserialization_utils.h"

#include "server_constants.h"

CommunitySaveData CommunityCenterDeserializer::deserialize(const toml::table& table) {
    CommunitySaveData result;
    for (const auto& [task, actions]: table) {
        if (!actions.is_table())
            throw std::runtime_error(server_constants::INVALID_COMMUNITY_CENTER_TASK);
        std::string taskName(task.str());
        for (const auto& [action, counters]: *actions.as_table()) {
            if (!counters.is_table())
                throw std::runtime_error(server_constants::INVALID_COMMUNITY_CENTER_ACTION);
            std::string actionName(action.str());
            for (const auto& [name, count]: *counters.as_table()) {
                std::string counterName(name.str());
                result[taskName][actionName][counterName] =
                        static_cast<uint32_t>(DeserializationUtils::integer(
                                *counters.as_table(), counterName, 0, UINT32_MAX));
            }
            if (counters.as_table()->empty())
                result[taskName][actionName] = {};
        }
        if (actions.as_table()->empty())
            result[taskName] = {};
    }
    return result;
}
