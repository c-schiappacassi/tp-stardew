#include "zone_view.h"

void ZoneView::update_zone(const ZoneData&) {}

SDL_Color ZoneView::ambient_light(const RenderInfo&) { return lighting::DAYLIGHT; }

std::optional<SDL2pp::Point> ZoneView::world_size() const { return std::nullopt; }

ZoneView::~ZoneView() = default;
