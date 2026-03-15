#pragma once

#include <iosfwd>
#include <string>

#include "types.hpp"

namespace mini_catch {

class Reporter;

TestStats RunOneTestCase(const TestCase &test_case, Reporter &reporter);
int RunAllTests(std::ostream &out);
int RunTestByName(const std::string &exact_name, std::ostream &out);
int ListAllTests(std::ostream &out);

} // namespace mini_catch
