#pragma once
#include "OrderBook.h"
#include "TradeHistory.h"
#include <filesystem>
#include <string>

// Reads and writes the whole system state (every order + every trade) as a plain text file.
//
// File format (human readable):
//   ORDER_BOOK_DATA 1
//   ORDERS <n>
//   <id> <BUY|SELL> <price> <originalQty> <filledQty> <timestamp> <ACTIVE|PARTIAL|FILLED|CANCELLED>
//   ... (n lines)
//   TRADES <m>
//   <tradeId> <buyOrderId> <sellOrderId> <price> <quantity> <timestamp>
//   ... (m lines)
class FileManager {
public:
    // Writes the data structures to a file. Returns false and fills 'error' on failure.
    static bool save(const std::filesystem::path& path, const OrderBook& book,
                     const TradeHistory& history, std::string& error);

    // Reads a file and rebuilds the data structures (heaps + hash map + archive + trades).
    // 'book' and 'history' must be empty (freshly created). The whole file is checked
    // before anything is inserted, so a bad file is rejected with a clear message.
    static bool load(const std::filesystem::path& path, OrderBook& book,
                     TradeHistory& history, std::string& error);
};
