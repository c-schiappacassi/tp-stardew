#pragma once
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "ui_box.h"

class ChatView {
private:
    struct Line {
        std::string text;
        std::size_t name_len = 0;
    };

    static constexpr int FRAME_SCALE = 3;
    static constexpr int LOG_CORNER = 4;
    static constexpr int INPUT_CORNER = 3;
    static constexpr int INPUT_H = 14 * FRAME_SCALE;

    static constexpr int CHAT_W = 600;
    static constexpr int MARGIN = 8;
    static constexpr int PAD = 14;
    static constexpr int TEXT_PX = 2;
    static constexpr int LINE_GAP = 2;
    static constexpr std::size_t MAX_VISIBLE_LINES = 12;
    static constexpr std::size_t MAX_SCROLLBACK_LINES = 300;
    static constexpr Uint32 CURSOR_BLINK_MS = 500;

    static constexpr int ADVANCE = (chat_font::GLYPH_W + chat_font::GLYPH_GAP) * TEXT_PX;
    static constexpr int LINE_H = chat_font::GLYPH_H * TEXT_PX + LINE_GAP;
    static constexpr TextStyle TEXT{.size = TEXT_PX, .color = {255, 255, 255, 255}};
    static constexpr TextStyle NAME{.size = TEXT_PX, .color = {250, 255, 0, 255}};

    static std::size_t chars_in(int width);

    static std::vector<Line> wrap(const std::string& text, std::size_t width, std::size_t name_len);

    static void draw_line(const UiBox& row, const Line& line);

    static std::size_t draw_messages(const RenderInfo& ctx, const UiBox& log, int w,
                                     std::size_t visible, std::size_t scroll);

    static void draw_input(const UiBox& box, int w, const std::string& input);

public:
    static std::size_t draw(const RenderInfo& ctx, const std::string& input, bool typing,
                            std::size_t scroll);
};
