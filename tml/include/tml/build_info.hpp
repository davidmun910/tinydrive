#pragma once

#include <string>

namespace tml {

// Describes how this binary was compiled: compiler, build type, target ISA
// extensions. Print it at the top of every benchmark run so results from the
// PC and the Pi are never confused with each other.
struct BuildInfo {
    std::string compiler;
    std::string build_type;
    std::string arch;
    std::string simd;  // e.g. "AVX2 FMA" or "NEON"
};

[[nodiscard]] BuildInfo build_info();
[[nodiscard]] std::string to_string(const BuildInfo& info);

}  // namespace tml
