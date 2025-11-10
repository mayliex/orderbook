//
// Created by Ismail Ibragim on 04.11.2025.
//

#include "../include/Order.h"
#include "../include/OrderBook.h"

#include <cassert>

#include "../include/OrderModify.h"

Trades OrderBook::AddOrder(OrderPointer order) {
    if (!ordersMap_.contains(order->GetId())) return {};

    if (order->GetOrderType() == OrderType::FillOrKill && !CanMatch(order)) return {};

    auto levelInfo = LevelInfo(order->GetPrice(), order->GetRemainingVolume());

    if (order->GetSide() == Side::Buy) {
        bids_[order->GetPrice()] = levelInfo;
    } else {
        asks_[order->GetPrice()] = levelInfo;
    }

    ordersMap_[order->GetId()] = OrderEntry{order, levelInfo.AddOrder(order)};

    return MatchOrders();
}

void OrderBook::CancelOrder(OrderId id) {
    if (!ordersMap_.contains(id)) return;

    auto [order, iter] = ordersMap_.at(id);
    Price price = order->GetPrice();

    if (order->GetSide() == Side::Buy) {
        auto& bids = bids_.at(price);
        bids.DeleteOrder(iter);
        if (bids.IsEmpty()) bids_.erase(price);
    } else {
        auto& asks = asks_.at(price);
        asks.DeleteOrder(iter);
        if (asks.IsEmpty()) asks_.erase(order->GetPrice());
    }

    ordersMap_.erase(id);
}

Trades OrderBook::ModifyOrder(OrderModify order) {
    if (!ordersMap_.contains(order.GetOrderId())) return{};

    auto [existingOrder, _] = ordersMap_.at(order.GetOrderId());
    CancelOrder(order.GetOrderId());
    // TODO: why we getting order type of existing order ? Should order type also change ?
    return AddOrder(order.ToOrderPointer(existingOrder->GetOrderType()));
}

std::size_t OrderBook::GetOrderCount() { return ordersMap_.size(); }

OrderbookLevelInfos OrderBook::GetLevelInfos() {
    LevelInfos bidLevelInfos, askLevelInfos;
    bidLevelInfos.reserve(ordersMap_.size());
    askLevelInfos.reserve(ordersMap_.size());

    for (const auto& [_, bidLevelInfo] : bids_) {
        bidLevelInfos.push_back(bidLevelInfo);
    }

    for (const auto& [_, askLevelInfo] : asks_) {
        askLevelInfos.push_back(askLevelInfo);
    }

    return { bidLevelInfos, askLevelInfos };
}

bool OrderBook::CanMatch(const OrderPointer& order) const {
    switch (order->GetSide()) {
        case Side::Buy: {
            if (asks_.empty()) return false;
            auto const [lowestAskPrice, asks] = *asks_.begin();
            return order->GetPrice() >= lowestAskPrice && asks.GetTotalVolume() >= order->GetRemainingVolume();
        }
        case Side::Sell: {
            if (bids_.empty()) return false;
            auto const [highestBidPrice, bids] = *bids_.begin();
            return order->GetPrice() <= highestBidPrice && bids.GetTotalVolume() >= order->GetRemainingVolume();
        }
        default: return false;
    }
}

Trades OrderBook::MatchOrders() {
    Trades trades;
    trades.reserve(INT8_MAX);

    while (true) {
        if (asks_.empty() || bids_.empty()) break;

        auto& [askPrice, asks] = *asks_.begin();
        auto& [bidPrice, bids] = *bids_.begin();

        if (bidPrice < askPrice) break;

        while (asks.GetOrderCount() && bids.GetOrderCount()) {
            OrderPointer ask = asks.GetFrontOrder();
            OrderPointer bid = bids.GetFrontOrder();

            Volume volume = std::min(ask->GetRemainingVolume(), bid->GetRemainingVolume());

            // TODO: check on adding to order book also ?
            // if (ask->GetOrderType() == OrderType::FillOrKill && ask->GetRemainingVolume() < bids.GetTotalVolume()) {
            //     asks.DeleteOrder(ask);
            //     continue;
            // }
            //
            // if (bid->GetOrderType() == OrderType::FillOrKill && bid->GetRemainingVolume() < asks.GetTotalVolume()) {
            //     bids.DeleteOrder(bid);
            //     continue;
            // }

            asks.FillOrder(ask, volume);
            bids.FillOrder(bid, volume);

            if (ask->IsFilled()) {
                asks.PopFrontOrder();
            }

            if (bid->IsFilled()) {
                bids.PopFrontOrder();
            }

            // if price level is executed remove from map
            if (asks.GetOrderCount()) asks_.erase(askPrice);
            if (bids.GetOrderCount()) bids_.erase(bidPrice);

            trades.push_back(Trade{
                // TODO: should be price of ask ???
                TradeInfo{ask->GetId(), ask->GetPrice(), volume},
                TradeInfo{bid->GetId(), bid->GetPrice(), volume}
            });
        }
    };

    return trades;
}
