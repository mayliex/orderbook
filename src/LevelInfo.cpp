//
// Created by Ismail Ibragim on 07.11.2025.
//

#include "../include/LevelInfo.h"

LevelInfoOrderEntry LevelInfo::AddOrder(const OrderPointer& order) {
    totalVolume_ += order->GetRemainingVolume();
    orders_.push_back(order);
    return orders_.end();
}

void LevelInfo::FillOrder(const OrderPointer& order, const Volume volume) {
    totalVolume_ -= volume;
    order->Fill(volume);
}

// LevelInfo::DeleteOrder O(1)
void LevelInfo::DeleteOrder(const LevelInfoOrderEntry order) {
    orders_.erase(order);
}