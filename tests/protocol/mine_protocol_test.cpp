#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(MineProtocolTest, MineWithMinerals) {
    ProtocolConnection connection;
    ServerStatus sent;
    MineData mine;
        mine.current_level = 2;
        sent.localPlayer.currentZone = Zone::Dungeon;
        sent.localPlayer.dungeonLevel = 2;
    MineralData mineral;
    mineral.id = 10;
    mineral.pos = Position(40, 50);
    mineral.health = 300;
    mine.current_level_data.minerals.push_back(mineral);
    sent.localPlayer.zoneData = mine;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<MineData>(received.localPlayer.zoneData).current_level_data;
    ASSERT_EQ(data.minerals.size(), 1u);
    EXPECT_EQ(data.minerals[0].id, 10u);
    EXPECT_EQ(data.minerals[0].pos.getX(), 40);
    EXPECT_EQ(data.minerals[0].pos.getY(), 50);
    EXPECT_EQ(data.minerals[0].type, ResourceType::CoalRock);
    EXPECT_EQ(data.minerals[0].state, MineralState::Intact);
    EXPECT_EQ(data.minerals[0].health, 300);
}

TEST(MineProtocolTest, MineWithEnemies) {
    ProtocolConnection connection;
    ServerStatus sent;
    MineData mine;
        mine.current_level = 2;
        sent.localPlayer.currentZone = Zone::Dungeon;
        sent.localPlayer.dungeonLevel = 2;
    EnemySnapshot enemy;
    enemy.id = 9;
    enemy.pos = Position(20, 30);
    enemy.dir = Direction::Left;
    enemy.health = 40;
    enemy.maxHealth = 100;
    enemy.frenzied = true;
    enemy.action = 70000;
    mine.current_level_data.combat.enemies.push_back(enemy);
    sent.localPlayer.zoneData = mine;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<MineData>(received.localPlayer.zoneData).current_level_data;
    ASSERT_EQ(data.combat.enemies.size(), 1u);
    const auto& actual = data.combat.enemies[0];
    EXPECT_EQ(actual.id, 9u);
    EXPECT_EQ(actual.pos.getX(), 20);
    EXPECT_EQ(actual.pos.getY(), 30);
    EXPECT_EQ(actual.dir, Direction::Left);
    EXPECT_EQ(actual.type, EnemyType::Skeleton);
    EXPECT_EQ(actual.state, EnemyState::Idle);
    EXPECT_EQ(actual.health, 40);
    EXPECT_EQ(actual.maxHealth, 100);
    EXPECT_TRUE(actual.frenzied);
    EXPECT_EQ(actual.action, 70000u);
}

TEST(MineProtocolTest, MineWithProjectiles) {
    ProtocolConnection connection;
    ServerStatus sent;
    MineData mine;
        mine.current_level = 2;
        sent.localPlayer.currentZone = Zone::Dungeon;
        sent.localPlayer.dungeonLevel = 2;
    mine.current_level_data.combat.projectiles.push_back({5, Position(12, 15), FlameType::Blue});
    sent.localPlayer.zoneData = mine;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<MineData>(received.localPlayer.zoneData).current_level_data;
    ASSERT_EQ(data.combat.projectiles.size(), 1u);
    EXPECT_EQ(data.combat.projectiles[0].id, 5u);
    EXPECT_EQ(data.combat.projectiles[0].pos.getX(), 12);
    EXPECT_EQ(data.combat.projectiles[0].pos.getY(), 15);
    EXPECT_EQ(data.combat.projectiles[0].type, FlameType::Blue);
}

TEST(MineProtocolTest, MineWithTraps) {
    ProtocolConnection connection;
    ServerStatus sent;
    MineData mine;
        mine.current_level = 2;
        sent.localPlayer.currentZone = Zone::Dungeon;
        sent.localPlayer.dungeonLevel = 2;
    TrapData trap;
    trap.id = 8;
    trap.pos = Position(30, 60);
    trap.dir = Direction::Up;
    trap.state = TrapState::Active;
    trap.range = 300;
    mine.current_level_data.combat.traps.push_back(trap);
    sent.localPlayer.zoneData = mine;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<MineData>(received.localPlayer.zoneData).current_level_data;
    ASSERT_EQ(data.combat.traps.size(), 1u);
    const auto& actual = data.combat.traps[0];
    EXPECT_EQ(actual.id, 8u);
    EXPECT_EQ(actual.pos.getX(), 30);
    EXPECT_EQ(actual.pos.getY(), 60);
    EXPECT_EQ(actual.dir, Direction::Up);
    EXPECT_EQ(actual.type, TrapType::Spikes);
    EXPECT_EQ(actual.state, TrapState::Active);
    EXPECT_EQ(actual.range, 300);
}

TEST(MineProtocolTest, MineWithLoot) {
    ProtocolConnection connection;
    ServerStatus sent;
    MineData mine;
        mine.current_level = 2;
        sent.localPlayer.currentZone = Zone::Dungeon;
        sent.localPlayer.dungeonLevel = 2;
    LootData loot;
    loot.id = 6;
    loot.pos = Position(11, 22);
    loot.quantity = 3;
    loot.quality = Quality::Good;
    mine.current_level_data.combat.loot.push_back(loot);
    sent.localPlayer.zoneData = mine;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<MineData>(received.localPlayer.zoneData).current_level_data;
    ASSERT_EQ(data.combat.loot.size(), 1u);
    const auto& actual = data.combat.loot[0];
    EXPECT_EQ(actual.id, 6u);
    EXPECT_EQ(actual.pos.getX(), 11);
    EXPECT_EQ(actual.pos.getY(), 22);
    EXPECT_EQ(actual.item, ItemId::Silver);
    EXPECT_EQ(actual.quantity, 3u);
    EXPECT_EQ(actual.quality, Quality::Good);
    EXPECT_EQ(actual.kind, LootKind::Item);
}

TEST(MineProtocolTest, EmptyMine) {
    ProtocolConnection connection;
    ServerStatus sent;
    MineData mine;
        mine.current_level = 2;
        sent.localPlayer.currentZone = Zone::Dungeon;
        sent.localPlayer.dungeonLevel = 2;
    mine.current_level_data.entry = Position(10, 20);
    mine.current_level_data.exit = Position(30, 40);
    mine.current_level_data.combat.visitId = 70000;
    mine.current_level_data.combat.room = 3;
    sent.localPlayer.zoneData = mine;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<MineData>(received.localPlayer.zoneData).current_level_data;
    EXPECT_EQ(received.localPlayer.currentZone, Zone::Dungeon);
    EXPECT_EQ(received.localPlayer.dungeonLevel, 2);
    EXPECT_EQ(std::get<MineData>(received.localPlayer.zoneData).current_level, 2);
    EXPECT_EQ(data.entry.getX(), 10);
    EXPECT_EQ(data.entry.getY(), 20);
    EXPECT_EQ(data.exit.getX(), 30);
    EXPECT_EQ(data.exit.getY(), 40);
    EXPECT_EQ(data.combat.visitId, 70000u);
    EXPECT_EQ(data.combat.room, 3);
    EXPECT_TRUE(data.minerals.empty());
    EXPECT_TRUE(data.combat.enemies.empty());
    EXPECT_TRUE(data.combat.projectiles.empty());
    EXPECT_TRUE(data.combat.traps.empty());
    EXPECT_TRUE(data.combat.loot.empty());
}

