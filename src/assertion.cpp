#include "mini_catch/assertion.hpp"

#include "mini_catch/context.hpp"

namespace mini_catch {

void CheckImpl(bool condition, const char *macro_name,
               const char *expression_text, SourceLocation where) {
  CurrentContext().RecordAssertion(condition, macro_name, expression_text,
                                   where);
}

void RequireImpl(bool condition, const char *macro_name,
                 const char *expression_text, SourceLocation where) {
  CurrentContext().RecordAssertion(condition, macro_name, expression_text,
                                   where);
  if (!condition) {
    throw RequireFailure{};
  }
}

const char *RequireFailure::what() const noexcept {
  return "mini_catch REQUIRE failed";
}

} // namespace mini_catch
