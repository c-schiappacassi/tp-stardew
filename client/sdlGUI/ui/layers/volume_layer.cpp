#include "volume_layer.h"

#include <algorithm>
#include <map>
#include <set>

#include "../../audio/audio.h"
#include "../../render_info.h"
#include "../../world/hud/volume_view.h"

namespace {
constexpr std::size_t MUSIC_ROW = 0;
constexpr std::size_t SFX_ROW = 1;
constexpr std::size_t ROW_COUNT = 2;

const std::set<Key> CLOSE_KEYS{Key::V, Key::Escape, Key::Enter};

const std::map<Key, std::size_t> ROW_KEYS{
        {Key::Up, MUSIC_ROW},
        {Key::Down, SFX_ROW},
};

const std::map<Key, int> STEP_KEYS{
        {Key::Left, -1},
        {Key::Minus, -1},
        {Key::Right, +1},
        {Key::Plus, +1},
};
}  // namespace

VolumeLayer::VolumeLayer(Audio& audio_): audio(audio_) {}

int VolumeLayer::level_of(std::size_t row) const {
    return row == MUSIC_ROW ? audio.music_level() : audio.sfx_level();
}

void VolumeLayer::adjust(std::size_t row, int delta) {
    const int next = std::clamp(level_of(row) + delta, 0, audio_volumes::MAX_LEVEL);
    if (next == level_of(row))
        return;
    if (row == MUSIC_ROW) {
        audio.set_music_level(next);
    } else {
        audio.set_sfx_level(next);
        preview_pending = true;
    }
}

Focus VolumeLayer::on_key(Key key, Out&) {
    if (CLOSE_KEYS.contains(key)) {
        return Focus::Release;
    }
    if (const auto row = ROW_KEYS.find(key); row != ROW_KEYS.end()) {
        selected = row->second;
    } else if (const auto step = STEP_KEYS.find(key); step != STEP_KEYS.end()) {
        adjust(selected, step->second);
    }
    return Focus::Keep;
}

Focus VolumeLayer::on_button(std::size_t index, Out&) {
    const std::size_t row = index / ROW_COUNT;
    selected = row;
    adjust(row, index % ROW_COUNT == 0 ? -1 : +1);
    return Focus::Keep;
}

bool VolumeLayer::visible() const { return focused(); }

void VolumeLayer::on_focus() {
    selected = MUSIC_ROW;
    preview_pending = false;
}

void VolumeLayer::draw(const RenderInfo& ctx) {
    if (preview_pending) {
        preview_pending = false;
        ctx.audio.play(ctx.assets.get_sound(SoundId::SoilTilled));
    }

    hits.begin(ctx);
    VolumeView::draw(ctx, {audio.music_level(), audio.sfx_level()}, audio_volumes::MAX_LEVEL, hits);
}
