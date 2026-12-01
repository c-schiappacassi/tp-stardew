#pragma once

#include <cstdint>
#include <string>

enum class Key : int32_t {
    Unknown = 0,

    Backspace = 8,
    Tab = 9,
    Enter = 13,
    Escape = 27,
    Space = 32,

    Num1 = '1',
    Num2 = '2',
    Num3 = '3',
    Num4 = '4',
    Num5 = '5',
    Num6 = '6',
    Num7 = '7',
    Num8 = '8',
    Num9 = '9',

    A = 'a',
    C = 'c',
    D = 'd',
    M = 'm',
    S = 's',
    T = 't',
    V = 'v',
    W = 'w',

    Minus = '-',
    Plus = '+',

    Up = 0x100,
    Down,
    Left,
    Right,
};

enum class MouseButton : uint8_t { Left, Middle, Right, Other };

struct InputEvent {
    enum class Type : uint8_t {
        KeyDown,
        KeyUp,
        Text,
        MouseDown,
        MouseUp,
        MouseWheel,
        FocusLost,
        Quit,
        Paste
    };

    Type type = Type::Quit;
    Key key = Key::Unknown;
    bool repeat = false;
    std::string text;
    MouseButton button = MouseButton::Left;
    int x = 0;
    int y = 0;
    int y_wheel = 0;

    static InputEvent key_down(Key key, bool repeat = false);
    static InputEvent key_up(Key key);
    static InputEvent typed(std::string text);
    static InputEvent mouse_down(MouseButton button, int x = 0, int y = 0);
    static InputEvent mouse_up(MouseButton button, int x = 0, int y = 0);
    static InputEvent mouse_wheel(int amount);
    static InputEvent paste(std::string text);
    static InputEvent focus_lost();
    static InputEvent quit();
};
