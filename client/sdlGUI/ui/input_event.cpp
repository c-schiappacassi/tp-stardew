#include "input_event.h"

#include <utility>

InputEvent InputEvent::key_down(Key key, bool repeat) {
    InputEvent e;
    e.type = Type::KeyDown;
    e.key = key;
    e.repeat = repeat;
    return e;
}

InputEvent InputEvent::key_up(Key key) {
    InputEvent e;
    e.type = Type::KeyUp;
    e.key = key;
    return e;
}

InputEvent InputEvent::typed(std::string text) {
    InputEvent e;
    e.type = Type::Text;
    e.text = std::move(text);
    return e;
}

InputEvent InputEvent::mouse_down(MouseButton button, int x, int y) {
    InputEvent e;
    e.type = Type::MouseDown;
    e.button = button;
    e.x = x;
    e.y = y;
    return e;
}

InputEvent InputEvent::mouse_up(MouseButton button, int x, int y) {
    InputEvent e;
    e.type = Type::MouseUp;
    e.button = button;
    e.x = x;
    e.y = y;
    return e;
}

InputEvent InputEvent::mouse_wheel(int amount) {
    InputEvent e;
    e.type = Type::MouseWheel;
    e.y_wheel = amount;
    return e;
}

InputEvent InputEvent::paste(std::string text) {
    InputEvent e;
    e.type = Type::Paste;
    e.text = std::move(text);
    return e;
}

InputEvent InputEvent::focus_lost() {
    InputEvent e;
    e.type = Type::FocusLost;
    return e;
}

InputEvent InputEvent::quit() { return InputEvent{}; }
