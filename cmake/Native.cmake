# Tune code generation for the CPU doing the build. On the dev PC this
# turns on AVX/AVX2/FMA; on the Pi 5 it targets the Cortex-A76.
#
# GCC on x86 spells it -march=native; on AArch64, -mcpu=native is the
# idiomatic flag (it sets both the ISA and the tuning model).
#
# Note: binaries built this way may crash with SIGILL on older CPUs. That is
# fine for a single-machine project; a shipped library would instead do
# runtime dispatch (compile kernels per-ISA and pick one via cpuid).
function(td_enable_native)
    if(NOT TD_NATIVE OR MSVC)
        return()
    endif()
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64|ARM64)$")
        add_compile_options(-mcpu=native)
    else()
        add_compile_options(-march=native)
    endif()
    message(STATUS "Native CPU tuning enabled for ${CMAKE_SYSTEM_PROCESSOR}")
endfunction()
