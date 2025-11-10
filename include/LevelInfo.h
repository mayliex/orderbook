//
// Created by Ismail Ibragim on 04.11.2025.
//

#ifndef ORDER_BOOK_LEVELINFO_H
#define ORDER_BOOK_LEVELINFO_H
#include "Order.h"
#include "Using.h"

using LevelInfoOrderEntry = std::list<std::shared_ptr<Order>>::iterator;

class LevelInfo {
public:
    LevelInfo()
        : price_{0}, totalVolume_{0} {}

    LevelInfo(const Price price, const Volume volume)
        : price_{ price }, totalVolume_{ volume } {}

    Price GetPrice() const noexcept { return price_; }
    Volume GetTotalVolume() const noexcept { return totalVolume_; }
    void AddVolume(const Volume volume) noexcept { totalVolume_ += volume; }
    void RemoveVolume(const Volume volume) noexcept { totalVolume_ -= volume; }
    uint64_t GetOrderCount() const noexcept { return orders_.size(); }
    bool IsEmpty() const noexcept { return orders_.empty(); }
    OrderPointer GetFrontOrder() const noexcept { return orders_.front(); }
    void PopFrontOrder() noexcept { orders_.pop_front(); }
    LevelInfoOrderEntry AddOrder(const OrderPointer& order);
    void FillOrder(const OrderPointer& order, Volume volume);
    void DeleteOrder(LevelInfoOrderEntry order);

private:
    Price price_; // id of level
    Volume totalVolume_;
    OrderPointers orders_;
};

using LevelInfos = std::vector<LevelInfo>;

#endif //ORDER_BOOK_LEVELINFO_H