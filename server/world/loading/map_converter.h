#ifndef SERVER_WORLD_LOADING_MAP_CONVERTER_H
#define SERVER_WORLD_LOADING_MAP_CONVERTER_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/map/map_data.h"

#include "world_loading_types.h"

class MapConverter {
public:
    WorldSetup convert(const MapData& data, uint8_t worldId,
                       const InteriorTemplates& interiors = {}) const;
    ConstMapData convertVisuals(const MapData& data) const;

private:
    static BackgroundData convertVisualZone(const EditorZoneData& zone, const std::string& name);
    static ZoneMap convertTerrain(const EditorZoneData& zone, const std::string& name);
    static Position convertPosition(const ZoneMap& terrain, const TilePosition& tile,
                                    const std::string& field);
    static Position findSpawn(const ZoneMap& terrain);
    static std::vector<Position> extraDoorTiles(const ZoneMap& terrain,
                                                const std::vector<TilePosition>& doors,
                                                const std::string& field);
    static std::vector<Position> extraDoors(const ZoneMap& terrain,
                                            const EditorBuildingData& building,
                                            const std::string& field);
    static FarmLayout convertFarm(const EditorZoneData& zone);
    static InteriorId townInteriorId(int buildingId);
    static TownConfig convertTown(const EditorZoneData& zone, const InteriorTemplates& interiors);
    static DungeonRoomLayout convertRoom(const EditorZoneData& zone, uint8_t level);
};

#endif
