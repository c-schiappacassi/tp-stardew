#include "dungeon_combat.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>

#include "dungeon/enemies/enemy_navigation.h"
#include "dungeon/rooms/dungeon_rooms.h"
#include "player/player_manager.h"

#include "combat_types.h"
#include "enemy_behavior.h"
#include "enemy_defeat.h"
#include "projectile_combat.h"
#include "server_constants.h"
#include "trap_combat.h"

bool DungeonCombat::hasSkull(const DungeonRoom& room) {
    for (const auto& [id, enemy]: room.getCombat().enemies) {
        if (enemy.getType() == EnemyType::Skull) {
            return true;
        }
    }
    return false;
}

DungeonCombat::DungeonCombat(const EnemyConfig& config, const CombatGoals& goals, uint32_t seed):
        config(config),
        generator(config.spawn, seed),
        trapRandom(seed),
        routeRandom(seed),
        progress(goals) {
    config.validate();
}

bool DungeonCombat::startVisit(DungeonRooms& rooms,
                               const std::map<uint8_t, DungeonRoomLayout>& layouts,
                               EntityIdGenerator& ids) {
    if (visit == std::numeric_limits<uint32_t>::max()) {
        return false;
    }
    auto preparedGenerator = generator;
    auto preparedTrapRandom = trapRandom;
    auto preparedRouteRandom = routeRandom;
    std::map<uint8_t, std::vector<Position>> preparedReservations;
    rooms.shuffle(preparedRouteRandom);
    for (auto& [number, room]: rooms) {
        const auto& layout = layouts.at(number);
        if (layout.traps.size() > EnemyConfig::MAX_TRAPS_PER_ROOM ||
            room.getMap().getCellSize() > std::numeric_limits<uint16_t>::max()) {
            return false;
        }
        if (!preparedGenerator.populate(room, ids, layout.reservedPositions) ||
            !trap_combat::populate(room, layout, config.traps, ids, preparedTrapRandom)) {
            return false;
        }
        preparedReservations.emplace(number, layout.reservedPositions);
    }
    generator = std::move(preparedGenerator);
    trapRandom = preparedTrapRandom;
    routeRandom = preparedRouteRandom;
    roomReservations = std::move(preparedReservations);
    ++visit;
    occupied = false;
    visitEnded = false;
    progress.newVisit();
    presence.clear();
    return true;
}

bool DungeonCombat::needsNewVisit(const PlayerManager& players) {
    const auto combatants = players.combatants();
    if (std::any_of(combatants.begin(), combatants.end(),
                    [](const auto& actor) { return actor.player.getZone() == Zone::Dungeon; }))
        return false;
    endVisit();
    return visitEnded;
}

bool DungeonCombat::canAttackWithSword(const PlayerSnapshot& player, const DungeonRoom& room,
                                       Direction direction,
                                       std::chrono::steady_clock::time_point now) {
    const auto* selected = player.getSelectedItem();
    return player.getZone() == Zone::Dungeon && player.getDungeonLevel() == room.getNumber() &&
           selected && selected->item_id == ItemId::Sword && player.canUseTool(now) &&
           direction != Direction::None &&
           static_cast<uint8_t>(direction) <= static_cast<uint8_t>(Direction::Right);
}

Enemy* DungeonCombat::findSwordTarget(const PlayerSnapshot& player, DungeonRoom& room,
                                      Direction direction) {
    Enemy* nearestEnemy = nullptr;
    double nearestDistance = std::numeric_limits<double>::max();
    const auto origin = player.getCollisionCenter();
    const auto range = player.getSwordRange();
    const double squaredRange = static_cast<double>(range) * range;

    for (auto& [id, enemy]: room.getCombat().enemies) {
        if (!enemy.alive()) {
            continue;
        }
        const auto target = enemy.bounds(enemy.getPosition()).center();
        const auto distance = enemy_navigation::squaredDistance(origin, target);
        if (distance <= squaredRange && distance < nearestDistance &&
            enemy_navigation::isInFront(direction, origin, target) &&
            room.hasClearLine(origin, target)) {
            nearestEnemy = &enemy;
            nearestDistance = distance;
        }
    }
    return nearestEnemy;
}

