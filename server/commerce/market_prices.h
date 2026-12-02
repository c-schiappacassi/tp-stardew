#pragma once

#include <optional>
#include <string>

#include "commerce/commerce_types.h"

class MarketPrices {
    MarketPricingConfig config;
    MarketDiscount discount = MarketDiscount::None;

public:
    static constexpr uint64_t PRICE_SCALE = 10000;

    explicit MarketPrices(const MarketPricingConfig& config);
    uint64_t buyingPrice(uint64_t basePrice) const;
    uint64_t sellingPrice(uint64_t basePrice) const;
    std::optional<uint64_t> scaledSalePrice(uint32_t basePrice, Quality quality) const;
    const std::array<uint16_t, 4>& qualitySalePercents() const;
    std::string discountDescription() const;
    bool hasDiscount() const;
    void scheduleDiscount();
    void finishDay();

    MarketDiscount discountState() const;
    void restoreDiscount(MarketDiscount saved);
};
