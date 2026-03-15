#pragma once

#include "types.hpp"

namespace mini_catch {

void CheckImpl(bool condition, const char *macro_name,
               const char *expression_text, SourceLocation where);

void RequireImpl(bool condition, const char *macro_name,
                 const char *expression_text, SourceLocation where);

} // namespace mini_catch
