#include "FileManager.h"
#include <fstream>
#include <vector>

namespace {
    const char* kMagic = "ORDER_BOOK_DATA";
    const int kVersion = 1;

    const char* statusToToken(OrderStatus s) {
        switch (s) {
            case OrderStatus::ACTIVE: return "ACTIVE";
            case OrderStatus::PARTIALLY_FILLED: return "PARTIAL";
            case OrderStatus::FILLED: return "FILLED";
            case OrderStatus::CANCELLED: return "CANCELLED";
        }
        return "ACTIVE";
    }

    bool tokenToStatus(const std::string& t, OrderStatus& s) {
        if (t == "ACTIVE") { s = OrderStatus::ACTIVE; return true; }
        if (t == "PARTIAL") { s = OrderStatus::PARTIALLY_FILLED; return true; }
        if (t == "FILLED") { s = OrderStatus::FILLED; return true; }
        if (t == "CANCELLED") { s = OrderStatus::CANCELLED; return true; }
        return false;
    }
}

bool FileManager::save(const std::filesystem::path& path, const OrderBook& book,
                       const TradeHistory& history, std::string& error) {
    std::ofstream out(path);
    if (!out) { error = "Cannot open the file for writing."; return false; }

    // Count the orders (IDs are 1, 2, 3, ... with no gaps).
    int orderCount = 0;
    Order order;
    while (book.getOrderRecord(orderCount + 1, order)) ++orderCount;

    out << kMagic << ' ' << kVersion << '\n';
    out << "ORDERS " << orderCount << '\n';
    for (int id = 1; id <= orderCount; ++id) {
        book.getOrderRecord(id, order);
        out << order.orderId << ' ' << sideToString(order.side) << ' ' << order.price << ' '
            << order.originalQuantity << ' ' << order.filledQuantity << ' ' << order.timestamp << ' '
            << statusToToken(order.status) << '\n';
    }

    const std::vector<Trade>& trades = history.getTrades();
    out << "TRADES " << trades.size() << '\n';
    for (const Trade& t : trades) {
        out << t.tradeId << ' ' << t.buyOrderId << ' ' << t.sellOrderId << ' '
            << t.price << ' ' << t.quantity << ' ' << t.timestamp << '\n';
    }

    out.flush();
    if (!out) { error = "Writing to the file failed."; return false; }
    return true;
}

bool FileManager::load(const std::filesystem::path& path, OrderBook& book,
                       TradeHistory& history, std::string& error) {
    std::ifstream in(path);
    if (!in) { error = "Cannot open the file for reading."; return false; }

    std::string word;
    int version = 0;
    if (!(in >> word >> version) || word != kMagic) {
        error = "This is not an order book data file.";
        return false;
    }
    if (version != kVersion) { error = "Unsupported file version."; return false; }

    // ---- read + check all orders first ----
    long long orderCount = -1;
    if (!(in >> word >> orderCount) || word != "ORDERS" || orderCount < 0) {
        error = "Missing or invalid ORDERS section.";
        return false;
    }

    std::vector<Order> orders;
    for (long long i = 1; i <= orderCount; ++i) {
        Order o;
        std::string sideText, statusText;
        if (!(in >> o.orderId >> sideText >> o.price >> o.originalQuantity >> o.filledQuantity
                 >> o.timestamp >> statusText)) {
            error = "Order line " + std::to_string(i) + " is incomplete or has a wrong value.";
            return false;
        }
        if (o.orderId != i) { error = "Order IDs must be 1, 2, 3, ... in order (line " + std::to_string(i) + ")."; return false; }
        if (sideText == "BUY") o.side = OrderSide::BUY;
        else if (sideText == "SELL") o.side = OrderSide::SELL;
        else { error = "Order " + std::to_string(i) + ": side must be BUY or SELL."; return false; }
        if (!tokenToStatus(statusText, o.status)) { error = "Order " + std::to_string(i) + ": unknown status."; return false; }
        if (o.price <= 0 || o.originalQuantity <= 0 || o.timestamp <= 0) {
            error = "Order " + std::to_string(i) + ": price, quantity and time must be positive.";
            return false;
        }
        if (o.filledQuantity < 0 || o.filledQuantity > o.originalQuantity) {
            error = "Order " + std::to_string(i) + ": filled quantity is out of range.";
            return false;
        }
        const bool okStatus =
            (o.status == OrderStatus::ACTIVE && o.filledQuantity == 0) ||
            (o.status == OrderStatus::PARTIALLY_FILLED && o.filledQuantity > 0 && o.filledQuantity < o.originalQuantity) ||
            (o.status == OrderStatus::FILLED && o.filledQuantity == o.originalQuantity) ||
            (o.status == OrderStatus::CANCELLED && o.filledQuantity < o.originalQuantity);
        if (!okStatus) { error = "Order " + std::to_string(i) + ": status does not match the filled quantity."; return false; }
        o.quantity = o.originalQuantity - o.filledQuantity;   // remaining quantity
        orders.push_back(o);
    }

    // ---- read + check all trades ----
    long long tradeCount = -1;
    if (!(in >> word >> tradeCount) || word != "TRADES" || tradeCount < 0) {
        error = "Missing or invalid TRADES section.";
        return false;
    }
    std::vector<Trade> trades;
    for (long long i = 1; i <= tradeCount; ++i) {
        Trade t;
        if (!(in >> t.tradeId >> t.buyOrderId >> t.sellOrderId >> t.price >> t.quantity >> t.timestamp)) {
            error = "Trade line " + std::to_string(i) + " is incomplete or has a wrong value.";
            return false;
        }
        if (t.tradeId != i) { error = "Trade IDs must be 1, 2, 3, ... in order (line " + std::to_string(i) + ")."; return false; }
        if (t.buyOrderId < 1 || t.buyOrderId > orderCount || t.sellOrderId < 1 || t.sellOrderId > orderCount) {
            error = "Trade " + std::to_string(i) + " refers to an order that does not exist.";
            return false;
        }
        if (orders[t.buyOrderId - 1].side != OrderSide::BUY || orders[t.sellOrderId - 1].side != OrderSide::SELL) {
            error = "Trade " + std::to_string(i) + ": buy/sell order IDs do not match the order sides.";
            return false;
        }
        if (t.price <= 0 || t.quantity <= 0 || t.timestamp <= 0) {
            error = "Trade " + std::to_string(i) + ": price, quantity and time must be positive.";
            return false;
        }
        trades.push_back(t);
    }

    // ---- everything is valid: put it into the data structures ----
    for (const Order& o : orders) {
        if (!book.restoreOrder(o)) {
            error = "Could not restore order " + std::to_string(o.orderId) + " (is the order book empty?).";
            return false;
        }
    }
    if (book.bestBuy() && book.bestSell() && book.bestBuy()->price >= book.bestSell()->price) {
        error = "The saved active orders would already match each other (best buy >= best sell).";
        return false;
    }
    for (const Trade& t : trades) history.addTrade(t);
    return true;
}
