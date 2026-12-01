#pragma once

#include <atomic>
#include <memory>

#include "dtos/command_dtos.h"

#include "client_protocol.h"
#include "constants.h"
#include "game_time.h"
#include "position.h"
#include "protocol_types.h"
#include "queue.h"
#include "thread.h"

class SendThread: public Thread {
private:
    Queue<std::shared_ptr<CommandDTO>>& send_queue;
    ClientProtocol& protocolo;
    std::atomic<bool>& connected;

public:
    explicit SendThread(Queue<std::shared_ptr<CommandDTO>>& queue, ClientProtocol& prot,
                        std::atomic<bool>& connected);

    void run() override;

    void stop() override;
};
