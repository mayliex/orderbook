//
// Created by Ismail Ibragim on 05.11.2025.
//

#ifndef ORDER_BOOK_TRADEINFO_H
#define ORDER_BOOK_TRADEINFO_H

#include "Using.h"

struct TradeInfo
{
    OrderId orderId_;
    Price price_;
    Volume volume_;
};

#endif //ORDER_BOOK_TRADEINFO_H