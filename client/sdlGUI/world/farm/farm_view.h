#pragma once

#include <cstdint>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../../draw_helpers.h"
#include "../../sync_views.h"
#include "../background/background_zone_view.h"
#include "../background/furniture_views.h"
#include "../background/item_view.h"
#include "../effects/sounds/tilled_sound.h"
#include "../effects/triggers/soil_trigger.h"
#include "../lighting.h"

#include "animal_view.h"
#include "crop_view.h"

class FarmView: public BackgroundZoneView {
private:
    std::unordered_map<uint32_t, CropView> crops;
    std::unordered_map<uint32_t, AnimalView> animals;
    std::vector<TileView> soil;
    FurnitureViews furniture;
    SoundEmitter sfx;
    SoilTrigger soil_trigger;

    const Sprite& dry_soil;
    const Sprite& wet_soil;

    static std::pair<int, int> cell_of(const Position& base);

protected:
    void collect_entities(const RenderInfo& ctx, std::vector<Drawable>& out,
                          uint64_t& tie) override;
    void draw_floor_overlay(const RenderInfo& ctx) override;
    SDL_Color ambient_light(const RenderInfo& ctx) override;

public:
    FarmView(const BackgroundData& data, AssetManager& assets);
    void update(const FarmData& data);
    void update_zone(const ZoneData& data) override;
};
