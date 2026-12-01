#pragma once

#include <optional>

#include "../listeners/zone_listener.h"
#include "../../../asset_handling/asset_manager.h"
#include "../../../audio/audio.h"

#include "protocol_types.h"

class AmbienceMusic : public ZoneListener {
    static constexpr int FADE_MS = 1500;

    Audio& audio;
    const AssetManager& assets;
    std::optional<SoundId> playing;

    static std::optional<SoundId> track_for(Zone zone);

public:
    AmbienceMusic(Audio& audio, const AssetManager& assets);

    void on_enter(const ZoneChange& change) override;
};
