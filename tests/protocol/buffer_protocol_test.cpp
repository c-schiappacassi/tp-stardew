#include <gtest/gtest.h>
#include <sys/socket.h>

#include "liberror.h"
#include "protocol_base.h"

#include "message_buffer.h"
#include "protocol_errors.h"
#include "protocol_connection.h"

TEST(BufferProtocolTest, NetworkByteOrder) {
    MessageBuffer buffer;
    buffer.putUint8(0x12);
    buffer.putUint16(0x3456);
    buffer.putUint32(0x789ABCDE);

    ASSERT_EQ(buffer.size(), 7u);
    const uint8_t expected[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE};
    for (size_t i = 0; i < buffer.size(); ++i) {
        EXPECT_EQ(buffer.bytes()[i], expected[i]);
    }
}

TEST(BufferProtocolTest, StringLengthAndContent) {
    MessageBuffer buffer;
    buffer.putString("Hi");
    ASSERT_EQ(buffer.size(), 4u);
    EXPECT_EQ(buffer.bytes()[0], 0);
    EXPECT_EQ(buffer.bytes()[1], 2);
    EXPECT_EQ(buffer.bytes()[2], 'H');
    EXPECT_EQ(buffer.bytes()[3], 'i');
}

TEST(BufferProtocolTest, StringTooLong) {
    MessageBuffer buffer;
    EXPECT_THROW(buffer.putString(std::string(65536, 'a')), ProtocolError);
}

TEST(BufferProtocolTest, ConsecutiveCommands) {
    ProtocolConnection connection;
    MoveDTO move("farmer");
    move.dir = Direction::Left;
    ChatDTO chat("farmer");
    chat.text = "Hi";
    connection.client.send(move);
    connection.client.send(chat);

    ASSERT_EQ(connection.server.receiveType(), MessageType::Move);
    EXPECT_EQ(connection.server.receiveMove().dir, Direction::Left);
    ASSERT_EQ(connection.server.receiveType(), MessageType::Chat);
    EXPECT_EQ(connection.server.receiveChat().text, "Hi");
}

TEST(BufferProtocolTest, InvalidMessageType) {
    Socket listener("18085");
    Socket client("127.0.0.1", "18085");
    ServerProtocol server(listener.accept());
    const uint8_t invalidType = 0xFF;
    client.sendall(&invalidType, sizeof(invalidType));

    EXPECT_THROW(server.receiveType(), ProtocolError);
}

TEST(BufferProtocolTest, EmptyString) {
    MessageBuffer buffer;
    buffer.putString("");
    ASSERT_EQ(buffer.size(), 2u);
    EXPECT_EQ(buffer.bytes()[0], 0);
    EXPECT_EQ(buffer.bytes()[1], 0);
}

TEST(BufferProtocolTest, MaximumLengthString) {
    MessageBuffer buffer;
    buffer.putString(std::string(65535, 'a'));
    ASSERT_EQ(buffer.size(), 65537u);
    EXPECT_EQ(buffer.bytes()[0], 0xFF);
    EXPECT_EQ(buffer.bytes()[1], 0xFF);
    EXPECT_EQ(buffer.bytes()[2], 'a');
    EXPECT_EQ(buffer.bytes()[65536], 'a');
}

TEST(BufferProtocolTest, DisconnectedSocket) {
    Socket listener("18085");
    Socket client("127.0.0.1", "18085");
    ServerProtocol server(listener.accept());
    client.shutdown(SHUT_WR);

    EXPECT_THROW(server.receiveType(), ConnectionClosed);
}

TEST(BufferProtocolTest, IncompleteMessage) {
    Socket listener("18085");
    Socket client("127.0.0.1", "18085");
    ProtocolBase receiver(listener.accept());
    const uint8_t partial = 0x12;
    client.sendall(&partial, sizeof(partial));
    client.shutdown(SHUT_WR);

    EXPECT_THROW(receiver.receiveUint16(), LibError);
}
