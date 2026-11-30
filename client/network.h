#pragma once

#include <atomic>
#include <optional>

#include "client_constants.h"
#include "client_protocol.h"
#include "dtos.h"
#include "queue.h"
#include "recv_thread.h"
#include "send_thread.h"

class NetworkManager {
private:
    Queue<std::shared_ptr<CommandDTO>> send_queue{client_constants::SEND_QUEUE_SIZE};
    Queue<ServerStatus> recv_queue{client_constants::RECV_QUEUE_SIZE};
    ClientProtocol protocolo;
    std::atomic<bool> connected{true};
    SendThread sender;
    RecvThread receiver;
    bool started = false;
    bool closed = false;

public:
    NetworkManager(const std::string& host, const std::string& port);
    ~NetworkManager();

    void start();

    bool isConnected() const;

    void push_to_send(const std::shared_ptr<CommandDTO>& dto);

    void quit() ;
    
    qtStatus handshakeQt(const CommandDTO& dto);

    const ConstMapData recvMap();

    ServerStatus handshake(const CommandDTO& dto);

    std::optional<ServerStatus> try_pop_recv();
};
