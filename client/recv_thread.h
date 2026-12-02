#pragma once

#include <atomic>

#include "dtos/response_dtos.h"

#include "client_protocol.h"
#include "constants.h"
#include "game_time.h"
#include "position.h"
#include "protocol_types.h"
#include "queue.h"
#include "thread.h"

class RecvThread: public Thread {
private:
    Queue<ServerStatus>& recv_queue;
    ClientProtocol& protocolo;
    std::atomic<bool>& connected;

public:
    explicit RecvThread(Queue<ServerStatus>& queue, ClientProtocol& prot,
                        std::atomic<bool>& connected);

    void run() override;

    void stop() override;
};
