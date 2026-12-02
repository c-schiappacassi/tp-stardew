#include "market_prices.h"

#include <stdexcept>

#include "server_constants.h"

uint64_t MarketPrices::buyingPrice(uint64_t basePrice) const {
    if (hasDiscount()) {
        return basePrice / 2;
    }
    return basePrice;
}

uint64_t MarketPrices::sellingPrice(uint64_t basePrice) const {
    if (hasDiscount()) {
        return basePrice * 2;
    }
    return basePrice;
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
