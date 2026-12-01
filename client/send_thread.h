#pragma once

#include <atomic>
#include <memory>
#include "thread.h"
#include "queue.h"

#include "dtos/command_dtos.h"
#include "constants.h"
#include "protocol_types.h"
#include "position.h"
#include "game_time.h"
#include "client_protocol.h"

class SendThread : public Thread {
private:
    Queue<std::shared_ptr<CommandDTO>>& send_queue;
    ClientProtocol& protocolo;
    std::atomic<bool>& connected;

public:
    explicit SendThread(Queue<std::shared_ptr<CommandDTO>>& queue, ClientProtocol& prot, std::atomic<bool>& connected);

    void run() override;

    void stop() override;
};
