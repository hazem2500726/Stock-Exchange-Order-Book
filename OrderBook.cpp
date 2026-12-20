#include "OrderBook.h"
#include <iostream>

OrderBook::OrderBook() : orderMap(16), buyHeap(&orderMap), sellHeap(&orderMap),
                         nextOrderId(1), nextTimestamp(1) {}

bool OrderBook::addOrder(OrderSide side, long long price, int quantity, int& assignedId) {
    if (price <= 0 || quantity <= 0) return false;
    Order order(nextOrderId, side, price, quantity, nextTimestamp);
    bool inserted = side == OrderSide::BUY ? buyHeap.insert(order) : sellHeap.insert(order);
    if (!inserted) return false;
    assignedId = nextOrderId++;
    ++nextTimestamp;
    orderArchive.push_back(order);
    return true;
}

bool OrderBook::cancelOrder(int orderId) {
    int index = -1;
    OrderSide side = OrderSide::BUY;
    if (!orderMap.find(orderId, index, side)) return false;
    Order removed;
    bool success = side == OrderSide::BUY ? buyHeap.removeAt(index, removed)
                                          : sellHeap.removeAt(index, removed);
    if (!success) return false;
    int record = archiveIndex(orderId);
    if (record >= 0) orderArchive[record].status = OrderStatus::CANCELLED;
    return true;
}

bool OrderBook::updateBestBuyQuantity(int quantity) { return buyHeap.setQuantityAt(0, quantity); }
bool OrderBook::updateBestSellQuantity(int quantity) { return sellHeap.setQuantityAt(0, quantity); }

// Order IDs start at 1 and are given out in order, and every accepted order is
// pushed to the archive immediately, so the order with ID n is at index n - 1.
int OrderBook::archiveIndex(int id) const {
    if (id < 1 || id > static_cast<int>(orderArchive.size())) return -1;
    return id - 1;
}

bool OrderBook::getOrderRecord(int id, Order& order) const {
    int index = archiveIndex(id);
    if (index < 0) return false;
    order = orderArchive[index];
    return true;
}

bool OrderBook::applyFill(int id, int quantity) {
    if (quantity <= 0) return false;
    int index = archiveIndex(id);
    if (index < 0) return false;
    Order& record = orderArchive[index];
    if (record.status != OrderStatus::ACTIVE && record.status != OrderStatus::PARTIALLY_FILLED)
        return false;
    if (quantity > record.originalQuantity - record.filledQuantity) return false;
    record.filledQuantity += quantity;
    record.quantity = record.originalQuantity - record.filledQuantity;
    record.status = record.quantity == 0 ? OrderStatus::FILLED : OrderStatus::PARTIALLY_FILLED;
    return true;
}

bool OrderBook::restoreOrder(const Order& order) {
    // IDs must come back in order 1, 2, 3, ... because archiveIndex() relies on that.
    if (order.orderId != static_cast<int>(orderArchive.size()) + 1) return false;
    if (order.price <= 0 || order.originalQuantity <= 0) return false;
    if (order.filledQuantity < 0 || order.filledQuantity > order.originalQuantity) return false;
    if (order.quantity != order.originalQuantity - order.filledQuantity) return false;

    const bool active = order.status == OrderStatus::ACTIVE ||
                        order.status == OrderStatus::PARTIALLY_FILLED;
    if (active) {
        if (order.quantity <= 0) return false;
        bool inserted = order.side == OrderSide::BUY ? buyHeap.insert(order) : sellHeap.insert(order);
        if (!inserted) return false;
    }
    orderArchive.push_back(order);
    nextOrderId = order.orderId + 1;
    if (order.timestamp >= nextTimestamp) nextTimestamp = order.timestamp + 1;
    return true;
}

void OrderBook::printOrder(const Order& order) const {
    std::cout << "ID: " << order.orderId << " | " << sideToString(order.side)
              << " | Price: " << order.price << " | Original: " << order.originalQuantity
              << " | Filled: " << order.filledQuantity << " | Remaining: " << order.quantity
              << " | Status: " << statusToString(order.status)
              << " | Time: " << order.timestamp << '\n';
}

void OrderBook::displayBuyOrders() const { std::cout << "\nBUY ORDERS (Max-Heap)\n"; buyHeap.display(); }
void OrderBook::displaySellOrders() const { std::cout << "\nSELL ORDERS (Min-Heap)\n"; sellHeap.display(); }

void OrderBook::displayActiveOrders() const {
    std::cout << "\nACTIVE ORDERS\n";
    if (orderMap.empty()) { std::cout << "  (empty)\n"; return; }
    for (const Order& order : orderArchive)
        if (order.status == OrderStatus::ACTIVE || order.status == OrderStatus::PARTIALLY_FILLED)
            printOrder(order);
}

void OrderBook::displayCompletedOrders() const {
    std::cout << "\nFULLY FILLED ORDERS\n";
    bool found = false;
    for (const Order& order : orderArchive) if (order.status == OrderStatus::FILLED) {
        printOrder(order); found = true;
    }
    if (!found) std::cout << "  No fully filled orders.\n";
}

void OrderBook::displayCancelledOrders() const {
    std::cout << "\nCANCELLED ORDERS\n";
    bool found = false;
    for (const Order& order : orderArchive) if (order.status == OrderStatus::CANCELLED) {
        printOrder(order); found = true;
    }
    if (!found) std::cout << "  No cancelled orders.\n";
}

void OrderBook::clearOrderBook() {
    for (Order& order : orderArchive) {
        if (order.status == OrderStatus::ACTIVE || order.status == OrderStatus::PARTIALLY_FILLED)
            order.status = OrderStatus::CANCELLED;
    }
    buyHeap.clear();
    sellHeap.clear();
}
