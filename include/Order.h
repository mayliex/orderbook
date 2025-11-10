//
// Created by Ismail Ibragim on 04.11.2025.
//

#ifndef ORDER_BOOK_ORDER_H
#define ORDER_BOOK_ORDER_H
#include <list>

#include "OrderType.h"
#include "Using.h"
#include "Side.h"

class Order {
public:
    Order(OrderId id, Side side, OrderType type, double price, Volume volume)
       : id_{ id }, side_{ side }, type_{ type }, price_{ price }, initialVolume_{ volume }, remainingVolume_{volume} {}

    OrderId GetId() const noexcept { return id_; }
    Side GetSide() const noexcept { return side_; }
    OrderType GetOrderType() const noexcept { return type_; }
    Price GetPrice() const noexcept { return price_; }
    Volume GetInitialVolume() const noexcept { return initialVolume_; }
    Volume GetRemainingVolume() const noexcept { return remainingVolume_; }
    void SetVolume(Volume volume) noexcept { initialVolume_ = volume; remainingVolume_ = volume; }
    bool IsFilled() const { return GetRemainingVolume() == 0; }

    void Fill(Volume volume);

private:
    OrderId id_;
    Side side_;
    OrderType type_;
    Price price_;
    Volume initialVolume_;
    Volume remainingVolume_;
};

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;

#endif //ORDER_BOOK_ORDER_H