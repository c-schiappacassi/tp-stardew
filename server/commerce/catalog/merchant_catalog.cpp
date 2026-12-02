#include "merchant_catalog.h"

#include <algorithm>
#include <iterator>
#include <set>
#include <stdexcept>

#include "commerce/market_prices.h"
#include "commerce/shop_products.h"
#include "farm/decorations/decoration_items.h"
#include "farm/farm_types.h"

#include "server_constants.h"

std::optional<uint32_t> MerchantCatalog::priceOf(const std::vector<ShopItemPrice>& prices,
                                                 ItemId item) {
    const auto found = std::find_if(prices.begin(), prices.end(),
                                    [item](const auto& entry) { return entry.item == item; });
    if (found == prices.end())
        return std::nullopt;
    return found->price;
}

void RobinShopConfig::validate() const {
    std::set<ItemId> registered;
    std::size_t rotating = 0;
    for (const auto& product: products) {
        if (!registered.insert(product.item).second ||
            (product.item != ItemId::Chest && !decoration_items::isDecoration(product.item))) {
            throw std::invalid_argument(server_constants::INVALID_ROBIN_CATALOG);
        }
        if (product.rotates)
            ++rotating;
    }
    if (dailyRotationCount > rotating) {
        throw std::invalid_argument(server_constants::ROBIN_ROTATION_EXCEEDS_THE_CATALOG_SIZE);
    }
}

MerchantCatalog::MerchantCatalog(const MarketCatalogConfig& config, const MarketPrices& prices,
                                 uint32_t seed):
        config(config), prices(prices), random(seed) {
    config.robin.validate();
    advanceDay();
}

void MerchantCatalog::advanceDay() {
    robinCatalog.clear();
    std::vector<RobinProductConfig> rotating;
    for (const auto& product: config.robin.products) {
        if (product.rotates)
            rotating.push_back(product);
        else
            robinCatalog.push_back(product);
    }
    std::shuffle(rotating.begin(), rotating.end(), random);
    robinCatalog.insert(robinCatalog.end(), rotating.begin(),
                        rotating.begin() + config.robin.dailyRotationCount);
}

std::optional<uint32_t> MerchantCatalog::buyingBasePrice(NpcId merchant, ItemId item) const {
    if (merchant == NpcId::Pierre)
        return priceOf(config.seeds, item);
    if (merchant == NpcId::Robin) {
        const auto found =
                std::find_if(std::begin(robinCatalog), std::end(robinCatalog),
                             [item](const auto& product) { return product.item == item; });
        if (found != std::end(robinCatalog))
            return found->price;
    }
    return std::nullopt;
}

std::optional<uint32_t> MerchantCatalog::mineralBasePrice(ItemId item) const {
    return priceOf(config.minerals, item);
}

std::vector<ChatMessageData> MerchantCatalog::messages(NpcId merchant,
                                                       const FarmPrices& farmPrices) const {
    const std::string name{shop_products::merchantName(merchant)};
    std::vector<ChatMessageData> messages{{name, server_constants::CATALOG_UNIT_PRICES_IN_GOLD}};
    if (prices.hasDiscount())
        messages.push_back({name, prices.discountDescription()});
    const auto add = [&](std::string_view product, uint32_t price, bool buys) {
        auto prefix = server_constants::SELLING_PREFIX;
        uint64_t unitPrice;
        if (buys) {
            prefix = server_constants::BUYING_PREFIX;
            unitPrice = prices.sellingPrice(price);
        } else {
            unitPrice = prices.buyingPrice(price);
        }
        messages.push_back({name, std::string(prefix) + std::string(product) +
                                          server_constants::COLON_SPACE +
                                          std::to_string(unitPrice)});
    };
    if (merchant == NpcId::Robin) {
        for (const auto& entry: robinCatalog)
            add(shop_products::name(entry.item), entry.price, false);
    } else if (merchant == NpcId::Clint) {
        for (const auto& entry: config.minerals)
            add(shop_products::name(entry.item), entry.price, true);
    } else if (merchant == NpcId::Pierre) {
        for (const auto& entry: config.seeds)
            add(shop_products::name(entry.item), entry.price, false);
        for (const auto& product: farmPrices.products)
            add(shop_products::name(product.item), product.basePrice, true);
    } else if (merchant == NpcId::Marnie) {
        for (const auto& animal: farmPrices.animals) {
            auto product = server_constants::CHICKEN;
            if (animal.species == AnimalSpecies::Cow) {
                product = server_constants::COW;
            }
            add(product, animal.basePrice, false);
            add(product, animal.basePrice, true);
        }
    }
    if (merchant == NpcId::Pierre || merchant == NpcId::Clint) {
        const auto& rates = prices.qualitySalePercents();
        messages.push_back({name, "Quality prices: good " + std::to_string(rates[0]) +
                                          "%, excellent " + std::to_string(rates[1]) + "%."});
        messages.push_back({name, "Incredible " + std::to_string(rates[2]) + "%, perfect " +
                                          std::to_string(rates[3]) + "%."});
    }
    return messages;
}
