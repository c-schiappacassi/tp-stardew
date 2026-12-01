#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(MapProtocolTest, EmptyMap) {
    ProtocolConnection connection;
    ConstMapData sent;
    connection.server.sendConstMap(sent);
    ConstMapData received;
    connection.client.recv(received);

    EXPECT_TRUE(received.farm.floor.empty());
    EXPECT_TRUE(received.levels.empty());
    EXPECT_TRUE(received.farm_houses.empty());
}

TEST(MapProtocolTest, FarmTiles) {
    ProtocolConnection connection;
    ConstMapData sent;
    sent.farm.floor.push_back({Position(300, 500), TileTextureId::Grass});
    sent.farm.floor.push_back({Position(301, 500), TileTextureId::Grass});
    sent.levels.push_back(BackgroundData{});

    connection.server.sendConstMap(sent);
    ConstMapData received;
    connection.client.recv(received);

    ASSERT_EQ(received.farm.floor.size(), 2u);
    EXPECT_EQ(received.farm.floor[0].pos.getX(), 300);
    EXPECT_EQ(received.farm.floor[0].pos.getY(), 500);
    EXPECT_EQ(received.farm.floor[0].id, TileTextureId::Grass);
    EXPECT_EQ(received.farm.floor[1].pos.getX(), 301);
    EXPECT_EQ(received.farm.floor[1].pos.getY(), 500);
    EXPECT_EQ(received.levels.size(), 1u);
}
