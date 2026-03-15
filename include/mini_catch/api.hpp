#pragma once

#include "assertion.hpp"
#include "context.hpp"
#include "registry.hpp"
#include "reporter.hpp"
#include "runner.hpp"
#include "types.hpp"

#define MINI_CATCH_DETAIL_CONCAT_IMPL(x, y) x##y
#define MINI_CATCH_DETAIL_CONCAT(x, y) MINI_CATCH_DETAIL_CONCAT_IMPL(x, y)

#define TEST_CASE(name)                                                        \
  static void MINI_CATCH_DETAIL_CONCAT(mini_catch_test_func_, __LINE__)();     \
  static ::mini_catch::AutoReg MINI_CATCH_DETAIL_CONCAT(mini_catch_auto_reg_,  \
                                                        __LINE__)(             \
      (name), &MINI_CATCH_DETAIL_CONCAT(mini_catch_test_func_, __LINE__));     \
  static void MINI_CATCH_DETAIL_CONCAT(mini_catch_test_func_, __LINE__)()

#define CHECK(expr)                                                            \
  do {                                                                         \
    ::mini_catch::CheckImpl(static_cast<bool>(expr), "CHECK", #expr,           \
                            ::mini_catch::SourceLocation{__FILE__, __LINE__}); \
  } while (0)

#define REQUIRE(expr)                                                          \
  do {                                                                         \
    ::mini_catch::RequireImpl(                                                 \
        static_cast<bool>(expr), "REQUIRE", #expr,                             \
        ::mini_catch::SourceLocation{__FILE__, __LINE__});                     \
  } while (0)
