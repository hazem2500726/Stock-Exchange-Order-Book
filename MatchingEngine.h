#pragma once
#include "OrderBook.h"
#include "TradeHistory.h"

class MatchingEngine {

private:

    OrderBook* orderBook;
    TradeHistory* tradeHistory;
    int nextTradeId;
    long long nextTradeTimestamp;

public:
    MatchingEngine(OrderBook* book, TradeHistory* history);
    
    int matchOrders();
    
    void syncWithHistory();
};
