#pragma once

class FarmManager;
class InteriorRooms;
class EntityIdGenerator;
struct PersistenceDTO;

class WorldPersistence {
private:
    FarmManager& farm;
    InteriorRooms& interiors;
    EntityIdGenerator& entityIds;

public:
    WorldPersistence(FarmManager& farm, InteriorRooms& interiors, EntityIdGenerator& ids);
    void restoreFarm(const PersistenceDTO& saved);
    void saveFarmAndStorage(PersistenceDTO& saved) const;
};
