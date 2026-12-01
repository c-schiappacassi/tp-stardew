#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(CommandsProtocolTest, Move) {
    ProtocolConnection connection;
    MoveDTO sent("farmer");
    sent.dir = Direction::Right;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::Move);
    MoveDTO received = connection.server.receiveMove();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.dir, sent.dir);
}

TEST(CommandsProtocolTest, Interact) {
    ProtocolConnection connection;
    InteractDTO sent("farmer");
    sent.dir = Direction::Up;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::Interact);
    InteractDTO received = connection.server.receiveInteract();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.dir, sent.dir);
}

TEST(CommandsProtocolTest, DayOk) {
    ProtocolConnection connection;
    DayOkDTO sent("farmer");

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::DayOk);
    DayOkDTO received = connection.server.receiveDayOk();
    EXPECT_EQ(received.userName, sent.userName);
}

TEST(CommandsProtocolTest, DayCancel) {
    ProtocolConnection connection;
    DayCancelDTO sent("farmer");

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::DayCancel);
    DayCancelDTO received = connection.server.receiveDayCancel();
    EXPECT_EQ(received.userName, sent.userName);
}

TEST(CommandsProtocolTest, Donate) {
    ProtocolConnection connection;
    DonateDTO sent("farmer");
    sent.kind = DonationKind::Coins;
    sent.slot = 3;
    sent.quantity = 70000;
    sent.requestId = 123456;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::Donate);
    DonateDTO received = connection.server.receiveDonate();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.kind, sent.kind);
    EXPECT_EQ(received.slot, sent.slot);
    EXPECT_EQ(received.quantity, sent.quantity);
    EXPECT_EQ(received.requestId, sent.requestId);
}

TEST(CommandsProtocolTest, Chat) {
    ProtocolConnection connection;
    ChatDTO sent("farmer");
    sent.text = "Hello farmer!";

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::Chat);
    ChatDTO received = connection.server.receiveChat();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.text, sent.text);
}

TEST(CommandsProtocolTest, UseItem) {
    ProtocolConnection connection;
    UseItemDTO sent("farmer");
    sent.itemSlot = 4;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::UseItem);
    UseItemDTO received = connection.server.receiveUseItem();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.itemSlot, sent.itemSlot);
}

TEST(CommandsProtocolTest, SelectSlot) {
    ProtocolConnection connection;
    SelectSlotDTO sent("farmer");
    sent.slot = 5;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::SelectSlot);
    SelectSlotDTO received = connection.server.receiveSelectSlot();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.slot, sent.slot);
}

TEST(CommandsProtocolTest, ItemTransfer) {
    ProtocolConnection connection;
    ItemTransferDTO sent("farmer");
    sent.chestId = 70000;
    sent.slot = 2;
    sent.quantity = 300;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::ItemTransfer);
    ItemTransferDTO received = connection.server.receiveItemTransfer();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.chestId, sent.chestId);
    EXPECT_EQ(received.slot, sent.slot);
    EXPECT_EQ(received.quantity, sent.quantity);
}

TEST(CommandsProtocolTest, SelectItem) {
    ProtocolConnection connection;
    SelectItemDTO sent("farmer");
    sent.chestId = 80000;
    sent.slot = 3;
    sent.quantity = 400;

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::SelectItem);
    SelectItemDTO received = connection.server.receiveSelectItem();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.chestId, sent.chestId);
    EXPECT_EQ(received.slot, sent.slot);
    EXPECT_EQ(received.quantity, sent.quantity);
}

TEST(CommandsProtocolTest, CloseChest) {
    ProtocolConnection connection;
    CloseChestDTO sent("farmer");

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::CloseChest);
    CloseChestDTO received = connection.server.receiveCloseChest();
    EXPECT_EQ(received.userName, sent.userName);
}
