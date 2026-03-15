#include "mini_catch/reporter.hpp"

#include <ostream>

namespace mini_catch {

Reporter::Reporter(std::ostream &out) : out_(out) {}

void Reporter::TestStarted(const TestCase &test_case) {
  out_ << "[ RUN      ] " << test_case.name << '\n';
}

void Reporter::AssertionFailed(const AssertionResult &assertion_result) {
  out_ << "  " << assertion_result.macro_name << " failed\n"
       << "    expression: " << assertion_result.expression << '\n'
       << "    location  : " << assertion_result.where.file << ":"
       << assertion_result.where.line << '\n';
}

void Reporter::UnhandledStdException(const std::string &test_name,
                                     const std::exception &exception) {
  out_ << "  Unhandled std::exception in test \"" << test_name << "\"\n"
       << "    what(): " << exception.what() << '\n';
}

void Reporter::UnhandledUnknownException(const std::string &test_name) {
  out_ << "  Unhandled unknown exception in test \"" << test_name << "\"\n";
}

void Reporter::TestFinished(const TestCase &test_case,
                            const TestStats &test_stats) {
  if (test_stats.failed_assertions == 0) {
    out_ << "[       OK ] " << test_case.name << " (" << test_stats.assertions
         << " assertions)\n";
  } else {
    out_ << "[  FAILED  ] " << test_case.name << " ("
         << test_stats.failed_assertions << " failed out of "
         << test_stats.assertions << " assertions)\n";
  }
}

void Reporter::Summary(const RunStats &run_stats) {
  out_ << "\n========== summary ==========\n"
       << "tests      : " << run_stats.total_tests << '\n'
       << "failed     : " << run_stats.failed_tests << '\n'
       << "assertions : " << run_stats.total_assertions << '\n';
}

} // namespace mini_catch
