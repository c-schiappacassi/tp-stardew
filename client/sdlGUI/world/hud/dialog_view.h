#pragma once
#include <algorithm>
#include <string>
#include <vector>

#include "../../ui/hitboxes.h"

#include "ui_box.h"

class DialogView {
public:
    struct Spec {
        std::vector<std::string> lines;
        std::vector<UiSpriteId> buttons;
        int button_top_gap = 12;
    };

private:
    static constexpr int CORNER = 16;
    static constexpr int PAD_X = 20 + CORNER;
    static constexpr int PAD_Y = 16 + CORNER;
    static constexpr int LINE_GAP = 10;
    static constexpr int BUTTON = 64;
    static constexpr int BUTTON_GAP = 24;
    static constexpr int HOVER_GROW = 3;
    static constexpr int MIN_TEXT_W = 220;
    static constexpr SDL_Color DIM{0, 0, 0, 110};
    static constexpr TextStyle TEXT{
            .size = 4, .color = {86, 22, 12, 255}, .shadow = SDL_Color{206, 156, 95, 255}};

    static int stack(int n, int size, int gap);

public:
    static void draw(const RenderInfo& ctx, const Spec& spec, Hitboxes& hits);
};
