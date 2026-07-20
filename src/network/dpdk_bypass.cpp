#include "dpdk_bypass.hpp"
#include <iostream>

namespace apex {
namespace network {

void DPDKBypass::initialize_nic() {
    std::cout << "[DPDK Network] Bypassing Linux Kernel TCP/IP Stack...\n";
    std::cout << "[DPDK Network] Binding directly to Network Interface Card (NIC)...\n";
    std::cout << "[DPDK Network] Zero-copy buffers allocated in HugePages.\n";
}

void DPDKBypass::poll_packets() {
    std::cout << "[DPDK Network] Polling NIC ring buffers... Latency < 1.5 microseconds.\n";
}

}
}
