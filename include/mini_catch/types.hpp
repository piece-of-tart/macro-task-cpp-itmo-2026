#pragma once

#include <exception>
#include <functional>
#include <string>

namespace mini_catch {

struct SourceLocation {
  const char *file;
  int line;
};

struct AssertionResult {
  bool passed;
  std::string macro_name;
  std::string expression;
  SourceLocation where;
};

struct TestCase {
  using FuncType = std::function<void()>;

  std::string name;
  std::function<void()> func;
};

struct TestStats {
  int assertions = 0;
  int failed_assertions = 0;
};

struct RunStats {
  int total_tests = 0;
  int failed_tests = 0;
  int total_assertions = 0;
};

class RequireFailure final : public std::exception {
public:
  const char *what() const noexcept override;
};

} // namespace mini_catch