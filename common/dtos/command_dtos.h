#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include "../protocol_types.h"
#include "../constants.h"
#include "player_dtos.h"

struct CommandDTO {
    std::string userName;

    explicit CommandDTO(std::string name) : userName(std::move(name)) {
        if (userName.empty()) {
            throw std::invalid_argument(EMPTY_USERNAME_MSG);
        }
    }
    virtual ~CommandDTO() = default;
    virtual MessageType type() const = 0;
};

struct CreateGameDTO : public CommandDTO {
    std::string characterName;
    std::string gameName;
    std::string mapPath;
    uint8_t worldId = 0;
    uint16_t hairModel = 0;
    uint16_t shirtModel = 0;
    uint16_t pantsModel = 0;
    Color hairColor{0,0,0};
    Color pantsColor{0,0,0};

    MessageType type() const override { return MessageType::CreateGame; }
    explicit CreateGameDTO(const std::string& name) : CommandDTO(name) {}
};

struct JoinGameDTO : public CommandDTO {
    std::string characterName;
    std::string code;
    uint16_t hairModel = 0;
    uint16_t shirtModel = 0;
    uint16_t pantsModel = 0;
    Color hairColor{0,0,0};
    Color pantsColor{0,0,0};

    MessageType type() const override { return MessageType::JoinGame; }
    explicit JoinGameDTO(const std::string& name) : CommandDTO(name) {}
};

struct ResumeGameDTO : public CommandDTO {
    std::string gameId;

    MessageType type() const override { return MessageType::ResumeGame; }
    explicit ResumeGameDTO(const std::string& name) : CommandDTO(name) {}
};

struct MoveDTO : public CommandDTO {
    Direction dir{Direction::None};

    MessageType type() const override { return MessageType::Move; }
    explicit MoveDTO(const std::string& name): CommandDTO(name) {}
};

struct InteractDTO: public CommandDTO {
    Direction dir{Direction::None};

    MessageType type() const override { return MessageType::Interact; }
    explicit InteractDTO(const std::string& name) : CommandDTO(name) {}
};

struct DayOkDTO: public CommandDTO {
    explicit DayOkDTO(const std::string& name): CommandDTO(name) {}
    MessageType type() const override { return MessageType::DayOk; }
};

struct DayCancelDTO: public CommandDTO {
    explicit DayCancelDTO(const std::string& name): CommandDTO(name) {}
    MessageType type() const override { return MessageType::DayCancel; }
};

struct DonateDTO : public CommandDTO {
    DonationKind kind = DonationKind::Item;
    uint8_t slot = 0;
    uint32_t quantity = 0;
    uint32_t requestId = 0;

    MessageType type() const override { return MessageType::Donate; }
    explicit DonateDTO(const std::string& name) : CommandDTO(name) {}
};

struct ChatDTO : public CommandDTO {
    std::string text;

    MessageType type() const override { return MessageType::Chat; }
    explicit ChatDTO(const std::string& name) : CommandDTO(name) {}
};

struct UseItemDTO : public CommandDTO {
    uint8_t itemSlot;

    MessageType type() const override { return MessageType::UseItem; }
    explicit UseItemDTO(const std::string& name) : CommandDTO(name) {}
};

struct RequestMultiplayerCodeDTO : public CommandDTO {

    MessageType type() const override { return MessageType::MultiplayerCode; }
    explicit RequestMultiplayerCodeDTO(const std::string& name) : CommandDTO(name) {}
};

struct DisconnectDTO : public CommandDTO {

    MessageType type() const override { return MessageType::ExitGame; }
    explicit DisconnectDTO(const std::string& name) : CommandDTO(name) {}
};

struct SelectSlotDTO : public CommandDTO {
    uint8_t slot = 0;

    MessageType type() const override { return MessageType::SelectSlot; }
    explicit SelectSlotDTO(const std::string& name) : CommandDTO(name) {}
};

struct ItemTransferDTO: public CommandDTO {
    uint32_t chestId = 0;
    uint8_t slot = 0;
    uint16_t quantity = 0;

    MessageType type() const override { return MessageType::ItemTransfer; }
    explicit ItemTransferDTO(const std::string& name): CommandDTO(name) {}
};

struct SelectItemDTO: public CommandDTO {
    uint32_t chestId = 0;
    uint8_t slot = 0;
    uint16_t quantity = 0;

    MessageType type() const override { return MessageType::SelectItem; }
    explicit SelectItemDTO(const std::string& name): CommandDTO(name) {}
};

struct CloseChestDTO: public CommandDTO {
    MessageType type() const override { return MessageType::CloseChest; }
    explicit CloseChestDTO(const std::string& name): CommandDTO(name) {}
};

struct ListGamesDTO : public CommandDTO {

    MessageType type() const override { return MessageType::ListGames; }
    explicit ListGamesDTO(const std::string& name) : CommandDTO(name) {}
};

struct CheckCodeDTO : public CommandDTO {
    std::string code;

    MessageType type() const override { return MessageType::CheckCode; }
    explicit CheckCodeDTO(const std::string& name) : CommandDTO(name) {}
};
