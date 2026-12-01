#pragma once
#include <array>
#include <string>

#include "../../ui/hitboxes.h"

#include "ui_box.h"

class VolumeView {
private:
    static const std::array<std::string, 2> LABELS;

    static constexpr int CORNER = 16;
    static constexpr int PAD = 32;
    static constexpr int BTN = 40;
    static constexpr int GAP = 12;
    static constexpr int BORDER = 2;
    static constexpr int SEGMENTS = 10;
    static constexpr int SEG_W = 12;
    static constexpr int SEG_GAP = 4;
    static constexpr int BAR_W = SEGMENTS * (SEG_W + SEG_GAP) + SEG_GAP;

    static constexpr SDL_Color DIM{0, 0, 0, 110};
    static constexpr SDL_Color DARK{86, 22, 12, 255};
    static constexpr SDL_Color TAN{222, 170, 105, 255};
    static constexpr SDL_Color TAN_HOVER{244, 206, 140, 255};
    static constexpr SDL_Color ON{62, 130, 50, 255};
    static constexpr SDL_Color OFF{176, 128, 78, 255};
    static constexpr TextStyle TEXT{.size = 4, .color = DARK};

    static void button(const UiBox& b, const std::string& glyph, Hitboxes& hits);

    static void bar(const UiBox& b, int lit);

public:
    static void draw(const RenderInfo& ctx, const std::array<int, 2>& levels, int max_level,
                     Hitboxes& hits);
};
