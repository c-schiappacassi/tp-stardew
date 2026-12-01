#include <gtest/gtest.h>

#include "protocol_connection.h"

TEST(LobbyProtocolTest, CreateGame) {
    ProtocolConnection connection;
    CreateGameDTO sent("farmer");
    sent.characterName = "Alex";
    sent.gameName = "Green Farm";
    sent.mapPath = "maps/farm.toml";
    sent.worldId = 2;
    sent.hairModel = 300;
    sent.shirtModel = 400;
    sent.pantsModel = 500;
    sent.hairColor = {10, 20, 30};
    sent.pantsColor = {40, 50, 60};

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::CreateGame);
    CreateGameDTO received = connection.server.receiveCreateGame();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.characterName, sent.characterName);
    EXPECT_EQ(received.gameName, sent.gameName);
    EXPECT_EQ(received.mapPath, sent.mapPath);
    EXPECT_EQ(received.worldId, sent.worldId);
    EXPECT_EQ(received.hairModel, sent.hairModel);
    EXPECT_EQ(received.shirtModel, sent.shirtModel);
    EXPECT_EQ(received.pantsModel, sent.pantsModel);
    EXPECT_EQ(received.hairColor.r, sent.hairColor.r);
    EXPECT_EQ(received.hairColor.g, sent.hairColor.g);
    EXPECT_EQ(received.hairColor.b, sent.hairColor.b);
    EXPECT_EQ(received.pantsColor.r, sent.pantsColor.r);
    EXPECT_EQ(received.pantsColor.g, sent.pantsColor.g);
    EXPECT_EQ(received.pantsColor.b, sent.pantsColor.b);
}

TEST(LobbyProtocolTest, JoinGame) {
    ProtocolConnection connection;
    JoinGameDTO sent("farmer");
    sent.characterName = "Alex";
    sent.code = "ABC123";
    sent.hairModel = 300;
    sent.shirtModel = 400;
    sent.pantsModel = 500;
    sent.hairColor = {10, 20, 30};
    sent.pantsColor = {40, 50, 60};

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::JoinGame);
    JoinGameDTO received = connection.server.receiveJoinGame();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.characterName, sent.characterName);
    EXPECT_EQ(received.code, sent.code);
    EXPECT_EQ(received.hairModel, sent.hairModel);
    EXPECT_EQ(received.shirtModel, sent.shirtModel);
    EXPECT_EQ(received.pantsModel, sent.pantsModel);
    EXPECT_EQ(received.hairColor.r, sent.hairColor.r);
    EXPECT_EQ(received.hairColor.g, sent.hairColor.g);
    EXPECT_EQ(received.hairColor.b, sent.hairColor.b);
    EXPECT_EQ(received.pantsColor.r, sent.pantsColor.r);
    EXPECT_EQ(received.pantsColor.g, sent.pantsColor.g);
    EXPECT_EQ(received.pantsColor.b, sent.pantsColor.b);
}

TEST(LobbyProtocolTest, ResumeGame) {
    ProtocolConnection connection;
    ResumeGameDTO sent("farmer");
    sent.gameId = "farm-42";

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::ResumeGame);
    ResumeGameDTO received = connection.server.receiveResumeGame();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.gameId, sent.gameId);
}

TEST(LobbyProtocolTest, ListGames) {
    ProtocolConnection connection;
    ListGamesDTO sent("farmer");

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::ListGames);
    ListGamesDTO received = connection.server.receiveListGames();
    EXPECT_EQ(received.userName, sent.userName);
}

TEST(LobbyProtocolTest, CheckCode) {
    ProtocolConnection connection;
    CheckCodeDTO sent("farmer");
    sent.code = "ABC123";

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::CheckCode);
    CheckCodeDTO received = connection.server.receiveCheckCode();
    EXPECT_EQ(received.userName, sent.userName);
    EXPECT_EQ(received.code, sent.code);
}

TEST(LobbyProtocolTest, RequestMultiplayerCode) {
    ProtocolConnection connection;
    RequestMultiplayerCodeDTO sent("farmer");

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::MultiplayerCode);
    RequestMultiplayerCodeDTO received = connection.server.receiveRequestMultiplayerCode();
    EXPECT_EQ(received.userName, sent.userName);
}

TEST(LobbyProtocolTest, Disconnect) {
    ProtocolConnection connection;
    DisconnectDTO sent("farmer");

    const CommandDTO& command = sent;
    connection.client.send(command);

    ASSERT_EQ(connection.server.receiveType(), MessageType::ExitGame);
    DisconnectDTO received = connection.server.receiveDisconnect();
    EXPECT_EQ(received.userName, sent.userName);
}
