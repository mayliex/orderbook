//
// Created by Ismail Ibragim on 05.11.2025.
//

#ifndef ORDER_BOOK_TRADE_H
#define ORDER_BOOK_TRADE_H

#include <vector>

#include "TradeInfo.h"

class Trade {
public:
    Trade(const TradeInfo& sellTrade, const TradeInfo& buyTrade)
        : sellTrade_{ sellTrade }, buyTrade_{ buyTrade } {}

    const TradeInfo& GetSellTrade() const { return sellTrade_; }
    const TradeInfo& GetBuyTrade() const { return buyTrade_; }

private:
    TradeInfo sellTrade_;
    TradeInfo buyTrade_;
};

using Trades = std::vector<Trade>;

#endif //ORDER_BOOK_TRADE_H