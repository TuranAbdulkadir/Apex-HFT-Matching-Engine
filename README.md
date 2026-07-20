# Apex-HFT-Matching-Engine 📈⚡

![Architecture](https://img.shields.io/badge/Architecture-LOB%20Matching-blue)
![Language](https://img.shields.io/badge/Core-C%2B%2B%2020-orange)
![License](https://img.shields.io/badge/License-MIT-green)

An ultra-low latency High-Frequency Trading (HFT) matching engine built in C++. 

It implements a highly optimized **Limit Order Book (LOB)** using cache-friendly C++ STL containers and avoids context-switching overhead by bypassing the Linux Kernel network stack entirely, simulating direct NIC access via **DPDK (Data Plane Development Kit)**.

## 🚀 Engine Architecture

```mermaid
graph TD
    subgraph Network Layer
        NIC[Network Interface Card]
        DPDK[DPDK Kernel Bypass Ring Buffer]
        FIX[FIX Protocol Parser]
    end
    
    subgraph Core Engine
        LOB[Limit Order Book]
        Match[Matching Logic]
    end
    
    NIC --> DPDK
    DPDK --> FIX
    FIX -->|Add/Cancel Order| LOB
    LOB --> Match
    Match -->|Execution Report| FIX
    FIX --> DPDK
    DPDK --> NIC
```

## 🛠️ Build & Run

```bash
mkdir build && cd build
cmake ..
make
./apex_hft
```

## 👨‍💻 Author
**Abdulkadir Turan** - Quantitative Systems Architect

## 📜 License
MIT License.
