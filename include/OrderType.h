//
// Created by Ismail Ibragim on 05.11.2025.
//

#ifndef ORDER_BOOK_ORDERTYPE_H
#define ORDER_BOOK_ORDERTYPE_H

enum class OrderType
{
    GoodTillCancel,
    FillAndKill,
    FillOrKill, // if it can't match in orderbook it will be discarded
    GoodForDay,
    Market,
};

#endif //ORDER_BOOK_ORDERTYPE_H