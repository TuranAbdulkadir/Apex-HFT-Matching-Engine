#pragma once
#include <cstdint>
#include <map>
#include <vector>
#include <mutex>

namespace apex {
namespace engine {

enum class Side { BUY, SELL };

struct Order {
    uint64_t id;
    uint32_t price;
    uint32_t quantity;
    Side side;
};

class OrderBook {
public:
    void add_order(Order order);
    void match_orders();
    void print_book();

private:
    std::map<uint32_t, std::vector<Order>, std::greater<uint32_t>> bids; // Buy orders (Highest first)
    std::map<uint32_t, std::vector<Order>, std::less<uint32_t>> asks;    // Sell orders (Lowest first)
    std::mutex book_mutex;
};

}
}
