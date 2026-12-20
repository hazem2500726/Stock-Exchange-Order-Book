#pragma once
#include "Trade.h"
#include <vector>

class TradeHistory {
private:
    std::vector<Trade> trades;
public:
    void addTrade(const Trade& trade);
    void displayTrades() const;
    void searchByOrderId(int orderId) const;
    void displayMarketStatistics() const;
    void displayLastTrade() const;
    double calculateVWAP() const;
    long long getTotalVolume() const;
    int getTradeCount() const { return static_cast<int>(trades.size()); }
    const std::vector<Trade>& getTrades() const { return trades; }   // NEW (used by the GUI)
};