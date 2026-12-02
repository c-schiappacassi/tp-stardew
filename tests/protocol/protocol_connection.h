#pragma once

#include "network/server_protocol.h"

#include "client_protocol.h"

class ProtocolConnection {
private:
    Socket listener;

public:
    ClientProtocol client;
    ServerProtocol server;

    ProtocolConnection();
};
