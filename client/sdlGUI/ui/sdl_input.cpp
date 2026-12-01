#include "sdl_input.h"

#include <map>
#include <string>

#include <SDL2/SDL.h>

namespace {
    const std::map<SDL_Keycode, Key> SPECIAL_KEYS{
        {SDLK_UP, Key::Up},
        {SDLK_DOWN, Key::Down},
        {SDLK_LEFT, Key::Left},
        {SDLK_RIGHT, Key::Right},
        {SDLK_KP_ENTER, Key::Enter},
        {SDLK_KP_MINUS, Key::Minus},
        {SDLK_KP_PLUS, Key::Plus},
        {SDLK_EQUALS, Key::Plus},
    };

    const std::map<Uint8, MouseButton> MOUSE_BUTTONS{
        {SDL_BUTTON_LEFT, MouseButton::Left},
        {SDL_BUTTON_MIDDLE, MouseButton::Middle},
        {SDL_BUTTON_RIGHT, MouseButton::Right},
    };

    Key key_from_sdl(SDL_Keycode sym) {
        if (const auto it = SPECIAL_KEYS.find(sym); it != SPECIAL_KEYS.end()) {
            return it->second;
        }
        return (sym > 0 && sym < 127) ? static_cast<Key>(sym) : Key::Unknown;
    }

    MouseButton button_from_sdl(Uint8 button) {
        const auto it = MOUSE_BUTTONS.find(button);
        return it != MOUSE_BUTTONS.end() ? it->second : MouseButton::Other;
    }

    bool is_paste_shortcut(const SDL_KeyboardEvent& k) {
        return k.keysym.sym == SDLK_v && (k.keysym.mod & (KMOD_CTRL | KMOD_GUI)) && k.repeat == 0;
    }

    std::string clipboard_text() {
        if (!SDL_HasClipboardText()) return {};
        char* raw = SDL_GetClipboardText();
        if (raw == nullptr) return {};
        std::string text(raw);
        SDL_free(raw);
        return text;
    }
}

struct SdlInput::Handlers {
    using Translator = std::optional<InputEvent> (*)(const SDL_Event&);
    static const std::map<Uint32, Translator> TRANSLATORS;

    static std::optional<InputEvent> on_quit(const SDL_Event& e);
    static std::optional<InputEvent> on_key_down(const SDL_Event& e);
    static std::optional<InputEvent> on_key_up(const SDL_Event& e);
    static std::optional<InputEvent> on_text(const SDL_Event& e);
    static std::optional<InputEvent> on_mouse_down(const SDL_Event& e);
    static std::optional<InputEvent> on_mouse_up(const SDL_Event& e);
    static std::optional<InputEvent> on_wheel(const SDL_Event& e);
    static std::optional<InputEvent> on_window(const SDL_Event& e);
};

const std::map<Uint32, SdlInput::Handlers::Translator> SdlInput::Handlers::TRANSLATORS{
    {SDL_QUIT, on_quit},
    {SDL_KEYDOWN, on_key_down},
    {SDL_KEYUP, on_key_up},
    {SDL_TEXTINPUT, on_text},
    {SDL_MOUSEBUTTONDOWN, on_mouse_down},
    {SDL_MOUSEBUTTONUP, on_mouse_up},
    {SDL_MOUSEWHEEL, on_wheel},
    {SDL_WINDOWEVENT, on_window},
};

std::optional<InputEvent> SdlInput::Handlers::on_quit(const SDL_Event&) { return InputEvent::quit(); }

std::optional<InputEvent> SdlInput::Handlers::on_key_down(const SDL_Event& e) {
    if (is_paste_shortcut(e.key)) {
        return InputEvent::paste(clipboard_text());
    }
    return InputEvent::key_down(key_from_sdl(e.key.keysym.sym), e.key.repeat != 0);
}

std::optional<InputEvent> SdlInput::Handlers::on_key_up(const SDL_Event& e) {
    return InputEvent::key_up(key_from_sdl(e.key.keysym.sym));
}

std::optional<InputEvent> SdlInput::Handlers::on_text(const SDL_Event& e) { return InputEvent::typed(e.text.text); }

std::optional<InputEvent> SdlInput::Handlers::on_mouse_down(const SDL_Event& e) {
    return InputEvent::mouse_down(button_from_sdl(e.button.button), e.button.x, e.button.y);
}

std::optional<InputEvent> SdlInput::Handlers::on_mouse_up(const SDL_Event& e) {
    return InputEvent::mouse_up(button_from_sdl(e.button.button), e.button.x, e.button.y);
}

std::optional<InputEvent> SdlInput::Handlers::on_wheel(const SDL_Event& e) {
    const int amount = e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e.wheel.y : e.wheel.y;
    return InputEvent::mouse_wheel(amount);
}

std::optional<InputEvent> SdlInput::Handlers::on_window(const SDL_Event& e) {
    if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
        return InputEvent::focus_lost();
    }
    return std::nullopt;
}

std::optional<InputEvent> SdlInput::translate(const SDL_Event& e) const {
    const auto it = Handlers::TRANSLATORS.find(e.type);
    return it != Handlers::TRANSLATORS.end() ? it->second(e) : std::nullopt;
}