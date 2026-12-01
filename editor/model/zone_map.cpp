#include "zone_map.h"

#include <algorithm>
#include <vector>

namespace {
std::vector<TileOffset> occupiedAt(const PlacedElement& placed) {
    std::vector<TileOffset> tiles = ElementCatalog::infoOf(placed.element).occupied;
    for (TileOffset& tile: tiles) {
        tile.x += placed.x;
        tile.y += placed.y;
    }
    return tiles;
}

bool covers(const PlacedElement& placed, int tileX, int tileY) {
    const ElementInfo& info = ElementCatalog::infoOf(placed.element);
    return tileX >= placed.x && tileX < placed.x + info.tilesWidth && tileY >= placed.y &&
           tileY < placed.y + info.tilesHeight;
}

bool boxesOverlap(const PlacedElement& a, const PlacedElement& b) {
    const ElementInfo& first = ElementCatalog::infoOf(a.element);
    const ElementInfo& second = ElementCatalog::infoOf(b.element);
    return a.x < b.x + second.tilesWidth && b.x < a.x + first.tilesWidth &&
           a.y < b.y + second.tilesHeight + 1 && b.y < a.y + first.tilesHeight + 1;
}

std::vector<TileOffset> doorTilesOf(const PlacedElement& placed, const ElementInfo& info,
                                    const std::vector<TileOffset>& tiles) {
    std::vector<TileOffset> doorTiles;
    for (const TileOffset& tile: tiles) {
        const bool solid = std::any_of(
                info.blocked.begin(), info.blocked.end(), [&](const TileOffset& blocked) {
                    return blocked.x + placed.x == tile.x && blocked.y + placed.y == tile.y;
                });
        if (!solid) {
            doorTiles.push_back(tile);
        }
    }
    return doorTiles;
}

bool shareTile(const std::vector<TileOffset>& first, const std::vector<TileOffset>& second) {
    return std::any_of(first.begin(), first.end(), [&second](const TileOffset& a) {
        return std::any_of(second.begin(), second.end(),
                           [&a](const TileOffset& b) { return a.x == b.x && a.y == b.y; });
    });
}
}  // namespace

ZoneMap::ZoneMap(int width, int height, TileTextureId defaultFloor):
        width(width),
        height(height),
        floors(static_cast<std::size_t>(width * height), defaultFloor),
        locked(static_cast<std::size_t>(width * height), false) {}

int ZoneMap::getWidth() const { return width; }

int ZoneMap::getHeight() const { return height; }

bool ZoneMap::inBounds(int x, int y) const { return x >= 0 && x < width && y >= 0 && y < height; }

TileTextureId ZoneMap::getFloor(int x, int y) const {
    return floors[static_cast<std::size_t>(index(x, y))];
}

void ZoneMap::setFloor(int x, int y, TileTextureId floor) {
    if (inBounds(x, y) && !isLocked(x, y)) {
        floors[static_cast<std::size_t>(index(x, y))] = floor;
    }
}

bool ZoneMap::isLocked(int x, int y) const {
    return inBounds(x, y) && locked[static_cast<std::size_t>(index(x, y))];
}

void ZoneMap::lock(int x, int y) {
    if (inBounds(x, y)) {
        locked[static_cast<std::size_t>(index(x, y))] = true;
    }
}

const std::vector<PlacedElement>& ZoneMap::getElements() const { return elements; }

bool ZoneMap::canPlace(ElementId element, int x, int y) const {
    if (!fitsInBounds(element, x, y)) {
        return false;
    }

    if (element.kind == ElementKind::Wall) {
        return true;
    }

    const PlacedElement candidate{element, x, y};
    if (ElementCatalog::infoOf(element).onWall) {
        return canPlaceOnWall(candidate);
    }
    return canPlaceOnGround(candidate);
}

bool ZoneMap::fitsInBounds(ElementId element, int x, int y) const {
    const ElementInfo& info = ElementCatalog::infoOf(element);
    return inBounds(x, y) && inBounds(x + info.tilesWidth - 1, y + info.tilesHeight - 1);
}

