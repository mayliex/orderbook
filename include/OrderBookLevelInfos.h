//
// Created by Ismail Ibragim on 09.11.2025.
//

#ifndef ORDER_BOOK_ORDERBOOKLEVELINFOS_H
#define ORDER_BOOK_ORDERBOOKLEVELINFOS_H

#include "LevelInfo.h"

class OrderbookLevelInfos
{
public:
    OrderbookLevelInfos(const LevelInfos& bids, const LevelInfos& asks)
        : bids_{ bids }, asks_{ asks } {}

    const LevelInfos& GetBids() const { return bids_; }
    const LevelInfos& GetAsks() const { return asks_; }

private:
    LevelInfos bids_;
    LevelInfos asks_;
};

#endif //ORDER_BOOK_ORDERBOOKLEVELINFOS_H