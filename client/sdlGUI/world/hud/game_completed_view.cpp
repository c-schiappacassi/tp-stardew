#include "game_completed_view.h"

#include <algorithm>
#include <cmath>

const std::string GameCompletedView::TITLE = "Congratulations!";
const std::string GameCompletedView::SUBTITLE = "You completed the game!";
const std::string GameCompletedView::HINT = "Press enter to exit";

bool GameCompletedView::inside(const Region& r, double x, double y) {
    return x >= r.x0 && x <= r.x1 && y >= r.y0 && y <= r.y1;
}

double GameCompletedView::fract(double v) { return v - std::floor(v); }

void GameCompletedView::build_junimos() {
    constexpr double A1 = 0.7548776662466927;
    constexpr double A2 = 0.5698402909980532;

    junimos.reserve(JUNIMO_COUNT);
    for (int n = 1; static_cast<int>(junimos.size()) < JUNIMO_COUNT && n < 20 * JUNIMO_COUNT; ++n) {
        const double x = 0.05 + 0.90 * fract(0.5 + n * A1);
        const double y = 0.14 + 0.82 * fract(0.5 + n * A2);
        if (inside(TEXT_ZONE, x, y) || inside(HINT_ZONE, x, y)) {
            continue;
        }
        const int i = static_cast<int>(junimos.size());
        junimos.emplace_back(x, y, PALETTE[(static_cast<std::size_t>(i) * 3) % PALETTE.size()],
                             y < 0.40 ? -1 : (y > 0.70 ? 1 : 0),
                             DANCES[static_cast<std::size_t>(i) % DANCES.size()],
                             static_cast<double>((i * 7) % JUNIMO_COUNT) * APPEAR_STEP_MS,
                             i % 2 == 0);
    }
    std::sort(junimos.begin(), junimos.end(),
              [](const DancingJunimoView& a, const DancingJunimoView& b) {
                  return a.depth() < b.depth();
              });
}

double GameCompletedView::content_ms() const {
    return static_cast<double>(content_ticks) * static_cast<double>(TICK_MS);
}

int GameCompletedView::fit_px(const std::string& text, int max_w, int max_h) {
    return std::max(1, std::min(max_w / std::max(1, PixelFont::width(text, 1)),
                                max_h / PixelFont::height(1)));
}

void GameCompletedView::draw_sky(const RenderInfo& ctx, const UiBox& screen) const {
    const SDL2pp::Point size = ctx.assets.get_texture(SpriteId::DaySky).GetSize();
    screen.cover(Sprite::from(SpriteId::DaySky, SDL2pp::Rect(0, 0, size.x, size.y)),
                 {.alpha = static_cast<Uint8>(alpha)});
}

void GameCompletedView::draw_title(const RenderInfo& ctx, const SDL2pp::Rect& screen) {
    const int w = screen.w, h = screen.h;
    const int title_px = fit_px(TITLE, w * 62 / 100, h * 16 / 100);
    const int sub_px = std::min(title_px, fit_px(SUBTITLE, w * 50 / 100, h * 8 / 100));
    const int block_h = PixelFont::height(title_px) + title_px * 3 + PixelFont::height(sub_px);
    const UiBox block(ctx,
                      SDL2pp::Rect(0, h * TEXT_CENTER_PERCENT / 100 - block_h / 2, w, block_h));

    const TextStyle title{.size = title_px, .color = TITLE_COLOR, .shadow = SHADOW_COLOR};
    const int left = (w - PixelFont::width(TITLE, title_px)) / 2;
    for (std::size_t i = 0; i < TITLE.size(); ++i) {  // cada letra rebota con su propio desfase
        const int x = left + static_cast<int>(i) * (pixel_font::GLYPH_W + pixel_font::GLYPH_GAP) *
                                     title_px;
        const int bob = bob_offset(ctx, title_px * 6 / 5, BOB_SPEED,
                                   static_cast<double>(i) * TITLE_BOB_PHASE);
        block.text(std::string(1, TITLE[i]), title, Anchor::TopLeft, x, bob);
    }
    block.text(SUBTITLE, {.size = sub_px, .color = TEXT_COLOR, .shadow = SHADOW_COLOR},
               Anchor::Bottom);
}

GameCompletedView::GameCompletedView() { build_junimos(); }

bool GameCompletedView::visible() const { return alpha > 0; }

bool GameCompletedView::accepts_input() const {
    return alpha == 255 && content_ms() >= HINT_DELAY_MS;
}

void GameCompletedView::update(bool active) {
    alpha = active ? std::min(255, alpha + FADE_STEP) : std::max(0, alpha - FADE_STEP);
    content_ticks = (alpha == 255) ? content_ticks + 1 : 0;
}

void GameCompletedView::draw(const RenderInfo& ctx) {
    const UiBox screen = UiBox::screen(ctx);
    draw_sky(ctx, screen);
    if (alpha < 255)
        return;

    const double t = content_ms();
    for (DancingJunimoView& junimo: junimos) junimo.draw(ctx, screen, t);
    draw_title(ctx, screen.get_rect());
    if (accepts_input() && static_cast<long long>(t / HINT_BLINK_MS) % 2 == 0) {
        screen.text(HINT, HINT_STYLE, Anchor::Bottom, 0, 3 * HINT_STYLE.size);
    }
}
