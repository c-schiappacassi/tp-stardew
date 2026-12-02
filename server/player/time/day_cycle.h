#pragma once

#include <chrono>
#include <cstdint>
#include <set>
#include <span>

class Player;
class PlayerSpawnSource;

struct DayConfig {
    std::chrono::milliseconds duration{};
    uint16_t clockSpanMinutes{};
};

class DayCycle {
public:
    struct Participant {
        uint16_t id;
        Player& player;
        bool connected;
    };

private:
    std::chrono::milliseconds elapsed{0};
    std::chrono::milliseconds duration;
    uint16_t clockSpanMinutes;
    bool ended = false;
    std::set<uint16_t> confirmations;

public:
    DayCycle(std::chrono::milliseconds duration, uint16_t clockSpanMinutes);
    bool hasEnded() const;
    std::chrono::milliseconds remainingTime() const;
    uint16_t timeOfDayMinutes() const;
    bool requiresConfirmation(uint16_t playerId, const Player& player, bool multiplayer) const;
    void acknowledge(uint16_t playerId, const Player& player, bool multiplayer);
    bool cancel(uint16_t playerId, Player& player, const PlayerSpawnSource& spawns);
    void forgetConfirmation(uint16_t playerId);
    bool advance(std::chrono::milliseconds time, std::span<const Participant> players,
                 const PlayerSpawnSource& spawns);
};
