#include "tml/build_info.hpp"

#include <benchmark/benchmark.h>

// Custom main so every result file records how the binary was built.
// Run e.g.:  tml_bench --benchmark_out=results.json --benchmark_out_format=json
int main(int argc, char** argv) {
    const auto info = tml::build_info();
    benchmark::AddCustomContext("tml.compiler", info.compiler);
    benchmark::AddCustomContext("tml.build", info.build_type);
    benchmark::AddCustomContext("tml.arch", info.arch);
    benchmark::AddCustomContext("tml.simd", info.simd);

    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) return 1;
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
    return 0;
}
