#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "protocol_types.h"

enum class TradeStatus {
    Completed,
    UnknownAnimal,
    UnavailableProduct,
    InsufficientGold,
    FarmFull,
    InventoryFull,
    GoldLimit,
    MissingAnimals,
    UnknownQuality,
    MissingItems,
    Rejected
};

struct TradeResult {
    TradeStatus status;
    uint32_t gold = 0;
};

struct RobinProductConfig {
    ItemId item;
    uint32_t price;
    bool rotates;
};

struct RobinShopConfig {
    uint8_t dailyRotationCount{};
    std::vector<RobinProductConfig> products;

    void validate() const;
};

struct ShopItemPrice {
    ItemId item;
    uint32_t price;
};

struct MarketPricingConfig {
    uint8_t discountBuyPercent{};
    uint16_t discountSellPercent{};
    std::array<uint16_t, 4> qualitySalePercents{};
};

struct MarketCatalogConfig {
    RobinShopConfig robin;
    std::vector<ShopItemPrice> seeds;
    std::vector<ShopItemPrice> minerals;
};

struct MarketConfig {
    MarketPricingConfig pricing;
    MarketCatalogConfig catalog;
};
