#pragma once

#include <chrono>

namespace NCacheStats {

    using TTimestamp = std::chrono::time_point<std::chrono::high_resolution_clock>;

    template <typename Resolution>
    uint64_t Duration(TTimestamp startTs, TTimestamp endTs) {
        return std::chrono::duration_cast<Resolution>(endTs - startTs).count();
    }

} // namespace NCacheStats
