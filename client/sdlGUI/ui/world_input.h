#pragma once

#include <memory>
#include <string>
#include <vector>

#include <utility>
#include <optional>
#include <map>
#include "dtos/command_dtos.h"
#include "protocol_types.h"
#include "position.h"
#include "game_time.h"
#include "input_event.h"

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
