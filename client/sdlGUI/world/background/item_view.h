#pragma once
#include <optional>

#include "../../draw_helpers.h"
#include "../../render_info.h"
#include "../../utils.h"
#include "../entity_view.h"
#include "dtos/loot_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class ItemView: public EntityView {
private:
    Position pos{0, 0};
    ItemId item = ItemId::Silver;

public:
    explicit ItemView(const LootData& data);

    void update(const LootData& data);

    std::optional<float> depth(const RenderInfo& ctx) const override;
    void draw(const RenderInfo& ctx) override;
};
