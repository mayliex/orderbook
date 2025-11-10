//
// Created by Ismail Ibragim on 04.11.2025.
//

#include "../include/Order.h"

#include <format>

void Order::Fill(Volume volume) {
    if (volume > remainingVolume_) {
        throw std::logic_error(std::format("Order ({}) cannot be filled for more than remaining volume", GetId()));
    }

    remainingVolume_ -= volume;
}