bool ZoneMap::canPlaceOnWall(const PlacedElement& candidate) const {
    const std::vector<TileOffset> tiles = occupiedAt(candidate);
    const bool allWalls = std::all_of(tiles.begin(), tiles.end(), [this](const TileOffset& tile) {
        return isWall(tile.x, tile.y);
    });
    return allWalls &&
           std::none_of(elements.begin(), elements.end(), [&](const PlacedElement& other) {
               return ElementCatalog::infoOf(other.element).onWall &&
                      boxesOverlap(candidate, other) && shareTile(tiles, occupiedAt(other));
           });
}

bool ZoneMap::canPlaceOnGround(const PlacedElement& candidate) const {
    const ElementInfo& info = ElementCatalog::infoOf(candidate.element);
    const std::vector<TileOffset> tiles = occupiedAt(candidate);
    const std::vector<TileOffset> doorTiles = doorTilesOf(candidate, info, tiles);
    const bool isPortal = candidate.element.kind == ElementKind::Portal;
    if (!std::all_of(tiles.begin(), tiles.end(),
                     [this](const TileOffset& tile) { return inBounds(tile.x, tile.y); })) {
        return false;
    }
    const std::vector<TileOffset>& lockable = isPortal ? doorTiles : tiles;
    if (std::any_of(lockable.begin(), lockable.end(),
                    [this](const TileOffset& tile) { return isLocked(tile.x, tile.y); })) {
        return false;
    }

    return std::none_of(elements.begin(), elements.end(), [&](const PlacedElement& other) {
        if (isPortal && other.element.kind == ElementKind::Wall) {
            return false;
        }
        const bool onlyDoors = isPortal && isFixed(other);
        return boxesOverlap(candidate, other) &&
               shareTile(onlyDoors ? doorTiles : tiles, occupiedAt(other));
    });
}

bool ZoneMap::place(ElementId element, int x, int y) {
    if (!canPlace(element, x, y)) {
        return false;
    }
    elements.push_back({element, x, y});
    return true;
}

std::optional<PlacedElement> ZoneMap::elementAt(int x, int y) const {
    for (int i = static_cast<int>(elements.size()) - 1; i >= 0; --i) {
        const PlacedElement& placed = elements[static_cast<std::size_t>(i)];
        if (!isFixed(placed) && covers(placed, x, y)) {
            return elements[static_cast<std::size_t>(i)];
        }
    }
    return std::nullopt;
}

bool ZoneMap::removeAt(int x, int y) {
    for (int i = static_cast<int>(elements.size()) - 1; i >= 0; --i) {
        const PlacedElement& placed = elements[static_cast<std::size_t>(i)];
        if (!isFixed(placed) && covers(placed, x, y)) {
            elements.erase(elements.begin() + i);
            return true;
        }
    }
    return false;
}

const std::map<std::string, std::pair<int, int>>& ZoneMap::getFixedDoors() const {
    return fixedDoors;
}

void ZoneMap::setFixedDoor(const std::string& key, int x, int y) { fixedDoors[key] = {x, y}; }

bool ZoneMap::isFixed(const PlacedElement& placed) const {
    if (placed.element.kind == ElementKind::Wall) {
        return true;
    }
    if (placed.element.kind == ElementKind::Portal ||
        ElementCatalog::infoOf(placed.element).onWall) {
        return false;
    }
    const std::vector<TileOffset> tiles = occupiedAt(placed);
    return std::any_of(tiles.begin(), tiles.end(),
                       [this](const TileOffset& tile) { return isLocked(tile.x, tile.y); });
}

int ZoneMap::index(int x, int y) const { return y * width + x; }

bool ZoneMap::isWall(int x, int y) const {
    if (!isLocked(x, y)) {
        return false;
    }
    if (getFloor(x, y) != TileTextureId::DungeonVoid) {
        return true;
    }
    return std::any_of(elements.begin(), elements.end(), [&](const PlacedElement& placed) {
        return placed.element.kind == ElementKind::Wall && covers(placed, x, y);
    });
}
