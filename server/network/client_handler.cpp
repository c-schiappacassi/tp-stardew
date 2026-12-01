#include "client_handler.h"

#include <iostream>
#include <memory>
#include <utility>

#include <sys/socket.h>

#include "game/game_manager.h"

#include "liberror.h"
#include "protocol_errors.h"
#include "queue.h"
#include "server_constants.h"


template <typename DTO>
ClientHandler::Receiver ClientHandler::receiver(DTO (ServerProtocol::*recv)()) {
    return [this, recv]() { return std::make_shared<DTO>((protocol.*recv)()); };
}

ClientHandler::ClientHandler(Socket&& socket, GameManager& manager):
        protocol(std::move(socket)),
        manager(manager),
        outQueue(std::make_shared<OutQueue>(server_constants::OUT_QUEUE_SIZE)),
        session(),
        sender() {
    gameReceivers = {
            {MessageType::Move, receiver(&ServerProtocol::receiveMove)},
            {MessageType::SelectSlot, receiver(&ServerProtocol::receiveSelectSlot)},
            {MessageType::Interact, receiver(&ServerProtocol::receiveInteract)},
            {MessageType::ItemTransfer, receiver(&ServerProtocol::receiveItemTransfer)},
            {MessageType::SelectItem, receiver(&ServerProtocol::receiveSelectItem)},
            {MessageType::CloseChest, receiver(&ServerProtocol::receiveCloseChest)},
            {MessageType::DayOk, receiver(&ServerProtocol::receiveDayOk)},
            {MessageType::DayCancel, receiver(&ServerProtocol::receiveDayCancel)},
            {MessageType::UseItem, receiver(&ServerProtocol::receiveUseItem)},
            {MessageType::Donate, receiver(&ServerProtocol::receiveDonate)},
            {MessageType::Chat, receiver(&ServerProtocol::receiveChat)},
    };
    menuActions = {
            {MessageType::CreateGame,
             [this] {
                 session = this->manager.createGame(protocol.receiveCreateGame(), outQueue);
             }},
            {MessageType::JoinGame,
             [this] { session = this->manager.joinGame(protocol.receiveJoinGame(), outQueue); }},
            {MessageType::ResumeGame,
             [this] {
                 session = this->manager.resumeGame(protocol.receiveResumeGame(), outQueue);
             }},
    };
    qtActions = {
            {MessageType::ListGames,
             [this] {
                 const ListGamesDTO dto = protocol.receiveListGames();
                 qtStatus reply;
                 reply.status = StatusCode::Ok;
                 reply.games = this->manager.listGames(dto.userName);
                 protocol.sendQtStatus(reply);
             }},
            {MessageType::CheckCode,
             [this] {
                 const CheckCodeDTO dto = protocol.receiveCheckCode();
                 const qtStatus reply = this->manager.checkJoin(dto);
                 protocol.sendQtStatus(reply);
             }},
    };
}

void ClientHandler::run() {
    try {
        if (runMenu()) {
            runGame();
        }
    } catch (const ConnectionClosed&) {
    } catch (const ClosedQueue&) {
    } catch (const LibError& e) {
        if (should_keep_running()) {
            std::cerr << server_constants::SOCKET_ERROR_PREFIX << e.what()
                      << server_constants::NEWLINE;
        }
    } catch (const std::exception& e) {
        std::cerr << server_constants::UNEXPECTED_ERROR_PREFIX << e.what()
                  << server_constants::NEWLINE;
    } catch (...) {
        std::cerr << server_constants::UNKNOWN_ERROR_IN_CLIENT_HANDLER;
    }
    disconnect();
}

bool ClientHandler::runMenu() {
    while (should_keep_running()) {
        const auto type = protocol.receiveType();
        if (type == MessageType::ExitGame) {
            protocol.receiveDisconnect();
            return false;
        }

        const auto query = qtActions.find(type);
        if (query != qtActions.end()) {
            query->second();
            continue;
        }

        const auto it = menuActions.find(type);
        if (it == menuActions.end())
            throw ProtocolError(server_constants::UNEXPECTED_MESSAGE);
        it->second();
        if (answerEntry())
            return true;
    }
    return false;
}

void ClientHandler::runGame() {
    auto runningSender = std::make_unique<ClientSender>(protocol, outQueue);
    runningSender->start();
    sender = std::move(runningSender);

    while (should_keep_running()) {
        const auto type = protocol.receiveType();
        if (type == MessageType::ExitGame) {
            protocol.receiveDisconnect();
            return;
        }
        const auto it = gameReceivers.find(type);
        if (it == gameReceivers.end())
            throw ProtocolError(server_constants::UNEXPECTED_MESSAGE);
        if (manager.enqueueCommand(session.gameId, session.playerId, it->second()) !=
            CommandSubmission::Enqueued)
            return;
    }
}

bool ClientHandler::answerEntry() {
    const bool joined = session.status.status == StatusCode::Ok;
    protocol.sendStatus(session.status);
    if (joined) {
        protocol.sendConstMap(*session.map);
    }
    if (!joined)
        session = GameSession();
    return joined;
}

void ClientHandler::stop() {
    Thread::stop();
    try {
        protocol.shutdown();
    } catch (const std::exception&) {}
}

void ClientHandler::disconnect() {
    if (sender) {
        sender->stop();
    }
    stop();
    try {
        outQueue->close();
    } catch (const std::runtime_error&) {}
    try {
        if (session.playerId != 0) {
            manager.disconnectPlayer(session.gameId, session.playerId);
        }
    } catch (const std::exception& e) {
        std::cerr << server_constants::UNEXPECTED_ERROR_PREFIX << e.what()
                  << server_constants::NEWLINE;
    } catch (...) {
        std::cerr << server_constants::UNKNOWN_ERROR_IN_CLIENT_HANDLER;
    }
    if (sender) {
        sender->join();
        sender.reset();
    }
    session = GameSession{};
    outQueue.reset();
}
