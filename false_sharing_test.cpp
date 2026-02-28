#include "chrono_helpers.h"
#include "false_sharing_test.h"

#include <cassert>
#include <chrono>
#include <iostream>
#include <vector>

namespace NCacheStats {

alignas(TFalseSharingTest::PageSize) uint8_t TFalseSharingTest::Buffer[BufferSize] = {0};

std::atomic<bool> TFalseSharingTest::Start = false;

uint8_t& TFalseSharingTest::GetCounter(uint32_t idx, uint32_t offset) {
    assert(idx * offset < BufferSize);
    return Buffer[idx * offset];
}

void TFalseSharingTest::WorkerFunc(uint64_t args) {
    alignas(PageSize) TParameters parameters;
    parameters.Raw = args;
    
    uint8_t& ctr = GetCounter(parameters.Unpacked.Idx, parameters.Unpacked.Offset);
    alignas(PageSize) uint32_t counter = parameters.Unpacked.Counter;

    alignas(PageSize) uint64_t accumulator = 0;

    while (!Start.load()) {}

    while (counter > 0) {
        ++ctr;
        --counter;
        accumulator += ctr;
    }

    std::cout << reinterpret_cast<uint64_t>(&ctr) << " " << static_cast<uint32_t>(ctr) << " " << accumulator << std::endl;
}

void TFalseSharingTest::RunTest() {
    std::vector<TWorker> workers;
    workers.reserve(Workers);

    for (uint16_t offset = MinCacheLineSize; offset < MaxCacheLineSize; ++offset) {
        Start.store(false);
        for (uint16_t idx = 0; idx < Workers; ++idx) {
            TParameters parameters{TParameters::TUnpacked{
                .Idx = idx,
                .Offset = offset,
                .Counter = Count + offset,
            }};
            workers.emplace_back(TWorker{ .Thread = std::thread(WorkerFunc, parameters.Raw) });
        }
        Start.store(true);

        TTimestamp startTs = std::chrono::high_resolution_clock::now();

        for (TWorker& worker : workers) {
            worker.Thread.join();
        }

        TTimestamp endTs = std::chrono::high_resolution_clock::now();
        uint64_t elapsedUs = Duration<std::chrono::microseconds>(startTs, endTs);

        std::cout << "Offset# " << offset << " ElapsedUs# " << elapsedUs << std::endl;

        workers.clear();
    }
}

} // namespace NCacheStats
