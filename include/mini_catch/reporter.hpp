#pragma once

#include <exception>
#include <iosfwd>
#include <string>

#include "types.hpp"

namespace mini_catch {

class Reporter {
public:
  explicit Reporter(std::ostream &out);

  void TestStarted(const TestCase &test_case);
  void AssertionFailed(const AssertionResult &assertion_result);
  void UnhandledStdException(const std::string &test_name,
                             const std::exception &exception);
  void UnhandledUnknownException(const std::string &test_name);
  void TestFinished(const TestCase &test_case, const TestStats &test_stats);
  void Summary(const RunStats &run_stats);

private:
  std::ostream &out_;
};

} // namespace mini_catch