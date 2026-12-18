add_executable(tml_bench
    main.cpp
    memory_bench.cpp
    # Milestone 2: matmul_bench.cpp
)
target_link_libraries(tml_bench PRIVATE tml::tml benchmark::benchmark)
td_set_warnings(tml_bench)

if(NOT CMAKE_BUILD_TYPE MATCHES "Release|RelWithDebInfo")
    message(WARNING "Benchmarks configured in ${CMAKE_BUILD_TYPE} mode; numbers will be meaningless. Use the 'release' preset.")
endif()
