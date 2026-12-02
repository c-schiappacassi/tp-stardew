#include "protocol_connection.h"

namespace {
constexpr const char* HOST = "127.0.0.1";
constexpr const char* PORT = "18085";
}  // namespace

ProtocolConnection::ProtocolConnection():
        listener(PORT), client(Socket(HOST, PORT)), server(listener.accept()) {}
