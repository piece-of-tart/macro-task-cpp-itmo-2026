#include "mini_catch/runner.hpp"

#include "mini_catch/context.hpp"
#include "mini_catch/registry.hpp"
#include "mini_catch/reporter.hpp"

#include <exception>
#include <ostream>

namespace mini_catch {

TestStats RunOneTestCase(const TestCase &test_case, Reporter &reporter) {
  reporter.TestStarted(test_case);

  TestContext test_context(reporter);
  CurrentContextPtr() = &test_context;

  bool runtime_failure = false;

  try {
    test_case.func();
  } catch (const RequireFailure &) {
  } catch (const std::exception &exception) {
    runtime_failure = true;
    reporter.UnhandledStdException(test_case.name, exception);
  } catch (...) {
    runtime_failure = true;
    reporter.UnhandledUnknownException(test_case.name);
  }

  CurrentContextPtr() = nullptr;

  TestStats final_stats = test_context.GetStats();
  if (runtime_failure && final_stats.failed_assertions == 0) {
    final_stats.failed_assertions += 1;
  }

  reporter.TestFinished(test_case, final_stats);
  return final_stats;
}

int RunAllTests(std::ostream &out) {
  Reporter reporter(out);
  RunStats run_stats;

  for (const TestCase &test_case : Registry::Instance().GetTests()) {
    ++run_stats.total_tests;
    const TestStats test_stats = RunOneTestCase(test_case, reporter);
    run_stats.total_assertions += test_stats.assertions;
    if (test_stats.failed_assertions > 0) {
      ++run_stats.failed_tests;
    }
  }

  reporter.Summary(run_stats);
  return run_stats.failed_tests == 0 ? 0 : 1;
}

int RunTestByName(const std::string &exact_name, std::ostream &out) {
  Reporter reporter(out);
  RunStats run_stats;

  for (const TestCase &test_case : Registry::Instance().GetTests()) {
    if (test_case.name != exact_name) {
      continue;
    }

    ++run_stats.total_tests;
    const TestStats test_stats = RunOneTestCase(test_case, reporter);
    run_stats.total_assertions += test_stats.assertions;
    if (test_stats.failed_assertions > 0) {
      ++run_stats.failed_tests;
    }

    reporter.Summary(run_stats);
    return run_stats.failed_tests == 0 ? 0 : 1;
  }

  out << "mini_catch: no such test case: " << exact_name << '\n';
  return 2;
}

int ListAllTests(std::ostream &out) {
  for (const TestCase &test_case : Registry::Instance().GetTests()) {
    out << test_case.name << '\n';
  }
  return 0;
}

} // namespace mini_catch
