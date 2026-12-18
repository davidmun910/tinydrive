# Applied per-target (not globally) so third-party code fetched with
# FetchContent doesn't drown our build in warnings we can't fix.
function(td_set_warnings target)
    if(MSVC)
        set(warnings /W4 /permissive-)
        if(TD_WARNINGS_AS_ERRORS)
            list(APPEND warnings /WX)
        endif()
    else()
        set(warnings
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow                # local shadows outer name
            -Wconversion            # implicit narrowing (float->int, size_t->int, ...)
            -Wsign-conversion       # signed <-> unsigned; the classic index bug
            -Wold-style-cast
            -Wnon-virtual-dtor      # polymorphic base without virtual dtor
            -Woverloaded-virtual
            -Wcast-align
            -Wnull-dereference
            -Wdouble-promotion      # float silently promoted to double (slow on some targets)
            -Wformat=2
            -Wimplicit-fallthrough
        )
        if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
            list(APPEND warnings
                -Wduplicated-cond
                -Wduplicated-branches
                -Wlogical-op
                -Wuseless-cast
            )
        endif()
        if(TD_WARNINGS_AS_ERRORS)
            list(APPEND warnings -Werror)
        endif()
    endif()
    target_compile_options(${target} PRIVATE ${warnings})
endfunction()
