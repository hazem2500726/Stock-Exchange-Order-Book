#include "TradeHistory.h"
#include <iostream>
#include <iomanip>
#include <limits>

void TradeHistory::addTrade(const Trade& trade) { trades.push_back(trade); }

void TradeHistory::displayTrades() const {
    if (trades.empty())
    { std::cout << "No completed trades yet."<<endl;
      return;
    }
    std::cout << "TRADE HISTORY"<<endl;
    for (const Trade& trade : trades)
        std::cout << "Trade #" << trade.tradeId << " | Buy Order: " << trade.buyOrderId<< " | Sell Order: " << trade.sellOrderId << " | Price: " << trade.price << " | Quantity: " << trade.quantity << " | Time: " << trade.timestamp << endl;
}

void TradeHistory::searchByOrderId(int orderId) const {
    bool found = false;
    std::cout << "TRADES INVOLVING ORDER " << orderId << endl;
    for (const Trade& trade : trades) {
        if (trade.buyOrderId == orderId || trade.sellOrderId == orderId) {
            std::cout << "Trade #" << trade.tradeId << " | Price: " << trade.price << " | Quantity: " << trade.quantity << " | Buy: " << trade.buyOrderId << " | Sell: " << trade.sellOrderId << endl;
            found = true;
        }
    }
    if (!found)
        std::cout << "  No trades found for this order ID."<<endl;
}

long long TradeHistory::getTotalVolume() const {
    long long total = 0;
    for (const Trade& trade : trades)
        total += trade.quantity;
    return total;
}

double TradeHistory::calculateVWAP() const {
    long long volume = getTotalVolume();
    if (volume == 0) return 0.0;
    long double value = 0;
    for (const Trade& trade : trades)
        value += static_cast<long double>(trade.price) * trade.quantity;
    return static_cast<double>(value / volume);
}

void TradeHistory::displayLastTrade() const {
    if (trades.empty()) 
    { std::cout << "No trades have been executed yet."<<endl;
                          return; }
    const Trade& t = trades.back();
    std::cout << "LAST TRADE: #" << t.tradeId << " | Price: " << t.price  << " | Quantity: " << t.quantity << " | Buy Order: " << t.buyOrderId  << " | Sell Order: " << t.sellOrderId << endl;
}

void TradeHistory::displayMarketStatistics() const {
    if (trades.empty())
    { std::cout << "No market statistics available yet (no trades)."; 
                          return; }
    long long high = std::numeric_limits<long long>::min();
    long long low = std::numeric_limits<long long>::max();
    for (const Trade& trade : trades) {
        if (trade.price > high)
            high = trade.price;
        if (trade.price < low)
            low = trade.price;
    }
    std::cout << "\nMARKET STATISTICS\n"
              << "Total trades: " << trades.size() << endl
              << "Total traded volume: " << getTotalVolume() << endl
              << "Highest traded price: " << high << endl
              << "Lowest traded price: " << low << endl
              << std::fixed << std::setprecision(2)
              << "VWAP (Volume Weighted Average Price): " << calculateVWAP() << endl;
}
