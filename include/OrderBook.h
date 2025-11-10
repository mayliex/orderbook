//
// Created by Ismail Ibragim on 04.11.2025.
//

#ifndef ORDER_BOOK_ORDERBOOK_H
#define ORDER_BOOK_ORDERBOOK_H
#include <map>

#include "Order.h"
#include "LevelInfo.h"
#include "OrderBookLevelInfos.h"
#include "OrderModify.h"
#include "Trade.h"

class OrderBook {
public:
    Trades AddOrder(OrderPointer order);
    void CancelOrder(OrderId id);
    Trades ModifyOrder(OrderModify order);
    std::size_t GetOrderCount();
    OrderbookLevelInfos GetLevelInfos();

private:

    // TODO: check if needed
    struct OrderEntry {
        OrderPointer order{ nullptr };
        LevelInfoOrderEntry iter;
    };

    std::unordered_map<OrderId, OrderEntry> ordersMap_;
    std::map<Price, LevelInfo, std::greater<>> asks_; // 100.1, 100.2, 100.3
    std::map<Price, LevelInfo, std::less<>> bids_; // 99.9, 99.8, 99.7

    bool CanMatch(const OrderPointer& order) const;
    Trades MatchOrders();
};

#endif //ORDER_BOOK_ORDERBOOK_H