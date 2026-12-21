#include "MatchingEngine.h"
#include <algorithm>
#include <stdexcept>

MatchingEngine::MatchingEngine(OrderBook* book, TradeHistory* history)
    : orderBook(book), tradeHistory(history), nextTradeId(1), nextTradeTimestamp(1) {

    if (!orderBook || !tradeHistory)

        throw std::invalid_argument("MatchingEngine requires an OrderBook and TradeHistory.");

}

int MatchingEngine::matchOrders() {


    int executed = 0;


    while (orderBook->bestBuy() && orderBook->bestSell()) {

        const Order buy = *orderBook->bestBuy();
        const Order sell = *orderBook->bestSell();
        if (buy.price < sell.price) break;

        const int tradedQuantity = std::min(buy.quantity, sell.quantity);

        const long long executionPrice = buy.timestamp < sell.timestamp ?
            buy.price :

            sell.timestamp < buy.timestamp ?
            sell.price : std::min(buy.price, sell.price);

        Trade trade;

        trade.tradeId = nextTradeId++;

        trade.buyOrderId = buy.orderId;

        trade.sellOrderId = sell.orderId;

        trade.price = executionPrice;

        trade.quantity = tradedQuantity;

        trade.timestamp = nextTradeTimestamp++;

        tradeHistory->addTrade(trade);

        orderBook->applyFill(buy.orderId, tradedQuantity);

        orderBook->applyFill(sell.orderId, tradedQuantity);

        ++executed;

        if (buy.quantity == tradedQuantity) {

            Order removed; orderBook->removeBestBuy(removed);

        }
        else
            orderBook->updateBestBuyQuantity(buy.quantity - tradedQuantity);

        if (sell.quantity == tradedQuantity) {

            Order removed; orderBook->removeBestSell(removed);

        }
        else orderBook->updateBestSellQuantity(sell.quantity - tradedQuantity);
    }
    return executed;
}

void MatchingEngine::syncWithHistory() {

    nextTradeId = 1;
    nextTradeTimestamp = 1;

    for (const Trade& trade : tradeHistory->getTrades()) {
        if (trade.tradeId >= nextTradeId) nextTradeId = trade.tradeId + 1;

        if (trade.timestamp >= nextTradeTimestamp) nextTradeTimestamp = trade.timestamp + 1;

    }
}
