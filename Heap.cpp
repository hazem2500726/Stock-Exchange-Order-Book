#include "Heap.h"
#include <iostream>
#include <stdexcept>
#include <utility>

OrderHeap::OrderHeap(HashMap* map, bool buySide) : orderMap(map), isBuyHeap(buySide) {
    if (!orderMap) throw std::invalid_argument("Heap requires a valid HashMap.");
}

bool MaxHeap::higherPriority(const Order& a, const Order& b) const {
    if (a.price != b.price) return a.price > b.price;
    if (a.timestamp != b.timestamp) return a.timestamp < b.timestamp;
    return a.orderId < b.orderId;
}

bool MinHeap::higherPriority(const Order& a, const Order& b) const {
    if (a.price != b.price) return a.price < b.price;
    if (a.timestamp != b.timestamp) return a.timestamp < b.timestamp;
    return a.orderId < b.orderId;
}

void OrderHeap::swapOrders(int i, int j) {
    if (i == j) return;
    std::swap(heap[i], heap[j]);
    orderMap->update(heap[i].orderId, i);
    orderMap->update(heap[j].orderId, j);
}

void OrderHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!higherPriority(heap[index], heap[parent])) break;
        swapOrders(index, parent);
        index = parent;
    }
}

void OrderHeap::heapifyDown(int index) {
    const int n = static_cast<int>(heap.size());
    while (true) {
        int best = index, left = 2 * index + 1, right = 2 * index + 2;
        if (left < n && higherPriority(heap[left], heap[best])) best = left;
        if (right < n && higherPriority(heap[right], heap[best])) best = right;
        if (best == index) break;
        swapOrders(index, best);
        index = best;
    }
}

void OrderHeap::repairAt(int index) {
    if (index < 0 || index >= static_cast<int>(heap.size())) return;
    if (index > 0 && higherPriority(heap[index], heap[(index - 1) / 2])) heapifyUp(index);
    else heapifyDown(index);
    
}

bool OrderHeap::insert(const Order& order) {
    if ((order.side == OrderSide::BUY) != isBuyHeap || order.quantity <= 0 ||
        order.price <= 0 || orderMap->contains(order.orderId)) return false;
    heap.push_back(order);
    int index = static_cast<int>(heap.size()) - 1;
    if (!orderMap->insert(order.orderId, order.side, index)) {
        heap.pop_back();
        return false;
    }
    heapifyUp(index);
    return true;
}

const Order* OrderHeap::top() const { return heap.empty() ? nullptr : &heap.front(); }
bool OrderHeap::removeTop(Order& removed) { return removeAt(0, removed); }

bool OrderHeap::removeAt(int index, Order& removed) {
    if (index < 0 || index >= static_cast<int>(heap.size())) return false;
    removed = heap[index];
    orderMap->remove(removed.orderId);
    if (index == static_cast<int>(heap.size()) - 1) { heap.pop_back(); return true; }
    heap[index] = heap.back();
    heap.pop_back();
    orderMap->update(heap[index].orderId, index);
    repairAt(index);
    return true;
}

bool OrderHeap::getAt(int index, Order& result) const {
    if (index < 0 || index >= static_cast<int>(heap.size())) return false;
    result = heap[index];
    return true;
}

bool OrderHeap::setQuantityAt(int index, int quantity) {
    if (index < 0 || index >= static_cast<int>(heap.size()) || quantity <= 0) return false;
    heap[index].quantity = quantity;
    return true;
}

void OrderHeap::clear() {
    for (const Order& order : heap) orderMap->remove(order.orderId);
    heap.clear();
}

void OrderHeap::display() const {
    if (heap.empty()) { std::cout << "  (empty)\n"; return; }
    for (const Order& order : heap) {
        std::cout << "  ID: " << order.orderId << " | " << sideToString(order.side)
                  << " | Price: " << order.price << " | Remaining: " << order.quantity
                  << " | Time: " << order.timestamp << '\n';
    }
}
