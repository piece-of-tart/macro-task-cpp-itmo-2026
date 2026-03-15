#pragma once

#include <string>
#include <vector>

#include "types.hpp"

namespace mini_catch {

class Registry {
public:
  static Registry &Instance();

  void AddTest(std::string name,  TestCase::FuncType func);

  const std::vector<TestCase> &GetTests() const;

private:
  std::vector<TestCase> tests_;
};

class AutoReg {
public:
  AutoReg(const char *name, TestCase::FuncType func);
};

} // namespace mini_catch
