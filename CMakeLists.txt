cmake_minimum_required(VERSION 4.0)
project(order_book)

set(CMAKE_CXX_STANDARD 20)

add_executable(order_book main.cpp
        src/OrderBook.cpp
        include/OrderBook.h
        src/Order.cpp
        include/Order.h
        include/LevelInfo.h
        include/OrderType.h
        include/Side.h
        include/Using.h
        include/TradeInfo.h
        include/Trade.h
        src/LevelInfo.cpp
        include/OrderModify.h
        include/OrderBookLevelInfos.h
)
