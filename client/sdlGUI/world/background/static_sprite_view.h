#pragma once

#include <optional>

#include "../../draw_helpers.h"
#include "../entity_view.h"

class StaticSpriteView: public EntityView {
private:
    Position pos;
    const Sprite* sprite;
    bool flip;
    int center_x;
    int center_y;
    int radius;
    float sort_key;

public:
    StaticSpriteView(Position pos, const Sprite& s, bool flip = false,
                     std::optional<int> sort_y = std::nullopt);
    bool visible(const RenderInfo& ctx) const;
    std::optional<float> depth(const RenderInfo& ctx) const override;
    void draw(const RenderInfo& ctx) override;
};
