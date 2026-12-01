#include <gtest/gtest.h>

#include "protocol_connection.h"
#include "constants.h"

TEST(ChestProtocolTest, OpenEmptyChest) {
    ProtocolConnection connection;
    ServerStatus sent;
    FarmData farm;
    farm.furniture.push_back({7, Position(10, 20), FurnitureId::Chest, Direction::Down});
    OpenChestData chest;
    chest.id = 7;
    chest.capacity = CHEST_INVENTORY_CAPACITY;
    sent.localPlayer.openChest = chest;
    sent.localPlayer.zoneData = farm;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<FarmData>(received.localPlayer.zoneData);
    ASSERT_EQ(received.localPlayer.openChest.has_value(), true);
    EXPECT_EQ(received.localPlayer.openChest->id, 7u);
    EXPECT_EQ(received.localPlayer.openChest->capacity, CHEST_INVENTORY_CAPACITY);
    EXPECT_TRUE(received.localPlayer.openChest->items.empty());
    EXPECT_EQ(data.furniture.size(), 1u);
}

TEST(ChestProtocolTest, OpenChestWithItems) {
    ProtocolConnection connection;
    ServerStatus sent;
    FarmData farm;
    farm.furniture.push_back({7, Position(10, 20), FurnitureId::Chest, Direction::Down});
    OpenChestData chest;
    chest.id = 7;
    chest.capacity = CHEST_INVENTORY_CAPACITY;
    chest.items.emplace(2, Stack{ItemId::Potato, 5, Quality::Good});
    sent.localPlayer.openChest = chest;
    sent.localPlayer.zoneData = farm;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<FarmData>(received.localPlayer.zoneData);
    ASSERT_EQ(received.localPlayer.openChest.has_value(), true);
    ASSERT_EQ(received.localPlayer.openChest->items.count(2), 1u);
    const auto& item = received.localPlayer.openChest->items.at(2);
    EXPECT_EQ(item.item_id, ItemId::Potato);
    EXPECT_EQ(item.quantity, 5);
    EXPECT_EQ(item.qual, Quality::Good);
    EXPECT_EQ(data.furniture.size(), 1u);
}

TEST(ChestProtocolTest, ClosedChest) {
    ProtocolConnection connection;
    ServerStatus sent;
    FarmData farm;
    farm.furniture.push_back({7, Position(10, 20), FurnitureId::Chest, Direction::Down});
    sent.localPlayer.zoneData = farm;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<FarmData>(received.localPlayer.zoneData);
    EXPECT_FALSE(received.localPlayer.openChest.has_value());
    EXPECT_EQ(data.furniture.size(), 1u);
}

