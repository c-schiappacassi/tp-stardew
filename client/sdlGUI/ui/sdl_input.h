#pragma once

#include <optional>

#include "input_event.h"

union SDL_Event;

class SdlInput {
private:
    struct Handlers;

public:
    std::optional<InputEvent> translate(const SDL_Event& e) const;
};