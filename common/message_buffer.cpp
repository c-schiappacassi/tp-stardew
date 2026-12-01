#include "message_buffer.h"

#include <limits>

#include "constants.h"
#include "protocol_errors.h"

MessageBuffer::MessageBuffer(std::size_t reserveBytes) { data.reserve(reserveBytes); }

void MessageBuffer::putUint8(const uint8_t value) { data.push_back(value); }

void MessageBuffer::putUint16(const uint16_t value) {
    data.push_back(static_cast<uint8_t>(value >> PROTOCOL_BITS_PER_BYTE));
    data.push_back(static_cast<uint8_t>(value & PROTOCOL_BYTE_MASK));
}

void MessageBuffer::putUint32(const uint32_t value) {
    data.push_back(static_cast<uint8_t>(value >> (3 * PROTOCOL_BITS_PER_BYTE)));
    data.push_back(
            static_cast<uint8_t>((value >> (2 * PROTOCOL_BITS_PER_BYTE)) & PROTOCOL_BYTE_MASK));
    data.push_back(static_cast<uint8_t>((value >> PROTOCOL_BITS_PER_BYTE) & PROTOCOL_BYTE_MASK));
    data.push_back(static_cast<uint8_t>(value & PROTOCOL_BYTE_MASK));
}

void MessageBuffer::putString(const std::string& value) {
    if (value.size() > std::numeric_limits<uint16_t>::max()) {
        throw ProtocolError(STRING_TOO_LONG_MSG);
    }
    putUint16(static_cast<uint16_t>(value.size()));
    data.insert(data.end(), value.begin(), value.end());
}

const uint8_t* MessageBuffer::bytes() const { return data.data(); }

std::size_t MessageBuffer::size() const { return data.size(); }
