#pragma once

struct Trade {
    
    int tradeId{};
    int buyOrderId{};
    int sellOrderId{};
    long long price{};
    int quantity{};
    long long timestamp{};

};
