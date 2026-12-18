#   address -> AddressSanitizer + UndefinedBehaviorSanitizer
#              (out-of-bounds, use-after-free, leaks, signed overflow, misaligned loads, ...)
#   thread  -> ThreadSanitizer (data races). Cannot be combined with ASan.
#
# Use these with Debug or RelWithDebInfo builds; expect ~2x (ASan) to
# ~5-15x (TSan) slowdown.
function(td_enable_sanitizers)
    if(TD_SANITIZER STREQUAL "")
        return()
    endif()
    if(MSVC)
        message(FATAL_ERROR "TD_SANITIZER is only wired up for GCC/Clang")
    endif()

    if(TD_SANITIZER STREQUAL "address")
        # -fno-sanitize-recover makes UBSan abort instead of printing and
        # continuing, so a UB hit actually fails the test.
        set(flags -fsanitize=address,undefined -fno-sanitize-recover=undefined)
    elseif(TD_SANITIZER STREQUAL "thread")
        set(flags -fsanitize=thread)
    else()
        message(FATAL_ERROR "Unknown TD_SANITIZER '${TD_SANITIZER}' (expected address or thread)")
    endif()

    # Frame pointers give readable stack traces in sanitizer reports.
    add_compile_options(${flags} -fno-omit-frame-pointer)
    add_link_options(${flags})
    message(STATUS "Sanitizer enabled: ${TD_SANITIZER}")
endfunction()
