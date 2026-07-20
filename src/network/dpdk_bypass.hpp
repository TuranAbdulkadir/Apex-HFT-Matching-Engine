#pragma once

namespace apex {
namespace network {

class DPDKBypass {
public:
    static void initialize_nic();
    static void poll_packets();
};

}
}
