#define MINI_CATCH_CONFIG_MAIN
#include <mini_catch_with_main.hpp>

TEST_CASE("CHECK passes on true expression") {
  CHECK(true);
  CHECK(1 + 1 == 2);
  REQUIRE(2 * 3 == 6);
}

TEST_CASE("multiple checks in one test") {
  int a = 10;
  int b = 1;
  CHECK(a > b);
  CHECK(5 != 6);
  REQUIRE(7 >= 7);
}
