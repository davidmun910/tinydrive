add_library(tml
    src/build_info.cpp
    # Milestone 2: add tensor / storage / ops sources here.
)
add_library(tml::tml ALIAS tml)

target_include_directories(tml PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_compile_features(tml PUBLIC cxx_std_20)
td_set_warnings(tml)

if(TD_BUILD_TESTS)
    add_subdirectory(tests)
endif()
