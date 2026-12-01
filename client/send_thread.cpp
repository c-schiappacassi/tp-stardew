#include "send_thread.h"

SendThread::SendThread(Queue<std::shared_ptr<CommandDTO>>& queue, ClientProtocol& prot,
                       std::atomic<bool>& connected):
        send_queue(queue), protocolo(prot), connected(connected) {}

void SendThread::run() {
    try {
        while (should_keep_running()) {
            const auto dto = send_queue.pop();
            protocolo.send(*dto);
        }
    } catch (const ClosedQueue&) {
    } catch (const std::exception&) {
        connected = false;
        try {
            protocolo.shutdown();
        } catch (const std::exception&) {}
    }
}

void SendThread::stop() {
    Thread::stop();
    send_queue.close();
}
