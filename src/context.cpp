#include "mini_catch/context.hpp"

#include <cstdlib>
#include <iostream>

namespace mini_catch {

TestContext::TestContext(Reporter &reporter) : reporter_(reporter) {}

void TestContext::RecordAssertion(bool passed, const char *macro_name,
                                  const char *expression_text,
                                  SourceLocation where) {
  ++stats_.assertions;

  if (!passed) {
    ++stats_.failed_assertions;
    reporter_.AssertionFailed(
        AssertionResult{false, macro_name, expression_text, where});
  }
}

const TestStats &TestContext::GetStats() const { return stats_; }

TestContext *&CurrentContextPtr() {
  static TestContext *current_context = nullptr;
  return current_context;
}

TestContext &CurrentContext() {
  TestContext *current_context = CurrentContextPtr();
  if (!current_context) {
    std::cerr
        << "mini_catch internal error: assertion used outside a running test\n";
    std::terminate();
  }
  return *current_context;
}

} // namespace mini_catch
