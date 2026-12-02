#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "constants.h"
#include "dancing_junimo_view.h"
#include "ui_box.h"

class GameCompletedView {
private:
    static constexpr char TITLE[] = "Congratulations!";
    static constexpr char SUBTITLE[] = "You completed the game!";
    static constexpr char HINT[] = "Press enter to exit";

    static constexpr SDL_Color TITLE_COLOR{255, 213, 74, 255};
    static constexpr SDL_Color TEXT_COLOR{255, 255, 255, 255};
    static constexpr SDL_Color SHADOW_COLOR{86, 22, 12, 255};
    static constexpr TextStyle HINT_STYLE{.size = 3, .color = TEXT_COLOR, .shadow = SHADOW_COLOR};

    static constexpr int FADE_STEP = 8;
    static constexpr double APPEAR_STEP_MS = 50;
    static constexpr double HINT_DELAY_MS = 1500;
    static constexpr double HINT_BLINK_MS = 700;

    static constexpr double TITLE_BOB_PHASE = 0.55;
    static constexpr int TEXT_CENTER_PERCENT = 42;

    static constexpr std::array<SDL_Color, 10> PALETTE{{
            {255, 90, 90, 255},
            {255, 160, 60, 255},
            {255, 230, 70, 255},
            {150, 255, 80, 255},
            {80, 220, 110, 255},
            {70, 230, 230, 255},
            {90, 140, 255, 255},
            {170, 100, 255, 255},
            {255, 90, 220, 255},
            {255, 150, 190, 255},
    }};

    static constexpr int JUNIMO_COUNT = 40;

    struct Region {
        double x0, x1, y0, y1;
    };
    static bool inside(const Region& r, double x, double y);
    static constexpr Region TEXT_ZONE{0.14, 0.86, 0.31, 0.62};
    static constexpr Region HINT_ZONE{0.28, 0.72, 0.90, 1.00};

    int alpha = 0;
    int64_t content_ticks = 0;
    std::vector<DancingJunimoView> junimos;

    static double fract(double v);

    static constexpr std::array<JunimoState, 3> DANCES{JunimoState::DanceSlow, JunimoState::Dance,
                                                       JunimoState::DanceFast};

    void build_junimos();

    double content_ms() const;

    static int fit_px(const std::string& text, int max_w, int max_h);

    void draw_sky(const RenderInfo& ctx, const UiBox& screen) const;

    static void draw_title(const RenderInfo& ctx, const SDL2pp::Rect& screen);

public:
    GameCompletedView();

    bool visible() const;

    bool accepts_input() const;

    void update(bool active);

    void draw(const RenderInfo& ctx);
};
