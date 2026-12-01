#include <gtest/gtest.h>

#include "protocol_connection.h"
#include "protocol_errors.h"

TEST(CommunityProtocolTest, EmptyCommunityProgress) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_FALSE(received.gameCompleted);
    EXPECT_EQ(received.completedBundles, 0u);
}

TEST(CommunityProtocolTest, PartialCommunityProgress) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    sent.completedBundles = 2;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_FALSE(received.gameCompleted);
    EXPECT_EQ(received.completedBundles, 2u);
}

TEST(CommunityProtocolTest, CompletedCommunity) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    sent.completedBundles = 5;
    sent.gameCompleted = true;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_TRUE(received.gameCompleted);
    EXPECT_EQ(received.completedBundles, 5u);
}

TEST(CommunityProtocolTest, TooManyCompletedBundles) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    sent.completedBundles = 6;

    EXPECT_THROW(connection.server.sendStatus(sent), ProtocolError);
}
