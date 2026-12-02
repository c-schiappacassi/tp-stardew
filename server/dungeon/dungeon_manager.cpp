#include "dungeon_manager.h"

#include <map>

#include "player/player_manager.h"

DungeonManager::DungeonManager(const DungeonConfig& config, const CombatGoals& goals,
                               uint16_t chestRange, uint32_t seed):
        generator(config.minerals, seed),
        mining(config.miningRange),
        loader(config.mineralDensityPercent, config.mineralDensityByRoom, config.chestLoot, seed),
        combat(config.enemies, goals, seed),
        interactions(rooms, mining, generator, combat, chestRange) {}

bool DungeonManager::initialize(const std::map<uint8_t, DungeonRoomLayout>& layout,
                                EntityIdGenerator& entityIds) {
    return loader.initialize(layout, rooms, generator, combat, entityIds);
}

std::optional<WorldLocation> DungeonManager::spawnFor(const PlayerSnapshot& player) const {
    return travel.spawnFor(player, rooms);
}
bool DungeonManager::canWalk(uint8_t number, const CollisionBounds& bounds) const {
    return rooms.canWalk(number, bounds);
}

std::optional<MineData> DungeonManager::getMineData(uint8_t number, bool includeBroken) const {
    return rooms.getMineData(number, combat.getVisit(), includeBroken);
}

std::vector<PortalData> DungeonManager::getPortals(uint8_t number, bool activeOnly) const {
    return rooms.getPortals(number, activeOnly);
}

std::optional<DungeonCombatData> DungeonManager::getCombatData(uint8_t number) const {
    return rooms.getCombatData(number, combat.getVisit());
}

bool DungeonManager::mineMineral(PlayerManager& players, uint16_t playerId, EntityId id,
                                 EntityIdGenerator& ids,
                                 std::chrono::steady_clock::time_point now) {
    return interactions.mineMineral(players, playerId, id, ids, now);
}

bool DungeonManager::useSelectedItem(PlayerManager& players, uint16_t playerId, Direction direction,
                                     std::chrono::steady_clock::time_point now,
                                     EntityIdGenerator& ids) {
    return interactions.useSelectedItem(players, playerId, direction, now, ids);
}

std::vector<LootData> DungeonManager::getGroundItems(uint8_t number) const {
    return rooms.getGroundItems(number);
}
bool DungeonManager::collectNearbyItems(PlayerManager& players, uint16_t playerId,
                                        uint16_t pickupRange) {
    return interactions.collectNearbyItems(players, playerId, pickupRange);
}

void DungeonManager::update(std::chrono::milliseconds elapsed,
                            const std::vector<Combatant>& combatants, PlayerManager& players,
                            EntityIdGenerator& ids, std::chrono::steady_clock::time_point now) {
    combat.update(elapsed, rooms, combatants, players, ids, now);
}

void DungeonManager::onTravel(uint16_t playerId, uint8_t room, bool survived) {
    combat.onTravel(playerId, room, survived, rooms);
}
CombatProgressData DungeonManager::getCombatProgress() const { return combat.getProgress(); }
bool DungeonManager::combatCompleted() const { return combat.completed(); }

bool DungeonManager::prepareEntry(const PlayerManager& players, EntityIdGenerator& ids) {
    return !combat.needsNewVisit(players) || loader.regenerate(rooms, generator, combat, ids);
}

bool DungeonManager::enter(PlayerManager& players, uint16_t playerId, EntityIdGenerator& ids) {
    const auto player = players.snapshot(playerId);
    return player.canAct() && player.getZone() != Zone::Dungeon && prepareEntry(players, ids) &&
           travel.enter(players, playerId, rooms);
}
bool DungeonManager::advanceRoom(PlayerManager& players, uint16_t playerId) {
    return travel.advanceRoom(players, playerId, rooms);
}

bool DungeonManager::teleportToRoom(PlayerManager& players, uint16_t playerId, uint8_t number,
                                    EntityIdGenerator& ids) {
    const auto player = players.snapshot(playerId);
    const auto* room = rooms.find(number);
    if (!player.canAct() || !room || !room->getPassages() || !prepareEntry(players, ids))
        return false;
    return travel.teleportToRoom(players, playerId, number, rooms);
}

bool DungeonManager::canExit(const PlayerSnapshot& player) const {
    return travel.canExit(player, rooms);
}

bool DungeonManager::spawnEnemies(const PlayerManager& players, uint16_t playerId, EnemyType type,
                                  uint16_t quantity, bool pairs, EntityIdGenerator& ids,
                                  const std::vector<Position>& occupied) {
    return combat.spawnEnemies(players, playerId, rooms, type, quantity, pairs, ids, occupied);
}

uint16_t DungeonManager::killEnemies(PlayerManager& players, uint16_t playerId, bool nearestOnly,
                                     EntityIdGenerator& ids) {
    return combat.killEnemies(players, playerId, rooms, nearestOnly, ids);
}

void DungeonManager::removeBrokenMinerals() { rooms.removeBrokenMinerals(); }
std::optional<OpenChestData> DungeonManager::openChestFor(const PlayerSnapshot& player) const {
    return interactions.openChestFor(player);
}

bool DungeonManager::depositInChest(PlayerManager& players, uint16_t playerId,
                                    const ItemTransferDTO& command) {
    return interactions.depositInChest(players, playerId, command);
}

bool DungeonManager::withdrawFromChest(PlayerManager& players, uint16_t playerId,
                                       const SelectItemDTO& command) {
    return interactions.withdrawFromChest(players, playerId, command);
}
