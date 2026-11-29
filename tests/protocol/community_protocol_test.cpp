#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(CommunityProtocolTest, EmptyCommunityState) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_FALSE(received.community.available);
    EXPECT_FALSE(received.community.canDonate);
    EXPECT_TRUE(received.community.bundles.empty());
    EXPECT_TRUE(received.community.pendingItems.empty());
    EXPECT_FALSE(received.community.lastDonation.has_value());
}

TEST(CommunityProtocolTest, CommunityWithDonations) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    sent.community.available = true;
    sent.community.insideCenter = true;
    sent.community.canDonate = true;
    sent.community.coinsRequired = 1000;
    sent.community.coinsDonated = 300;
    for (auto id : {CommunityBundle::Crops, CommunityBundle::Metals, CommunityBundle::Animals,
                    CommunityBundle::Combat, CommunityBundle::Money}) {
        CommunityBundleData bundle;
        bundle.id = id;
        sent.community.bundles.push_back(bundle);
    }
    sent.community.bundles[0].items.push_back({ItemId::Potato, 2, 5, Quality::Good});
    sent.community.lastDonation = CommunityDonationReceipt{42, DonationKind::Item, 2, CommunityDonationError::None, 2};

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    EXPECT_TRUE(received.community.available);
    EXPECT_TRUE(received.community.insideCenter);
    EXPECT_TRUE(received.community.canDonate);
    EXPECT_EQ(received.community.coinsDonated, 300u);
    EXPECT_EQ(received.community.coinsRequired, 1000u);
    ASSERT_EQ(received.community.bundles.size(), 5u);
    EXPECT_EQ(received.community.bundles[0].id, CommunityBundle::Crops);
    ASSERT_EQ(received.community.bundles[0].items.size(), 1u);
    const auto& item = received.community.bundles[0].items[0];
    EXPECT_EQ(item.item, ItemId::Potato);
    EXPECT_EQ(item.donated, 2u);
    EXPECT_EQ(item.required, 5u);
    EXPECT_EQ(item.minimumQuality, Quality::Good);
    ASSERT_EQ(received.community.lastDonation.has_value(), true);
    EXPECT_EQ(received.community.lastDonation->requestId, 42u);
    EXPECT_EQ(received.community.lastDonation->accepted, 2u);
}

TEST(CommunityProtocolTest, CommunityWithMultipleStacks) {
    ProtocolConnection connection;
    ServerStatus sent;
    sent.localPlayer.zoneData = FarmData{};
    sent.community.pendingItems = {{ItemId::Potato, 3, Quality::Good}, {ItemId::Silver, 2, Quality::None}};
    sent.community.pendingCoins = 4294967297ULL;

    connection.server.sendStatus(sent);
    ServerStatus received;
    connection.client.recv(received);

    ASSERT_EQ(received.community.pendingItems.size(), 2u);
    EXPECT_EQ(received.community.pendingItems[0].item_id, ItemId::Potato);
    EXPECT_EQ(received.community.pendingItems[0].quantity, 3);
    EXPECT_EQ(received.community.pendingItems[0].qual, Quality::Good);
    EXPECT_EQ(received.community.pendingItems[1].item_id, ItemId::Silver);
    EXPECT_EQ(received.community.pendingItems[1].quantity, 2);
    EXPECT_EQ(received.community.pendingItems[1].qual, Quality::None);
    EXPECT_EQ(received.community.pendingCoins, 4294967297ULL);
}

