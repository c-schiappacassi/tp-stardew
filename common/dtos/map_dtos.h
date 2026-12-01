#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "../position.h"
#include "../protocol_types.h"

struct TileData {
    Position pos{0, 0};
    TileTextureId id = TileTextureId::Grass;
};

struct StaticFurnitureData {
    Position pos{0, 0};
    FurnitureId id = FurnitureId::Chair;
    Direction dir = Direction::None;
};

struct DecorData {
    Position pos{0, 0};
    DecorId id = DecorId::MapleTree;
};

struct FramePieceData {
    Position pos{0, 0};
    FramePieceId id = FramePieceId::StoneCliftTop;
};

struct BuildingData {
    Position pos{0, 0};
    BuildingId id = BuildingId::FarmHouse;
};

struct PortalData {
    Position pos{0, 0};
    PortalId id = PortalId::FarmToMine;
};

struct NpcData {
    Position pos{0, 0};
    NpcId id = NpcId::Marnie;
};

struct InteriorBackgroundData {
    Position pos{0, 0};
    InteriorId interior_id = InteriorId::PlayerHouse;
    std::optional<NpcData> npc;
};

struct BackgroundData {
    std::vector<TileData> floor;
    std::vector<DecorData> decor;
    std::vector<FramePieceData> frame;
    std::vector<BuildingData> buildings;
    std::vector<StaticFurnitureData> furniture;
    std::vector<PortalData> portals;
    std::optional<InteriorBackgroundData> interior;
};

struct ConstMapData {
    BackgroundData farm;
    std::vector<BackgroundData> levels;
    std::vector<BackgroundData> farm_houses;
    BackgroundData pierres;
    BackgroundData robins;
    BackgroundData clints;
    BackgroundData marnies;
    BackgroundData community_center;
    BackgroundData town;
};
