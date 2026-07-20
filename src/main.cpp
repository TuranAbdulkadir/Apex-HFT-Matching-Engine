#include <iostream>
#include "engine/order_book.hpp"
#include "network/dpdk_bypass.hpp"

using namespace apex;

int main() {
    std::cout << "========================================================================" << std::endl;
    std::cout << "             APEX HFT MATCHING ENGINE (C++ / DPDK)" << std::endl;
    std::cout << "========================================================================" << std::endl << std::endl;

    // 1. Initialize Network Hardware
    network::DPDKBypass::initialize_nic();
    network::DPDKBypass::poll_packets();

    // 2. Initialize Limit Order Book (LOB)
    engine::OrderBook book;

    // 3. Simulate Incoming Network FIX Protocol Orders
    std::cout << "\n>>> Simulating incoming FIX messages via zero-copy buffer..." << std::endl;
    
    // Add some SELL orders (Asks)
    book.add_order({1001, 50000, 2, engine::Side::SELL});
    book.add_order({1002, 50100, 5, engine::Side::SELL});

    book.print_book();

    // Add a BUY order that crosses the spread
    std::cout << ">>> Incoming Market-Taking BUY Order: 3 BTC @ $50050" << std::endl;
    book.add_order({1003, 50050, 3, engine::Side::BUY});

    book.print_book();

    std::cout << "\n[System] Matching Engine waiting for nanosecond latency orders..." << std::endl;

    return 0;
}
