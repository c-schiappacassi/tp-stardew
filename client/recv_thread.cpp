#include "recv_thread.h"

RecvThread::RecvThread(Queue<ServerStatus>& queue, ClientProtocol& prot,
                       std::atomic<bool>& connected):
        recv_queue(queue), protocolo(prot), connected(connected) {}

void RecvThread::run() {
    try {
        while (should_keep_running()) {
            ServerStatus status;
            protocolo.recv(status);
            recv_queue.try_push(status);
        }
    } catch (const std::exception&) {}
    connected = false;
}

void RecvThread::stop() {
    Thread::stop();
    recv_queue.close();
}
