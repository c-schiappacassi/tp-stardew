#pragma once

#include <optional>
#include <stdexcept>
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


class ClientProtocol {
private:
    ProtocolBase base;

    Position receivePosition();
    static void writePosition(MessageBuffer& out, const Position& pos);

    static void writeColor(MessageBuffer& out, const Color& color);
    Color receiveColor();

    Stack receiveStack();
    std::optional<OpenChestData> receiveOpenChest();

    MineralData receiveMineralData();
    EnemySnapshot receiveEnemyData();
    ProjectileData receiveProjectileData();
    TrapData receiveTrapData();
    LootData receiveLootData();
    std::vector<LootData> receiveLoot();
    DungeonCombatData receiveCombatData();
    LevelData receiveLevelData();
    MineData receiveMineData();
    ZoneData receiveZoneData(Zone currentZone);

    GameInfoDTO receiveGameInfo();

    PlayerData receivePlayerData();
    PlayerDataLocal receivePlayerDataLocal();

    CropData receiveCropData();
    AnimalData receiveAnimalData();
    DecorData receiveDecorationData();
    FurnitureData receiveFurnitureData();
    std::vector<FurnitureData> receiveFurniture();
    InteriorData receiveInteriorData();
    NpcData receiveNpcData();
    InteriorBackgroundData receiveInteriorBackground();
    FarmData receiveFarmData();

    BackgroundData receiveBackgroundData();

public:
    explicit ClientProtocol(Socket&& socket);

    ClientProtocol(const ClientProtocol&) = delete;
    ClientProtocol& operator=(const ClientProtocol&) = delete;
    ClientProtocol(ClientProtocol&&) = default;
    ClientProtocol& operator=(ClientProtocol&&) = default;

    void shutdown();

    void send(const CommandDTO& dto);
    void send(const SelectSlotDTO& dto);
    void send(const ItemTransferDTO& dto);
    void send(const SelectItemDTO& dto);
    void send(const CloseChestDTO& dto);
    void send(const CreateGameDTO& dto);
    void send(const JoinGameDTO& dto);
    void send(const ResumeGameDTO& dto);
    void send(const MoveDTO& dto);
    void send(const InteractDTO& dto);
    void send(const DayOkDTO& dto);
    void send(const DayCancelDTO& dto);
    void send(const DonateDTO& dto);
    void send(const ChatDTO& dto);
    void send(const UseItemDTO& dto);
    void send(const RequestMultiplayerCodeDTO& dto);
    void send(const DisconnectDTO& dto);
    void send(const ListGamesDTO& dto);
    void send(const CheckCodeDTO& dto);

    void recv(ConstMapData& map);
    void recv(ServerStatus& status);
    void recv(qtStatus& status);
};
