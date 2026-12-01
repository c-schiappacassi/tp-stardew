#include "merchant_chat_service.h"

std::optional<std::vector<ChatMessageData>> MerchantChatService::interact(const ChatCommandContext&,
                                                                          Direction) {
    return std::nullopt;
}
