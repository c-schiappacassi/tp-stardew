#include "community_bundle.h"

#include <algorithm>
#include <iterator>

#include "server_constants.h"

bool community_bundle::acceptsQuality(ItemId item, Quality quality, Quality cropMinQuality) {
    const auto bundle = forItem(item);
    if (!bundle)
        return false;
    return quality <= Quality::Perfect &&
           (*bundle != CommunityBundle::Crops || quality >= cropMinQuality);
}

std::string_view community_bundle::name(CommunityBundle bundle) {
    switch (bundle) {
        case CommunityBundle::Crops:
            return server_constants::CROPS;
        case CommunityBundle::Metals:
            return server_constants::METALS;
        case CommunityBundle::Animals:
            return server_constants::ANIMALS;
        case CommunityBundle::Combat:
            return server_constants::COMBAT;
        case CommunityBundle::Money:
            return server_constants::MONEY;
    }
    return server_constants::UNKNOWN;
}

std::optional<CommunityBundle> community_bundle::fromName(std::string_view text) {
    const auto found = std::find_if(std::begin(all), std::end(all),
                                    [text](auto bundle) { return name(bundle) == text; });
    if (found == std::end(all))
        return std::nullopt;
    return *found;
}

std::optional<CommunityBundle> community_bundle::forItem(ItemId item) {
    switch (item) {
        case ItemId::Strawberry:
        case ItemId::Scallion:
        case ItemId::Potato:
        case ItemId::Pumpkin:
            return CommunityBundle::Crops;
        case ItemId::Coal:
        case ItemId::Lapis:
        case ItemId::Silver:
        case ItemId::Gold:
            return CommunityBundle::Metals;
        case ItemId::Milk:
        case ItemId::Egg:
            return CommunityBundle::Animals;
        default:
            return std::nullopt;
    }
}
