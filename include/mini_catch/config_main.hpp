#pragma once

#include <cstring>
#include <iostream>

#include "api.hpp"

int main(int argc, char **argv) {
  if (argc == 2 && std::strcmp(argv[1], "--list-tests") == 0) {
    return ::mini_catch::ListAllTests(std::cout);
  }

  if (argc == 3 && std::strcmp(argv[1], "--run-test") == 0) {
    return ::mini_catch::RunTestByName(argv[2], std::cout);
  }

  if (argc == 2 && std::strncmp(argv[1], "--run-test=", 11) == 0) {
    return ::mini_catch::RunTestByName(argv[1] + 11, std::cout);
  }

  return ::mini_catch::RunAllTests(std::cout);
}
