#include "market_prices.h"

#include <stdexcept>
#include <string>

#include "server_constants.h"

MarketPrices::MarketPrices(const MarketPricingConfig& config): config(config) {}

uint64_t MarketPrices::buyingPrice(uint64_t basePrice) const {
    if (hasDiscount()) {
        return basePrice * config.discountBuyPercent / 100;
    }
    return basePrice;
}

uint64_t MarketPrices::sellingPrice(uint64_t basePrice) const {
    if (hasDiscount()) {
        return basePrice * config.discountSellPercent / 100;
    }
    return basePrice;
}

std::optional<uint64_t> MarketPrices::scaledSalePrice(uint32_t basePrice, Quality quality) const {
    if (quality > Quality::Perfect)
        return std::nullopt;

    const auto qualityPercent =
            quality < Quality::Good ?
                    100 :
                    config.qualitySalePercents.at(static_cast<unsigned>(quality) -
                                                  static_cast<unsigned>(Quality::Good));
    const auto discountPercent = hasDiscount() ? config.discountSellPercent : 100;
    return static_cast<uint64_t>(basePrice) * qualityPercent * discountPercent;
}

const std::array<uint16_t, 4>& MarketPrices::qualitySalePercents() const {
    return config.qualitySalePercents;
}

std::string MarketPrices::discountDescription() const {
    return "Community reward active today: buy at " + std::to_string(config.discountBuyPercent) +
           "% and sell at " + std::to_string(config.discountSellPercent) + "%.";
}

bool MarketPrices::hasDiscount() const { return discount == MarketDiscount::Active; }

void MarketPrices::scheduleDiscount() { discount = MarketDiscount::Pending; }

void MarketPrices::finishDay() {
    if (discount == MarketDiscount::Pending) {
        discount = MarketDiscount::Active;
    } else {
        discount = MarketDiscount::None;
    }
}

MarketDiscount MarketPrices::discountState() const { return discount; }

void MarketPrices::restoreDiscount(MarketDiscount saved) {
    switch (saved) {
        case MarketDiscount::None:
        case MarketDiscount::Pending:
        case MarketDiscount::Active:
            discount = saved;
            return;
    }
    throw std::invalid_argument(server_constants::INVALID_SAVED_MARKET_DISCOUNT);
}
