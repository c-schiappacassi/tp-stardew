#pragma once
#include <optional>

#include "sdlGUI/render_info.h"

class EntityView {
public:
    virtual std::optional<float> depth(const RenderInfo& ctx) const = 0;
    virtual void draw(const RenderInfo& ctx) = 0;
    virtual ~EntityView() = default;
};
