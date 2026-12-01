#pragma once

#include <cstddef>
#include <limits>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "dtos/combat_dtos.h"
#include "dtos/command_dtos.h"
#include "dtos/farm_dtos.h"
#include "dtos/furniture_dtos.h"
#include "dtos/game_dtos.h"
#include "dtos/interior_dtos.h"
#include "dtos/inventory_dtos.h"
#include "dtos/loot_dtos.h"
#include "dtos/map_dtos.h"
#include "dtos/mine_dtos.h"
#include "dtos/player_dtos.h"
#include "dtos/response_dtos.h"
#include "dtos/zone_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_base.h"
#include "protocol_types.h"
#include "socket.h"


class ServerProtocol {
private:
    static constexpr size_t MAX_U8 = std::numeric_limits<uint8_t>::max();
    static constexpr size_t MAX_U16 = std::numeric_limits<uint16_t>::max();

    static constexpr uint8_t BUNDLE_COUNT = 5;

    static void requireCommunity(bool condition, const char* message);
    static void validateDonationKind(DonationKind kind);
    static void validateCount(size_t count, size_t limit, const char* what);
    static void validateFarmCounts(const FarmData& farm);
    static void validatePosition(const Position& pos);
    static void validateOpenChest(const OpenChestData& chest, const ZoneData& zone);
    static void validateLoot(const std::vector<LootData>& loot);
    static void validateCombat(const DungeonCombatData& combat);
    static bool hasMatchingZoneData(const PlayerDataLocal& data);
    static void validateStatus(const ServerStatus& status);

    ProtocolBase base;

    Position receivePosition();
    static void writePosition(MessageBuffer& out, const Position& pos);

    Color receiveColor();
    static void writeColor(MessageBuffer& out, const Color& color);

    Direction receiveDirection();

    static void writeStack(MessageBuffer& out, const Stack& stack);
    static void writeOpenChest(MessageBuffer& out, const std::optional<OpenChestData>& chest);
    static void writeMineralData(MessageBuffer& out, const MineralData& mineral);
    static void writeLootData(MessageBuffer& out, const std::vector<LootData>& loot);
    static void writeCombatData(MessageBuffer& out, const DungeonCombatData& combat);
    static void writeLevelData(MessageBuffer& out, const LevelData& level);
    static void writeMineData(MessageBuffer& out, const MineData& mine);
    static void writeCropData(MessageBuffer& out, const CropData& crop);
    static void writeAnimalData(MessageBuffer& out, const AnimalData& animal);
    static void writeFurnitureData(MessageBuffer& out, const FurnitureData& f);
    static void writeBackgroundData(MessageBuffer& out, const BackgroundData& bg);
    static void writeFarmData(MessageBuffer& out, const FarmData& farm);
    void writeZoneData(MessageBuffer& out, Zone currentZone, const ZoneData& zoneData);
    static void writeGameInfo(MessageBuffer& out, const GameInfoDTO& info);
    static void writePlayerData(MessageBuffer& out, const PlayerData& data);
    void writePlayerDataLocal(MessageBuffer& out, const PlayerDataLocal& localData);

public:
    explicit ServerProtocol(Socket&& socket);

    ServerProtocol(const ServerProtocol&) = delete;
    ServerProtocol& operator=(const ServerProtocol&) = delete;
    ServerProtocol(ServerProtocol&&) = default;
    ServerProtocol& operator=(ServerProtocol&&) = default;

    void shutdown();

    MessageType receiveType();
    SelectSlotDTO receiveSelectSlot();
    ItemTransferDTO receiveItemTransfer();
    SelectItemDTO receiveSelectItem();
    CloseChestDTO receiveCloseChest();
    CreateGameDTO receiveCreateGame();
    JoinGameDTO receiveJoinGame();
    ResumeGameDTO receiveResumeGame();
    MoveDTO receiveMove();
    InteractDTO receiveInteract();
    DayOkDTO receiveDayOk();
    DayCancelDTO receiveDayCancel();
    DonateDTO receiveDonate();
    ChatDTO receiveChat();
    UseItemDTO receiveUseItem();
    RequestMultiplayerCodeDTO receiveRequestMultiplayerCode();
    DisconnectDTO receiveDisconnect();
    ListGamesDTO receiveListGames();
    CheckCodeDTO receiveCheckCode();

    void sendStatus(const ServerStatus& status);
    void sendConstMap(const ConstMapData& map);
    void sendQtStatus(const qtStatus& status);
};
