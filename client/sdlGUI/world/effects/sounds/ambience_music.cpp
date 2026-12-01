#include "ambience_music.h"

std::optional<SoundId> AmbienceMusic::track_for(Zone zone) {
    switch (zone) {
        case Zone::Farm:
            return SoundId::AmbienceFarm;
        case Zone::Town:
            return SoundId::AmbienceTown;
        case Zone::Dungeon:
            return SoundId::AmbienceDungeon;
        default:
            return std::nullopt;
    }
}

AmbienceMusic::AmbienceMusic(Audio& audio, const AssetManager& assets):
        audio(audio), assets(assets) {}

void AmbienceMusic::on_enter(const ZoneChange& change) {
    std::optional<SoundId> track = track_for(change.current);
    if (!track && !playing)
        track = SoundId::AmbienceFarm;
    if (!track || track == playing)
        return;

    playing = track;
    audio.play_ambience(assets.get_sound(*track), FADE_MS);
}
