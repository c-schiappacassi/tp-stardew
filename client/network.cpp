#include "network.h"

NetworkManager::NetworkManager(const std::string& host, const std::string& port):
        protocolo(Socket(host.c_str(), port.c_str())),
        sender(send_queue, protocolo, connected),
        receiver(recv_queue, protocolo, connected) {}

NetworkManager::~NetworkManager() { quit(); }

void NetworkManager::start() {
    if (started || closed)
        throw std::logic_error("La conexion no se puede reiniciar");
    sender.start();
    try {
        receiver.start();
    } catch (...) {
        sender.stop();
        sender.join();
        throw;
    }
    started = true;
}

bool NetworkManager::isConnected() const { return connected; }

void NetworkManager::push_to_send(const std::shared_ptr<CommandDTO>& dto) {
    if (!connected)
        return;
    send_queue.try_push(dto);
}

std::optional<ServerStatus> NetworkManager::try_pop_recv() {
    ServerStatus status;
    try {
        if (recv_queue.try_pop(status))
            return status;
    } catch (const ClosedQueue&) {
        connected = false;
    }
    return std::nullopt;
}

void NetworkManager::quit() {
    if (closed)
        return;
    closed = true;
    connected = false;
    if (started) {
        sender.stop();
        receiver.stop();
    }
    try {
        protocolo.shutdown();
    } catch (const std::exception&) {}
    if (started) {
        sender.join();
        receiver.join();
    }
}

ServerStatus NetworkManager::handshake(const CommandDTO& dto) {
    protocolo.send(dto);
    ServerStatus status;
    protocolo.recv(status);
    return status;
}

qtStatus NetworkManager::handshakeQt(const CommandDTO& dto) {
    protocolo.send(dto);
    qtStatus status;
    protocolo.recv(status);
    return status;
}

const ConstMapData NetworkManager::recvMap() {
    ConstMapData map;
    protocolo.recv(map);
    return map;
};
