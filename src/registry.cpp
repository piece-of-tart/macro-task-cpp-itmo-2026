#include "mini_catch/registry.hpp"

#include <utility>

namespace mini_catch {

Registry &Registry::Instance() {
  static Registry registry;
  return registry;
}

void Registry::AddTest(std::string name, TestCase::FuncType func) {
  tests_.push_back(TestCase{std::move(name), std::move(func)});
}

const std::vector<TestCase> &Registry::GetTests() const { return tests_; }

AutoReg::AutoReg(const char *name, TestCase::FuncType func) {
  Registry::Instance().AddTest(name, std::move(func));
}

} // namespace mini_catch
