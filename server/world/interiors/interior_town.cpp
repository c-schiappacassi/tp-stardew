#include "interior_town.h"

#include <algorithm>
#include <cmath>

#include "player/queries/player_snapshot.h"


InteriorTown::InteriorTown(const InteriorLayout& layout, const CollisionBox& playerBox):
        Interior(layout, playerBox) {}

std::optional<NpcData> InteriorTown::nearbyMerchant(const PlayerSnapshot& player,
                                                    Direction direction,
                                                    uint16_t merchantRange) const {
    const auto& background = backgroundData();
    if (!player.canAct() || direction > Direction::Right || !background.interior ||
        !background.interior->npc)
        return std::nullopt;
    const auto& npc = *background.interior->npc;
    if (!player.canReach(npc.pos, merchantRange))
        return std::nullopt;
    const auto& origin = player.getPosition();
    const int dx = npc.pos.getX() - origin.getX();
    const int dy = npc.pos.getY() - origin.getY();
    const bool facing = direction == Direction::None ||
                        (direction == Direction::Up && dy < 0 && std::abs(dx) <= -dy) ||
                        (direction == Direction::Down && dy > 0 && std::abs(dx) <= dy) ||
                        (direction == Direction::Left && dx < 0 && std::abs(dy) <= -dx) ||
                        (direction == Direction::Right && dx > 0 && std::abs(dy) <= dx);
    if (!facing)
        return std::nullopt;
    const int steps = std::max(std::abs(dx), std::abs(dy));
    Position previous{origin.getX(), origin.getY() - 1};
    const auto& terrain = space.getMap();
    for (int step = 0; step <= steps; ++step) {
        const Position point{origin.getX() + dx * step / std::max(1, steps),
                             origin.getY() - 1 + dy * step / std::max(1, steps)};
        if (!terrain.isWalkable(point) ||
            !terrain.isWalkable(Position{point.getX(), previous.getY()}) ||
            !terrain.isWalkable(Position{previous.getX(), point.getY()}))
            return std::nullopt;
        previous = point;
    }
    return npc;
}
