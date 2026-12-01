#pragma once

#include <memory>
#include <vector>

#include "input_event.h"

class State;
struct RenderInfo;
struct CommandDTO;

enum class Focus { Keep, Release };
enum class FocusWish { None, Acquire, Release };

class UiLayer {
    friend class UiManager;
    bool has_focus = false;

public:
    using Out = std::vector<std::shared_ptr<CommandDTO>>;

    virtual ~UiLayer();

    virtual bool visible() const;

    virtual void update(const State& state);
    virtual void draw(const RenderInfo& ctx);

    virtual Focus handle(const InputEvent& e, Out& out);

    virtual void on_focus();
    virtual void on_blur();

    virtual FocusWish focus_wish() const;

    virtual bool wants_quit() const;

    bool focused() const;
};
