#pragma once
#include <intel-pt.h>

#include <span>

namespace iptpp {
    [[nodiscard]] inline pt_config make_config(const std::span<const std::uint8_t> trace) {
        pt_config config = {};
        pt_config_init(&config);
        config.begin = const_cast<std::uint8_t*>(trace.data());
        config.end = const_cast<std::uint8_t*>(trace.data() + trace.size());
        return config;
    }
} // namespace iptpp