bool DungeonCombat::attack(PlayerManager& players, uint16_t playerId, DungeonRoom& room,
                           Direction direction, EntityIdGenerator& ids,
                           std::chrono::steady_clock::time_point now) {
    CombatContext context{players, config, generator, progress, ids, clock, now};
    const auto player = players.snapshot(playerId);
    if (!canAttackWithSword(player, room, direction, now)) {
        return false;
    }
    Enemy* target = findSwordTarget(player, room, direction);
    const auto damage = player.getSwordDamage();
    players.apply(playerId, player_action::FaceDirection{direction});
    if (!players.apply(playerId, player_action::UseTool{now}).applied) {
        return false;
    }
    if (!target || !target->hit(damage, clock, config.death)) {
        return true;
    }
    enemy_defeat::reward(context, playerId, *target, room);
    enemy_behavior::refreshVampirePairs(room);
    return true;
}

void DungeonCombat::silverMined(DungeonRoom& room) {
    auto& pending = room.getCombat().pendingAmbushes;
    if (generator.roll(config.miningAmbushChance) && pending < 8) {
        ++pending;
    }
}

void DungeonCombat::endVisit() {
    for (const auto& [id, number]: presence) {
        progress.leave(id, false);
    }
    presence.clear();
    if (occupied) {
        visitEnded = true;
    }
    occupied = false;
}

DungeonCombat::PlayersByRoom DungeonCombat::updatePresence(const std::vector<Combatant>& combatants,
                                                           PlayerManager& players,
                                                           std::map<uint16_t, uint8_t> current,
                                                           DungeonRooms& rooms) {
    for (const auto& [id, number]: presence) {
        if (!current.contains(id)) {
            progress.leave(id, false);
        }
    }
    PlayersByRoom byRoom;
    for (const auto& actor: combatants) {
        if (actor.player.getZone() != Zone::Dungeon) {
            continue;
        }
        auto player = actor.player;
        if (lastVisits.contains(actor.id) && lastVisits.at(actor.id) != visit) {
            const auto first = rooms.firstNumber();
            players.apply(actor.id,
                          player_action::ChangeLocation{Zone::Dungeon, first,
                                                        rooms.at(first).getPassages()->entry});
            player = players.snapshot(actor.id);
        }
        lastVisits[actor.id] = visit;
        const auto number = player.getDungeonLevel();
        const auto* room = rooms.find(number);
        if (!room) {
            continue;
        }
        if (!presence.contains(actor.id) || presence.at(actor.id) != number) {
            progress.leave(actor.id, player.canBeAttacked());
            progress.enter(actor.id, number, hasSkull(*room));
        }
        current[actor.id] = number;
        byRoom[number].push_back({actor.id, std::move(player)});
    }
    presence = std::move(current);
    return byRoom;
}

void DungeonCombat::spawnPendingAmbush(DungeonRoom& room, const std::vector<Combatant>& combatants,
                                       EntityIdGenerator& ids) {
    auto& pending = room.getCombat().pendingAmbushes;
    if (pending == 0) {
        return;
    }
    auto reserved = roomReservations.at(room.getNumber());
    std::transform(combatants.begin(), combatants.end(), std::back_inserter(reserved),
                   [](const auto& actor) { return actor.player.getPosition(); });
    if (generator.spawnOrcs(room, ids, reserved, config.orcAmbushMin)) {
        --pending;
    }
}

void DungeonCombat::update(CombatTime elapsed, DungeonRooms& rooms,
                           const std::vector<Combatant>& combatants, PlayerManager& players,
                           EntityIdGenerator& ids, std::chrono::steady_clock::time_point now) {
    if (elapsed.count() < 0) {
        throw std::invalid_argument(server_constants::TIME_CANNOT_MOVE_BACKWARDS);
    }
    clock += elapsed;
    const CombatTime movementTime{std::min<int64_t>(elapsed.count(), 250)};
    std::map<uint16_t, uint8_t> current;
    for (const auto& actor: combatants) {
        if (actor.player.getZone() == Zone::Dungeon) {
            current.emplace(actor.id, actor.player.getDungeonLevel());
        }
    }
    if (current.empty()) {
        endVisit();
        return;
    }

    occupied = true;
    const auto byRoom = updatePresence(combatants, players, std::move(current), rooms);
    CombatContext context{players, config, generator, progress, ids, clock, now};
    for (const auto& [number, roomPlayers]: byRoom) {
        auto& room = rooms.at(number);
        spawnPendingAmbush(room, roomPlayers, ids);
        enemy_behavior::update(context, room, roomPlayers, movementTime);
        projectile_combat::update(context, room, roomPlayers, movementTime);
        trap_combat::update(context, room, roomPlayers);
    }
}

