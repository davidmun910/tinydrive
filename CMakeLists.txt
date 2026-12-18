cmake_minimum_required(VERSION 3.25)

project(tinydrive
        VERSION 0.1.0
        DESCRIPTION "A tiny ML library and self-driving car simulator, from scratch"
        LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)               # -std=c++20, not -std=gnu++20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)       # for clangd / clang-tidy

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(TD_BUILD_TESTS      "Build unit tests"                         ON)
option(TD_BUILD_BENCHMARKS "Build benchmarks"                         ON)
option(TD_BUILD_EXAMPLES   "Build examples"                           ON)
option(TD_WARNINGS_AS_ERRORS "Treat compiler warnings as errors"      OFF)
option(TD_NATIVE           "Tune for the build machine's CPU (-march/-mcpu=native)" OFF)
set(TD_SANITIZER "" CACHE STRING "Sanitizer to enable: '', 'address' (ASan+UBSan), 'thread' (TSan)")
set_property(CACHE TD_SANITIZER PROPERTY STRINGS "" address thread)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Sanitizers)
include(Native)

# Sanitizers and -march are applied globally (including third-party code) on
# purpose: ASan/TSan need *all* code instrumented to avoid false positives,
# and mixing -march flags across TUs can cause ODR surprises with inline SIMD.
td_enable_sanitizers()
td_enable_native()

include(Dependencies)

# ---------------------------------------------------------------------------
# Components. Dependency rule (enforced by target links, not convention):
#
#   tml      <- nothing          (the ML library)
#   vehicle  <- nothing          (abstract camera/steering/throttle interface)
#   drive    <- tml, vehicle     (driving policy; must NOT link sim)
#   sim      <- vehicle          (one implementation of the vehicle interface)
#   apps     <- everything       (the only place sim and drive meet)
# ---------------------------------------------------------------------------
add_subdirectory(tml)
# add_subdirectory(vehicle)   # milestone 5
# add_subdirectory(sim)       # milestone 5
# add_subdirectory(drive)     # milestone 6
# add_subdirectory(apps)      # milestone 5/6

if(TD_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(TD_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
