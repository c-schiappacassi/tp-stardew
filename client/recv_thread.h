#pragma once

#include <atomic>
#include "thread.h"
#include "queue.h"

#include "dtos/response_dtos.h"
#include "protocol_types.h"
#include "constants.h"
#include "position.h"
#include "game_time.h"
#include "client_protocol.h"

class RecvThread : public Thread {
private:
    Queue<ServerStatus>& recv_queue;
    ClientProtocol& protocolo;
    std::atomic<bool>& connected;

public:
    explicit RecvThread(Queue<ServerStatus>& queue, ClientProtocol& prot, std::atomic<bool>& connected);

    void run() override;

    void stop() override;
};
