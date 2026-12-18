#include "tml/build_info.hpp"

#include <gtest/gtest.h>

// Smoke test: proves the test pipeline (gtest + ctest + sanitizers) works.
// Real tests start in milestone 2 (tensor_test.cpp, matmul_test.cpp, ...).
TEST(BuildInfo, FieldsArePopulated) {
    const auto info = tml::build_info();
    EXPECT_FALSE(info.compiler.empty());
    EXPECT_FALSE(info.arch.empty());
    EXPECT_FALSE(info.simd.empty());
}
