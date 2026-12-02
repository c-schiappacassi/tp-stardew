#include <gtest/gtest.h>

#include "protocol_connection.h"
#include "protocol_errors.h"

TEST(InteriorProtocolTest, InteriorWithFurniture) {
    ProtocolConnection connection;
    ServerStatus sent;
    InteriorData interior;
    interior.house_index = 1;
    sent.localPlayer.currentZone = Zone::InsideHouse;
    sent.localPlayer.interior = InteriorLocation{InteriorId::PlayerHouse, 1};
    interior.furniture.push_back({4, Position(8, 9), FurnitureId::Chair, Direction::Right});
    sent.localPlayer.zoneData = interior;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<InteriorData>(received.localPlayer.zoneData);
    EXPECT_EQ(received.localPlayer.currentZone, Zone::InsideHouse);
    ASSERT_EQ(received.localPlayer.interior.has_value(), true);
    EXPECT_EQ(received.localPlayer.interior->house_index, 1);
    EXPECT_EQ(received.localPlayer.interior->interior_id, InteriorId::PlayerHouse);
    EXPECT_EQ(data.interior_id, InteriorId::PlayerHouse);
    EXPECT_EQ(data.house_index, 1);
    ASSERT_EQ(data.furniture.size(), 1u);
    EXPECT_EQ(data.furniture[0].id, 4u);
    EXPECT_EQ(data.furniture[0].pos.getX(), 8);
    EXPECT_EQ(data.furniture[0].pos.getY(), 9);
    EXPECT_EQ(data.furniture[0].type, FurnitureId::Chair);
    EXPECT_EQ(data.furniture[0].dir, Direction::Right);
}

TEST(InteriorProtocolTest, InteriorWithNpc) {
    ProtocolConnection connection;
    ConstMapData sent;
    sent.marnies.interior = InteriorBackgroundData{Position(10, 20), InteriorId::MarniesShop,
                                                   NpcData{Position(30, 40), NpcId::Marnie}};

    connection.server.sendConstMap(sent);
    ConstMapData received;
    connection.client.recv(received);

    ASSERT_EQ(received.marnies.interior.has_value(), true);
    EXPECT_EQ(received.marnies.interior->interior_id, InteriorId::MarniesShop);
    EXPECT_EQ(received.marnies.interior->pos.getX(), 10);
    EXPECT_EQ(received.marnies.interior->pos.getY(), 20);
    ASSERT_EQ(received.marnies.interior->npc.has_value(), true);
    EXPECT_EQ(received.marnies.interior->npc->id, NpcId::Marnie);
    EXPECT_EQ(received.marnies.interior->npc->pos.getX(), 30);
    EXPECT_EQ(received.marnies.interior->npc->pos.getY(), 40);
}

TEST(InteriorProtocolTest, CommunityCenterWithoutNpc) {
    ProtocolConnection connection;
    ConstMapData sent;
    sent.community_center.interior =
            InteriorBackgroundData{Position(15, 25), InteriorId::ComunityCenter, std::nullopt};

    connection.server.sendConstMap(sent);
    ConstMapData received;
    connection.client.recv(received);

    ASSERT_EQ(received.community_center.interior.has_value(), true);
    EXPECT_EQ(received.community_center.interior->interior_id, InteriorId::ComunityCenter);
    EXPECT_EQ(received.community_center.interior->pos.getX(), 15);
    EXPECT_EQ(received.community_center.interior->pos.getY(), 25);
    EXPECT_FALSE(received.community_center.interior->npc.has_value());
}

TEST(InteriorProtocolTest, TownInteriorStatus) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.currentZone = Zone::InsideHouse;
    sent.localPlayer.interior = InteriorLocation{InteriorId::PierresShop, 0};
    InteriorData interior;
    interior.interior_id = InteriorId::PierresShop;
    sent.localPlayer.zoneData = interior;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_EQ(received.localPlayer.currentZone, Zone::InsideHouse);
    ASSERT_EQ(received.localPlayer.interior.has_value(), true);
    EXPECT_EQ(received.localPlayer.interior->interior_id, InteriorId::PierresShop);
    const auto& data = std::get<InteriorData>(received.localPlayer.zoneData);
    EXPECT_EQ(data.interior_id, InteriorId::PierresShop);
    EXPECT_EQ(data.house_index, 0);
    EXPECT_TRUE(data.furniture.empty());
}

TEST(InteriorProtocolTest, MismatchedInterior) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.currentZone = Zone::InsideHouse;
    sent.localPlayer.interior = InteriorLocation{InteriorId::PierresShop, 0};
    InteriorData interior;
    interior.interior_id = InteriorId::MarniesShop;
    sent.localPlayer.zoneData = interior;

    EXPECT_THROW(connection.server.sendStatus(sent), ProtocolError);
}
