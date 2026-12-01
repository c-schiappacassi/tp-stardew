#include "dialog_view.h"

#include <algorithm>
#include <numeric>

int DialogView::stack(int n, int size, int gap) { return n > 0 ? n * (size + gap) - gap : 0; }

void DialogView::draw(const RenderInfo& ctx, const Spec& spec, Hitboxes& hits) {
    const UiBox screen = UiBox::screen(ctx);
    screen.fill(DIM);

    const int lines = static_cast<int>(spec.lines.size());
    const int buttons = static_cast<int>(spec.buttons.size());
    const int line_h = pixel_font::height(TEXT.size) + LINE_GAP;

    const int inner_w =
            std::accumulate(spec.lines.begin(), spec.lines.end(),
                            std::max(MIN_TEXT_W, stack(buttons, BUTTON, BUTTON_GAP)),
                            [](int widest, const auto& line) {
                                return std::max(widest, pixel_font::width(line, TEXT.size));
                            });
    const int top_gap = lines > 0 && buttons > 0 ? spec.button_top_gap : 0;
    const int inner_h =
            stack(lines, line_h - LINE_GAP, LINE_GAP) + top_gap + (buttons > 0 ? BUTTON : 0);

    const UiBox box = screen.place(inner_w + 2 * PAD_X, inner_h + 2 * PAD_Y);
    box.frame(UiSpriteId::DialogBox, CORNER);
    const UiBox inner = box.inset(PAD_X, PAD_Y);

    for (int i = 0; i < lines; ++i) {
        inner.sub(0, i * line_h, inner_w, 0).text(spec.lines[i], TEXT, Anchor::Top);
    }

    const UiBox row = inner.place(stack(buttons, BUTTON, BUTTON_GAP), BUTTON, Anchor::Bottom);
    for (int i = 0; i < buttons; ++i) {
        const UiBox button = row.sub(i * (BUTTON + BUTTON_GAP), 0, BUTTON, BUTTON);
        (hits.add(button.get_rect()) ? button.inset(-HOVER_GROW, -HOVER_GROW) : button)
                .blit(spec.buttons[i]);
    }
}
