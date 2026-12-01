#pragma once
#include <optional>

#include "../../utils.h"
#include "../entity_view.h"
#include "../../render_info.h"
#include "../../draw_helpers.h"
#include "flat_rules.h"

#include "position.h"
#include "protocol_types.h"

#include "dtos/furniture_dtos.h"
#include "game_time.h"

class FurnitureView: public EntityView {
private:
    Position pos{0, 0};
    FurnitureId type = FurnitureId::Chair;
    Direction dir = Direction::Down;

public:
    explicit FurnitureView(const FurnitureData& data);

    void update(const FurnitureData& data);

    std::optional<float> depth(const RenderInfo& ctx) const override;
    void draw(const RenderInfo& ctx) override;
};