//
// Created by Ismail Ibragim on 09.11.2025.
//

#ifndef ORDER_BOOK_ORDERMODIFY_H
#define ORDER_BOOK_ORDERMODIFY_H

#include "Using.h"
#include "Side.h"
#include "Order.h"

class OrderModify
{
public:
    OrderModify(OrderId orderId, Side side, Price price, Volume volume)
        : orderId_{ orderId }, price_{ price }, side_{ side }, volume_{ volume } {}

    OrderId GetOrderId() const { return orderId_; }
    Price GetPrice() const { return price_; }
    Side GetSide() const { return side_; }
    Volume GetVolume() const { return volume_; }

    OrderPointer ToOrderPointer(OrderType type) const
    {
        return std::make_shared<Order>(GetOrderId(), GetSide(), type, GetPrice(), GetVolume());
    }

private:
    OrderId orderId_;
    Price price_;
    Side side_;
    Volume volume_;
};

#endif //ORDER_BOOK_ORDERMODIFY_H