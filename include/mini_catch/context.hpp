#pragma once

#include "reporter.hpp"
#include "types.hpp"

namespace mini_catch {

class TestContext {
public:
  explicit TestContext(Reporter &reporter);

  void RecordAssertion(bool passed, const char *macro_name,
                       const char *expression_text, SourceLocation where);

  const TestStats &GetStats() const;

private:
  Reporter &reporter_;
  TestStats stats_;
};

TestContext *&CurrentContextPtr();
TestContext &CurrentContext();

} // namespace mini_catch
