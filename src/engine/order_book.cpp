#include "order_book.hpp"
#include <iostream>

namespace apex {
namespace engine {

void OrderBook::add_order(Order order) {
    std::lock_guard<std::mutex> lock(book_mutex);
    if (order.side == Side::BUY) {
        bids[order.price].push_back(order);
    } else {
        asks[order.price].push_back(order);
    }
    match_orders();
}

void OrderBook::match_orders() {
    // Ultra-low latency matching logic
    while (!bids.empty() && !asks.empty()) {
        auto best_bid = bids.begin();
        auto best_ask = asks.begin();

        if (best_bid->first >= best_ask->first) {
            // Match found!
            Order& bid_order = best_bid->second.front();
            Order& ask_order = best_ask->second.front();
            
            uint32_t trade_qty = std::min(bid_order.quantity, ask_order.quantity);
            uint32_t trade_price = best_ask->first;

            std::cout << "[Matching Engine] TRADE EXECUTED: " << trade_qty << " @ $" << trade_price << "\n";

            bid_order.quantity -= trade_qty;
            ask_order.quantity -= trade_qty;

            if (bid_order.quantity == 0) best_bid->second.erase(best_bid->second.begin());
            if (ask_order.quantity == 0) best_ask->second.erase(best_ask->second.begin());

            if (best_bid->second.empty()) bids.erase(best_bid);
            if (best_ask->second.empty()) asks.erase(best_ask);
        } else {
            break; // No match possible
        }
    }
}

void OrderBook::print_book() {
    std::cout << "\n--- Current Order Book ---\n";
    std::cout << "BIDS:\n";
    for(auto& p : bids) std::cout << "$" << p.first << " : " << p.second.size() << " orders\n";
    std::cout << "ASKS:\n";
    for(auto& p : asks) std::cout << "$" << p.first << " : " << p.second.size() << " orders\n";
    std::cout << "--------------------------\n";
}

}
}
