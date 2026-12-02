#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "dtos/command_dtos.h"

#include "game_time.h"
#include "input_event.h"
#include "position.h"
#include "protocol_types.h"

class WorldInput {
public:
    using Out = std::vector<std::shared_ptr<CommandDTO>>;

private:
    std::string player_name;
    std::vector<Direction> held;
    Direction last_sent = Direction::None;

    Direction current() const;
    void release(Direction d);
    void key_down(Key key, Out& out);
    void interact(Out& out);

public:
    explicit WorldInput(std::string name);

    void handle(const InputEvent& e, Out& out);
    void release_all();
    void end_frame(Out& out);
};
