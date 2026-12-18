// Baseline: how fast can this machine stream bytes from each level of the
// memory hierarchy? Run it on the PC and the Pi before writing any kernel.
// The bandwidth curve (steps at the L1, L2, L3 sizes) is the ceiling your
// matmul is measured against: a memory-bound kernel cannot beat these numbers,
// and cache blocking is about keeping the working set on the left of a step.
//
// Why int32 and not float: integer addition is associative, so the compiler
// may vectorize the reduction into several independent SIMD accumulators.
// A float sum must be evaluated in source order (without -ffast-math), which
// makes it a serial chain of dependent adds, limited by FP-add latency
// (~3-4 cycles each) rather than by memory. Try changing the type and compare;
// that gap is the reason matmul kernels use multiple accumulators.

#include <benchmark/benchmark.h>

#include <cstdint>
#include <numeric>
#include <vector>

namespace {

void BM_ReadBandwidth(benchmark::State& state) {
    const auto bytes = static_cast<std::size_t>(state.range(0));
    std::vector<std::int32_t> data(bytes / sizeof(std::int32_t), 1);

    for (auto _ : state) {
        std::int32_t sum = std::accumulate(data.begin(), data.end(), std::int32_t{0});
        benchmark::DoNotOptimize(sum);  // keep the result "used" so the loop isn't deleted
    }
    state.SetBytesProcessed(state.iterations() *
                            static_cast<std::int64_t>(bytes));
}

// 4 KiB .. 256 MiB, doubling.
BENCHMARK(BM_ReadBandwidth)->RangeMultiplier(2)->Range(4 << 10, 256 << 20);

}  // namespace
