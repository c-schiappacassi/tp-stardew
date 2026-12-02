#pragma once

#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "commerce/commerce_types.h"
#include "dtos/player_dtos.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

class MarketPrices;
struct FarmPrices;

class MerchantCatalog {
    MarketCatalogConfig config;
    const MarketPrices& prices;
    std::vector<RobinProductConfig> robinCatalog;
    std::mt19937 random;

    static std::optional<uint32_t> priceOf(const std::vector<ShopItemPrice>& prices, ItemId item);

public:
    MerchantCatalog(const MarketCatalogConfig& config, const MarketPrices& prices, uint32_t seed);

    void advanceDay();
    std::optional<uint32_t> buyingBasePrice(NpcId merchant, ItemId item) const;
    std::optional<uint32_t> mineralBasePrice(ItemId item) const;
    std::vector<ChatMessageData> messages(NpcId merchant, const FarmPrices& farmPrices) const;
};
