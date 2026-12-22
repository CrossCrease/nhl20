// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <atomic>
#include <cstdlib>
#include "core/net/host_net.h"

namespace Core::Net::Relay {
inline std::atomic<u32> primary{}, regional{};

inline bool Enabled() {
    static const bool enabled = std::getenv("CROSSCREASE_NHL20_RELAY_ONLY") != nullptr;
    return enabled;
}

inline bool Allowed(const sockaddr* addr, socklen_t len) {
    if (!addr || len < sizeof(sockaddr_in) || addr->sa_family != AF_INET) {
        return false;
    }
    const auto* endpoint = reinterpret_cast<const sockaddr_in*>(addr);
    const auto ip = ntohl(endpoint->sin_addr.s_addr);
    const auto port = ntohs(endpoint->sin_port);
    return ip && (ip == primary.load() || ip == regional.load()) && port >= 22000 && port < 22128;
}
} // namespace Core::Net::Relay
