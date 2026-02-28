#pragma once

#include <atomic>
#include <cstdint>
#include <thread>

namespace NCacheStats {

struct TFalseSharingTest {
public:
    constexpr static uint32_t PageSize = 4096;

public:
    struct TParameters {
        struct TUnpacked {
            uint16_t Idx;
            uint16_t Offset;
            uint32_t Counter;
        };

        union {
            TUnpacked Unpacked;
            uint64_t Raw;
        };
    };

    struct alignas(PageSize) TWorker {
        std::thread Thread;
    };

public:
    static uint8_t& GetCounter(uint32_t idx, uint32_t offset);
    static void WorkerFunc(uint64_t args);

    static void RunTest();

private:
    constexpr static uint16_t MinCacheLineSize = 0;
    constexpr static uint16_t MaxCacheLineSize = 2000;

    constexpr static uint8_t Workers = 2;

    constexpr static uint32_t BufferSize = MaxCacheLineSize * 2 * Workers;
    alignas(PageSize) static uint8_t Buffer[BufferSize];

    constexpr static uint32_t Count = 200'000'000;

    static std::atomic<bool> Start;
};

} // namespace NCacheStats
