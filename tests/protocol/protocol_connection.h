#pragma once

#include "client_protocol.h"
#include "network/server_protocol.h"

class ProtocolConnection {
private:
    Socket listener;

public:
    ClientProtocol client;
    ServerProtocol server;

    ProtocolConnection();
};
