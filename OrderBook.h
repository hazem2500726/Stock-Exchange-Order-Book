#pragma once
#include "Heap.h"
#include <vector>

class OrderBook {
private:
    HashMap orderMap;
    MaxHeap buyHeap;
    MinHeap sellHeap;
    int nextOrderId;
    long long nextTimestamp;
    std::vector<Order> orderArchive;
    void printOrder(const Order& order) const;
    int archiveIndex(int id) const;
public:
    OrderBook();
    bool addOrder(OrderSide side, long long price, int quantity, int& assignedId);
    bool cancelOrder(int orderId);
    const Order* bestBuy() const { return buyHeap.top(); }
    const Order* bestSell() const { return sellHeap.top(); }
    bool removeBestBuy(Order& order) { return buyHeap.removeTop(order); }
    bool removeBestSell(Order& order) { return sellHeap.removeTop(order); }
    bool updateBestBuyQuantity(int quantity);
    bool updateBestSellQuantity(int quantity);
    bool getOrderRecord(int id, Order& order) const;
    bool applyFill(int id, int quantity);
    // Used when loading from a file: puts one saved order back (archive + heap + hash map).
    bool restoreOrder(const Order& order);
    std::size_t hashBucketCount() const { return orderMap.bucketCount(); }
    void displayBuyOrders() const;
    void displaySellOrders() const;
    void displayActiveOrders() const;
    void displayCompletedOrders() const;
    void displayCancelledOrders() const;
    void displayOrder(const Order& order) const { printOrder(order); }
    void clearOrderBook();
    int buyCount() const { return buyHeap.size(); }
    int sellCount() const { return sellHeap.size(); }
    int activeCount() const { return buyCount() + sellCount(); }
};
