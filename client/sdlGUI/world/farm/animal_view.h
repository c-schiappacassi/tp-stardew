#pragma once
#include <optional>

#include "../../audio/sound_emitter.h"
#include "../../clip_player.h"
#include "../../draw_helpers.h"
#include "../../render_info.h"
#include "../../utils.h"
#include "../effects/sounds/animal_call_sound.h"
#include "../effects/triggers/animal_call_trigger.h"
#include "../entity_view.h"
#include "dtos/farm_dtos.h"

#include "constants.h"
#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

namespace dimentions {
constexpr int COW_H = 32;
constexpr int CHICKEN_H = 16;
}  // namespace dimentions

class AnimalView: public EntityView {
private:
    Position pos{0, 0};
    AnimalType type;
    bool needs_interaction;
    Direction facing = Direction::Down;
    AnimalState state;
    SoundEmitter sfx;
    AnimalCallTrigger call_trigger;

    ClipPlayer clip_player;

public:
    explicit AnimalView(const AnimalData& data);

    void update(const AnimalData& data);

    std::optional<float> depth(const RenderInfo& ctx) const override;
    void draw(const RenderInfo& ctx) override;
};
