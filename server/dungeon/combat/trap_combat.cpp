#include "trap_combat.h"

#include <algorithm>
#include <limits>
#include <map>
#include <utility>

#include "dungeon/dungeon_room.h"
#include "dungeon/enemies/enemy_navigation.h"
#include "entities/entity_id_generator.h"
#include "player/player_manager.h"

#include "combat_damage.h"
#include "combat_types.h"
#include "projectile_combat.h"

namespace {
CollisionBounds trapBounds(const TrapData& trap, const DungeonTrapConfig& config) {
    const auto& collision =
            trap.type == TrapType::Spikes ? config.spikeCollision : config.wallFlameCollision;
    return collision.at(trap.pos);
}

bool isValid(const TrapData& trap, const DungeonRoom& room, const DungeonRoomPassages& passages,
             const DungeonTrapConfig& config) {
    const auto& map = room.getMap();
    if (!room.canWalk(trapBounds(trap, config)) || map.sameBaseCell(trap.pos, passages.entry) ||
        map.sameBaseCell(trap.pos, passages.exit) ||
        (passages.nextRoom && map.sameBaseCell(trap.pos, *passages.nextRoom)) ||
        static_cast<uint8_t>(trap.type) > static_cast<uint8_t>(TrapType::WallFlame) ||
        trap.dir == Direction::None ||
        static_cast<uint8_t>(trap.dir) > static_cast<uint8_t>(Direction::Right)) {
        return false;
    }
    if (trap.type == TrapType::WallFlame) {
        const auto support =
                enemy_navigation::offsetPosition(trap.pos, trap.dir, -map.getCellSize());
        if (map.isWalkableBase(support)) {
            return false;
        }
    }
    return true;
}

bool isOccupied(const TrapData& trap, const DungeonRoom& room,
                const std::vector<Position>& reserved, const std::vector<TrapData>& chosen,
                const DungeonTrapConfig& config) {
    const auto bounds = trapBounds(trap, config);
    if (std::any_of(reserved.begin(), reserved.end(), [&bounds](const auto& position) {
            return bounds.intersects(CollisionBox{entity_dimensions::DECORATION}.at(position));
        })) {
        return true;
    }
    if (std::any_of(chosen.begin(), chosen.end(), [&bounds, &config](const auto& other) {
            return bounds.intersects(trapBounds(other, config));
        })) {
        return true;
    }
    for (const auto& [id, enemy]: room.getCombat().enemies) {
        if (enemy.alive() && bounds.intersects(enemy.bounds(enemy.getPosition()))) {
            return true;
        }
    }
    return false;
}

std::vector<TrapData> chooseTraps(const DungeonRoom& room, const DungeonRoomLayout& layout,
                                  const DungeonTrapConfig& config, std::mt19937& random) {
    std::vector<TrapData> chosen;
    const auto positions = room.getMap().walkableBasePositions();
    // Place wall traps first so spikes cannot take the few available wall cells.
    for (const auto type: {TrapType::WallFlame, TrapType::Spikes}) {
        auto count = config.spikesPerRoom;
        if (type == TrapType::WallFlame) {
            count = config.wallFlamesPerRoom;
        }
        if (count == 0) {
            continue;
        }
        std::vector<TrapData> candidates;
        for (const auto& position: positions) {
            if (position.getX() > std::numeric_limits<uint16_t>::max() ||
                position.getY() > std::numeric_limits<uint16_t>::max()) {
                continue;
            }
            for (const auto direction:
                 {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
                const TrapData candidate{0, position, direction, type, TrapState::Inactive, 0};
                if (!isValid(candidate, room, layout.passages, config) ||
                    isOccupied(candidate, room, layout.reservedPositions, chosen, config)) {
                    continue;
                }
                if (type == TrapType::WallFlame) {
                    const auto front = enemy_navigation::offsetPosition(
                            position, direction, room.getMap().getCellSize());
                    if (!room.canWalk(config.wallFlameCollision.at(front))) {
                        continue;
                    }
                }
                candidates.push_back(candidate);
                if (type == TrapType::Spikes) {
                    break;
                }
            }
        }
        std::shuffle(candidates.begin(), candidates.end(), random);
        unsigned placed = 0;
        for (const auto& candidate: candidates) {
            if (placed >= count) {
                break;
            }
            if (!isOccupied(candidate, room, layout.reservedPositions, chosen, config)) {
                chosen.push_back(candidate);
                ++placed;
            }
        }
    }
    return chosen;
}

void updateState(Trap& trap, const DungeonTrapConfig& config, CombatTime time) {
    const int64_t warningStart = config.inactiveMs;
    const int64_t activeStart = warningStart + config.warningMs;
    const int64_t period = activeStart + config.activeMs;
    const auto phase = (time + trap.offset).count() % period;
    if (phase < warningStart) {
        trap.data.state = TrapState::Inactive;
    } else if (phase < activeStart) {
        trap.data.state = TrapState::Warning;
    } else {
        trap.data.state = TrapState::Active;
    }
}

void updateFlameRange(Trap& trap, const DungeonRoom& room, const DungeonTrapConfig& config) {
    trap.data.range = 0;
    for (int distance = 0; distance <= config.wallFlameRange; ++distance) {
        const auto point = enemy_navigation::offsetPosition(trap.data.pos, trap.data.dir, distance);
        if (!room.canWalk(config.wallFlameCollision.at(point))) {
            break;
        }
        trap.data.range = static_cast<uint16_t>(distance);
    }
}

}  // namespace

bool trap_combat::populate(DungeonRoom& room, const DungeonRoomLayout& layout,
                           const DungeonTrapConfig& config, EntityIdGenerator& ids,
                           std::mt19937& random) {
    std::map<uint32_t, Trap> prepared;
    auto preparedIds = ids;
    auto preparedRandom = random;
    if (layout.traps.size() > EnemyConfig::MAX_TRAPS_PER_ROOM) {
        return false;
    }
    auto traps = layout.traps;
    if (traps.empty()) {
        traps = chooseTraps(room, layout, config, preparedRandom);
    }
    for (auto data: traps) {
        if (!isValid(data, room, layout.passages, config) || preparedIds.getNextId() == 0) {
            return false;
        }
        data.id = preparedIds.generate();
        data.state = TrapState::Inactive;
        data.range = entity_dimensions::TILE_SIZE;
        if (data.type == TrapType::WallFlame) {
            data.range = config.wallFlameRange;
        }
        Trap trap{data, trapBounds(data, config), CombatTime(0), {}};
        if (data.type == TrapType::WallFlame) {
            updateFlameRange(trap, room, config);
        }
        prepared.emplace(data.id, std::move(trap));
    }
    room.getCombat().traps = std::move(prepared);
    ids = preparedIds;
    random = preparedRandom;
    return true;
}

void trap_combat::update(CombatContext& context, DungeonRoom& room,
                         const std::vector<Combatant>& players) {
    for (auto& [id, trap]: room.getCombat().traps) {
        if (trap.data.type == TrapType::WallFlame) {
            updateFlameRange(trap, room, context.config.traps);
        }
        const auto previousState = trap.data.state;
        updateState(trap, context.config.traps, context.time);
        if (trap.data.state != TrapState::Active) {
            continue;
        }
        if (trap.data.type == TrapType::WallFlame) {
            if (previousState != TrapState::Active) {
                projectile_combat::launch(context, trap.data, room);
            }
            continue;
        }
        for (const auto& actor: players) {
            if (!context.players.snapshot(actor.id).canBeAttacked() ||
                context.time < trap.nextHits[actor.id]) {
                continue;
            }
            if (trap.bounds.intersects(actor.player.getHitboxBounds())) {
                trap.nextHits[actor.id] = context.time + CombatTime{context.config.traps.hitMs};
                combat_damage::apply(context, actor.id, context.config.traps.damage, room);
            }
        }
    }
}
