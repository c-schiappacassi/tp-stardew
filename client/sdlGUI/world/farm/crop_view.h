#pragma once
#include <optional>

#include "../../draw_helpers.h"
#include "../../render_info.h"
#include "../../utils.h"
#include "../effects/sounds/watered_sound.h"
#include "../effects/triggers/crop_trigger.h"
#include "../entity_view.h"
#include "dtos/farm_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"


namespace crop {
const int CROP_HEIGHT = 32;
const int CROP_Y_OFFSET = 3;
}  // namespace crop


class CropView: public EntityView {
private:
    Position pos{0, 0};
    CropType type;
    CropState state;
    bool wattered;
    SoundEmitter sfx;
    CropTrigger crop_trigger;

public:
    explicit CropView(const CropData& data);

    void update(const CropData& data);

    std::optional<float> depth(const RenderInfo& ctx) const override;

    void draw(const RenderInfo& ctx) override;

    std::optional<CropType> is_ready();
};
