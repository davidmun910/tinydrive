#include "tml/build_info.hpp"

namespace tml {

namespace {

std::string compiler_name() {
#if defined(__clang__)
    return "clang " __clang_version__;
#elif defined(__GNUC__)
    return "gcc " __VERSION__;
#elif defined(_MSC_VER)
    return "msvc " + std::to_string(_MSC_VER);
#else
    return "unknown";
#endif
}

std::string arch_name() {
#if defined(__x86_64__) || defined(_M_X64)
    return "x86-64";
#elif defined(__aarch64__) || defined(_M_ARM64)
    return "aarch64";
#else
    return "unknown";
#endif
}

// These macros reflect what the *compiler* was allowed to emit (-march),
// not what the CPU running the binary supports.
std::string simd_features() {
    std::string s;
    // maybe_unused: on a baseline build none of the branches below compile in.
    [[maybe_unused]] auto add = [&s](const char* name) {
        if (!s.empty()) s += ' ';
        s += name;
    };
#if defined(__SSE4_2__)
    add("SSE4.2");
#endif
#if defined(__AVX__)
    add("AVX");
#endif
#if defined(__AVX2__)
    add("AVX2");
#endif
#if defined(__FMA__)
    add("FMA");
#endif
#if defined(__AVX512F__)
    add("AVX512F");
#endif
#if defined(__ARM_NEON)
    add("NEON");
#endif
#if defined(__ARM_FEATURE_DOTPROD)
    add("DOTPROD");
#endif
#if defined(__ARM_FEATURE_FP16_VECTOR_ARITHMETIC)
    add("FP16");
#endif
    return s.empty() ? "none (baseline ISA)" : s;
}

}  // namespace

BuildInfo build_info() {
    return {
        .compiler = compiler_name(),
#if defined(NDEBUG)
        .build_type = "optimized (NDEBUG)",
#else
        .build_type = "debug (asserts on)",
#endif
        .arch = arch_name(),
        .simd = simd_features(),
    };
}

std::string to_string(const BuildInfo& info) {
    return "compiler: " + info.compiler + "\nbuild:    " + info.build_type +
           "\narch:     " + info.arch + "\nsimd:     " + info.simd + "\n";
}

}  // namespace tml