void DungeonCombat::onTravel(uint16_t id, uint8_t number, bool survived,
                             const DungeonRooms& rooms) {
    progress.leave(id, survived);
    presence.erase(id);
    const auto* room = rooms.find(number);
    if (!room) {
        if (presence.empty()) {
            endVisit();
        }
        return;
    }
    progress.enter(id, number, hasSkull(*room));
    lastVisits[id] = visit;
    presence[id] = number;
    occupied = true;
}

const CombatProgressData& DungeonCombat::getProgress() const { return progress.data(); }

bool DungeonCombat::completed() const { return progress.complete(); }

uint32_t DungeonCombat::getVisit() const { return visit; }

bool DungeonCombat::spawnEnemies(DungeonRoom& room, EnemyType type, uint16_t quantity, bool pairs,
                                 EntityIdGenerator& ids, const std::vector<Position>& occupied) {
    const auto reservations = roomReservations.find(room.getNumber());
    if (reservations == roomReservations.end())
        return false;
    auto reserved = reservations->second;
    reserved.insert(reserved.end(), occupied.begin(), occupied.end());
    if (!generator.spawnEnemies(room, type, quantity, pairs, ids, reserved))
        return false;
    if (type == EnemyType::Skull) {
        for (const auto& [id, number]: presence) {
            if (number == room.getNumber())
                progress.observeSkull(id, number);
        }
    }
    return true;
}

uint16_t DungeonCombat::killEnemies(PlayerManager& players, uint16_t playerId, DungeonRoom& room,
                                    bool nearestOnly, EntityIdGenerator& ids) {
    const auto player = players.snapshot(playerId);
    const Enemy* nearest = nullptr;
    if (nearestOnly) {
        double distance = std::numeric_limits<double>::max();
        for (auto& [id, enemy]: room.getCombat().enemies) {
            const auto candidate =
                    enemy_navigation::squaredDistance(player.getPosition(), enemy.getPosition());
            if (enemy.alive() && candidate < distance) {
                nearest = &enemy;
                distance = candidate;
            }
        }
    }
    CombatContext context{
            players, config, generator, progress, ids, clock, std::chrono::steady_clock::now()};
    uint16_t killed = 0;
    for (auto& [id, enemy]: room.getCombat().enemies) {
        if ((!nearestOnly || &enemy == nearest) && enemy.kill(clock, config.death)) {
            enemy_defeat::reward(context, playerId, enemy, room);
            ++killed;
        }
    }
    enemy_behavior::refreshVampirePairs(room);
    return killed;
}

bool DungeonCombat::spawnEnemies(const PlayerManager& players, uint16_t playerId,
                                 DungeonRooms& rooms, EnemyType type, uint16_t quantity, bool pairs,
                                 EntityIdGenerator& ids,
                                 const std::vector<Position>& occupiedPositions) {
    const auto player = players.snapshot(playerId);
    if (player.getZone() != Zone::Dungeon || !player.canAct())
        return false;
    auto* room = rooms.find(player.getDungeonLevel());
    if (!room)
        return false;
    auto reserved = occupiedPositions;
    reserved.push_back(player.getPosition());
    return spawnEnemies(*room, type, quantity, pairs, ids, reserved);
}

uint16_t DungeonCombat::killEnemies(PlayerManager& players, uint16_t playerId, DungeonRooms& rooms,
                                    bool nearestOnly, EntityIdGenerator& ids) {
    const auto player = players.snapshot(playerId);
    if (player.getZone() != Zone::Dungeon)
        return 0;
    auto* room = rooms.find(player.getDungeonLevel());
    if (room) {
        return killEnemies(players, playerId, *room, nearestOnly, ids);
    }
    return 0;
}
