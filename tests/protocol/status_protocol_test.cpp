#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(StatusProtocolTest, ErrorMessage) {
    ProtocolConnection connection;
    qtStatus sent;
    sent.status = StatusCode::Error;
    sent.errorMsg = "Game not found";

    connection.server.sendQtStatus(sent);
    qtStatus received;
    connection.client.recv(received);

    EXPECT_EQ(received.status, StatusCode::Error);
    EXPECT_EQ(received.errorMsg, sent.errorMsg);
    EXPECT_TRUE(received.games.empty());
}

TEST(StatusProtocolTest, GameList) {
    ProtocolConnection connection;
    qtStatus sent;
    GameInfoDTO first;
    first.id = "farm-1";
    first.farmName = "Green Farm";
    first.playerData.characterName = "Alex";
    first.isMultiplayer = true;
    GameInfoDTO second;
    second.id = "farm-2";
    second.farmName = "Blue Farm";
    sent.games = {first, second};

    connection.server.sendQtStatus(sent);
    qtStatus received;
    connection.client.recv(received);

    ASSERT_EQ(received.games.size(), 2u);
    EXPECT_EQ(received.games[0].id, first.id);
    EXPECT_EQ(received.games[0].farmName, first.farmName);
    EXPECT_EQ(received.games[0].playerData.characterName, "Alex");
    EXPECT_TRUE(received.games[0].isMultiplayer);
    EXPECT_EQ(received.games[1].id, second.id);
    EXPECT_EQ(received.games[1].farmName, second.farmName);
    EXPECT_FALSE(received.games[1].isMultiplayer);
}

TEST(StatusProtocolTest, LocalPlayer) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.gameId = "farm-1";
    sent.playerId = 300;
    sent.localPlayer.zoneData = FarmData{};
    sent.localPlayer.characterName = "Alex";
    sent.localPlayer.pos = Position(300, 500);
    sent.localPlayer.gold = 70000;
    sent.localPlayer.energy = 80;
    sent.localPlayer.maxEnergy = 100;
    sent.localPlayer.health = 90;
    sent.localPlayer.maxHealth = 100;
    sent.localPlayer.cap_inventory = 12;
    sent.localPlayer.items.emplace(2, Stack{ItemId::Potato, 5, Quality::Good});
    sent.localPlayer.current_slot = 2;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_EQ(received.gameId, sent.gameId);
    EXPECT_EQ(received.playerId, sent.playerId);
    EXPECT_EQ(received.localPlayer.characterName, "Alex");
    EXPECT_EQ(received.localPlayer.pos.getX(), 300);
    EXPECT_EQ(received.localPlayer.pos.getY(), 500);
    EXPECT_EQ(received.localPlayer.gold, 70000u);
    EXPECT_EQ(received.localPlayer.energy, 80);
    EXPECT_EQ(received.localPlayer.maxEnergy, 100);
    EXPECT_EQ(received.localPlayer.health, 90);
    EXPECT_EQ(received.localPlayer.maxHealth, 100);
    EXPECT_EQ(received.localPlayer.current_slot, 2);
    EXPECT_EQ(received.localPlayer.cap_inventory, 12);
    ASSERT_EQ(received.localPlayer.items.count(2), 1u);
    const Stack& item = received.localPlayer.items.at(2);
    EXPECT_EQ(item.item_id, ItemId::Potato);
    EXPECT_EQ(item.quantity, 5);
    EXPECT_EQ(item.qual, Quality::Good);
}

TEST(StatusProtocolTest, DayAndChat) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    sent.dayEnded = true;
    sent.dayConfirmationRequired = true;
    sent.timeOfDayMinutes = 1200;
    sent.localPlayer.newMessages.push_back({"Alex", "Good night"});

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_TRUE(received.dayEnded);
    EXPECT_TRUE(received.dayConfirmationRequired);
    EXPECT_EQ(received.timeOfDayMinutes, 1200);
    ASSERT_EQ(received.localPlayer.newMessages.size(), 1u);
    EXPECT_EQ(received.localPlayer.newMessages[0].sender, "Alex");
    EXPECT_EQ(received.localPlayer.newMessages[0].text, "Good night");
}

TEST(StatusProtocolTest, MultiplePlayers) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    PlayerData first;
    first.characterName = "Alex";
    first.pos = Position(10, 20);
    first.currentZone = Zone::Town;
    first.heldItem = ItemId::Potato;
    PlayerData second;
    second.characterName = "Sam";
    second.pos = Position(30, 40);
    sent.players.emplace("alex", first);
    sent.players.emplace("sam", second);

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    ASSERT_EQ(received.players.size(), 2u);
    ASSERT_EQ(received.players.count("alex"), 1u);
    ASSERT_EQ(received.players.count("sam"), 1u);
    EXPECT_EQ(received.players.at("alex").characterName, "Alex");
    EXPECT_EQ(received.players.at("alex").pos.getX(), 10);
    EXPECT_EQ(received.players.at("alex").currentZone, Zone::Town);
    ASSERT_EQ(received.players.at("alex").heldItem.has_value(), true);
    EXPECT_EQ(*received.players.at("alex").heldItem, ItemId::Potato);
    EXPECT_EQ(received.players.at("sam").characterName, "Sam");
    EXPECT_EQ(received.players.at("sam").pos.getY(), 40);
    EXPECT_FALSE(received.players.at("sam").heldItem.has_value());
}

