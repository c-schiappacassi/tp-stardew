#include "constants.h"
#include "protocol_errors.h"

#include <string>

ConnectionClosed::ConnectionClosed()
    : std::runtime_error(CONNECTION_CLOSED_MSG) {}

ProtocolError::ProtocolError(const std::string& what)
    : std::runtime_error(what) {}
