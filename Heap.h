#pragma once
#include "Order.h"
#include "HashMap.h"
#include <vector>

class OrderHeap {
protected:
    std::vector<Order> heap;
    HashMap* orderMap;
    bool isBuyHeap;
    virtual bool higherPriority(const Order& a, const Order& b) const = 0;
    void swapOrders(int i, int j);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void repairAt(int index);
public:
    explicit OrderHeap(HashMap* map, bool buySide);
    virtual ~OrderHeap() = default;
    bool insert(const Order& order);
    const Order* top() const;
    bool removeTop(Order& removed);
    bool removeAt(int index, Order& removed);
    bool getAt(int index, Order& result) const;
    bool setQuantityAt(int index, int quantity);
    void clear();
    int size() const { return static_cast<int>(heap.size()); }
    bool empty() const { return heap.empty(); }
    void display() const;
};

class MaxHeap : public OrderHeap {
protected:
    bool higherPriority(const Order& a, const Order& b) const override;
public:
    explicit MaxHeap(HashMap* map) : OrderHeap(map, true) {}
};

class MinHeap : public OrderHeap {
protected:
    bool higherPriority(const Order& a, const Order& b) const override;
public:
    explicit MinHeap(HashMap* map) : OrderHeap(map, false) {}
};
