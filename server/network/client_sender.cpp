#include "client_sender.h"

#include <iostream>
#include <utility>

#include "liberror.h"
#include "protocol_errors.h"
#include "server_constants.h"

ClientSender::ClientSender(ServerProtocol& protocol, std::shared_ptr<OutQueue> output):
        protocol(protocol), output(std::move(output)) {}

void ClientSender::run() {
    try {
        while (should_keep_running()) {
            protocol.sendStatus(output->pop());
        }
    } catch (const ClosedQueue&) {
    } catch (const ConnectionClosed&) {
    } catch (const LibError& e) {
        if (should_keep_running()) {
            std::cerr << server_constants::SOCKET_ERROR_PREFIX << e.what() << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << server_constants::ERROR_SENDING_CLIENT_STATUS_PREFIX << e.what() << '\n';
    } catch (...) {
        std::cerr << server_constants::UNKNOWN_ERROR_IN_CLIENT_SENDER;
    }

    try {
        protocol.shutdown();
    } catch (const std::exception&) {}
}
