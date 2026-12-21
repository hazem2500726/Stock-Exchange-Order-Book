#pragma once
#include <string>

enum class OrderSide { BUY, SELL };
enum class OrderStatus { ACTIVE, PARTIALLY_FILLED, FILLED, CANCELLED };

struct Order {
   
    int orderId{};
    OrderSide side{OrderSide::BUY};
    long long price{};
    int quantity{};          
    long long timestamp{};
    int originalQuantity{};
    int filledQuantity{};
    OrderStatus status{OrderStatus::ACTIVE};

    Order() = default;
    Order(int id, OrderSide s, long long p, int q, long long t)
        : orderId(id), side(s), price(p), quantity(q), timestamp(t),
          originalQuantity(q), filledQuantity(0), status(OrderStatus::ACTIVE) {}

    };



inline std::string sideToString(OrderSide side) {
    return side == OrderSide::BUY ?
        "BUY" : "SELL";
}

inline std::string statusToString(OrderStatus status) {
    
    switch (status) {
        case OrderStatus::ACTIVE: 
            return "ACTIVE";
        case OrderStatus::PARTIALLY_FILLED:
            return "PARTIALLY FILLED";
        case OrderStatus::FILLED:
            return "FILLED";
        case OrderStatus::CANCELLED: 
            return "CANCELLED";
   
    }
    return "UNKNOWN";

}
