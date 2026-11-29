#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(FarmProtocolTest, FarmWithCrops) {
    ProtocolConnection connection;
    ServerStatus sent;
    FarmData farm;
    CropData crop;
    crop.id = 300;
    crop.pos = Position(12, 24);
    crop.wattered = true;
    farm.crops.push_back(crop);
    sent.localPlayer.zoneData = farm;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<FarmData>(received.localPlayer.zoneData);
    ASSERT_EQ(data.crops.size(), 1u);
    EXPECT_EQ(data.crops[0].id, 300u);
    EXPECT_EQ(data.crops[0].pos.getX(), 12);
    EXPECT_EQ(data.crops[0].pos.getY(), 24);
    EXPECT_EQ(data.crops[0].type, CropType::Strawberry);
    EXPECT_EQ(data.crops[0].state, CropState::JustPlanted);
    EXPECT_TRUE(data.crops[0].wattered);
}

TEST(FarmProtocolTest, FarmWithAnimals) {
    ProtocolConnection connection;
    ServerStatus sent;
    FarmData farm;
    AnimalData animal;
    animal.id = 42;
    animal.pos = Position(15, 20);
    animal.dir = Direction::Right;
    animal.needs_interaction = true;
    farm.animals.push_back(animal);
    sent.localPlayer.zoneData = farm;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<FarmData>(received.localPlayer.zoneData);
    ASSERT_EQ(data.animals.size(), 1u);
    EXPECT_EQ(data.animals[0].id, 42u);
    EXPECT_EQ(data.animals[0].pos.getX(), 15);
    EXPECT_EQ(data.animals[0].pos.getY(), 20);
    EXPECT_EQ(data.animals[0].dir, Direction::Right);
    EXPECT_EQ(data.animals[0].type, AnimalType::BrownCow);
    EXPECT_EQ(data.animals[0].state, AnimalState::Idle);
    EXPECT_TRUE(data.animals[0].needs_interaction);
}

TEST(FarmProtocolTest, FarmWithFurnitureAndSoil) {
    ProtocolConnection connection;
    ServerStatus sent;
    FarmData farm;
    farm.furniture.push_back({7, Position(10, 20), FurnitureId::Chair, Direction::Left});
    farm.tilledSoil.push_back(Position(30, 40));
    sent.localPlayer.zoneData = farm;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    const auto& data = std::get<FarmData>(received.localPlayer.zoneData);
    ASSERT_EQ(data.furniture.size(), 1u);
    EXPECT_EQ(data.furniture[0].id, 7u);
    EXPECT_EQ(data.furniture[0].type, FurnitureId::Chair);
    EXPECT_EQ(data.furniture[0].dir, Direction::Left);
    EXPECT_EQ(data.furniture[0].pos.getX(), 10);
    EXPECT_EQ(data.furniture[0].pos.getY(), 20);
    ASSERT_EQ(data.tilledSoil.size(), 1u);
    EXPECT_EQ(data.tilledSoil[0].getX(), 30);
    EXPECT_EQ(data.tilledSoil[0].getY(), 40);
}

