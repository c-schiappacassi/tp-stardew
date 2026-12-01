#pragma once

#include <chrono>

class MovementRules;
class PlayerRoster;

class PlayerUpdates {
private:
    const MovementRules& movement;

public:
    explicit PlayerUpdates(const MovementRules& movement);

    static void updateToolStates(PlayerRoster& players, std::chrono::steady_clock::time_point now);
    void advancePlayers(PlayerRoster& players, int normalStep) const;
};
