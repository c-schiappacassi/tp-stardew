#include "protocol_errors.h"

#include <string>

#include "constants.h"

ConnectionClosed::ConnectionClosed(): std::runtime_error(CONNECTION_CLOSED_MSG) {}

ProtocolError::ProtocolError(const std::string& what): std::runtime_error(what) {}
