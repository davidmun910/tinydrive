# One test executable per component keeps link times low and lets CLion
# run/debug a single component's tests. Add new test files to the list.
add_executable(tml_tests
    build_info_test.cpp
)
target_link_libraries(tml_tests PRIVATE tml::tml GTest::gtest_main)
td_set_warnings(tml_tests)

# Registers each TEST() as its own CTest test (discovered after build).
gtest_discover_tests(tml_tests DISCOVERY_MODE PRE_TEST)
