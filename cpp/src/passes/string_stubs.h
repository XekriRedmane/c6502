// Shares the string after the JSR among the calls of a unit that pass
// the same literal to the same function, through a stub that holds the
// call and the string once.
#pragma once

#include <string>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/sections.h"

namespace c6502::passes {

// A stub that `apply_string_stubs` made: its name, the function its
// `JSR` calls, and the first function that calls the stub, whose symbol
// codegen.cpp copies for it.
struct StringStub {
  std::string name;
  std::string callee;
  std::string owner;
  bool operator==(const StringStub&) const = default;
};

// Returns `prog` with each group of calls that pass the same inline
// string to the same function, from functions in the same section,
// made calls of one stub `<callee>@str<n>` when that takes fewer bytes,
// as the comment at the top of string_stubs.cpp describes. `sections`
// gives each function's section, and a function with no entry is in
// `.text`. A stub of a callee in `noreturn` ends with its string. Each
// stub made is appended to `stubs` when it isn't null.
asm_ast::Program apply_string_stubs(asm_ast::Program prog, const SectionInfos& sections,
                                    const NameSet& noreturn,
                                    std::vector<StringStub>* stubs = nullptr);

}  // namespace c6502::passes
