// Prints one function's asm after each pass of the asm pipeline, for
// `c6502cpp compile --dump-asm FUNCTION`.
#pragma once

#include <iosfwd>
#include <string>
#include <string_view>

#include "asm_ast.h"

namespace c6502::passes::asm_dump {

// Turns the dump of the function `function` on for the calling thread,
// written to `out`, for the lifetime of the block. An empty name leaves
// it off.
class Scope {
 public:
  Scope(std::string function, std::ostream& out);
  ~Scope();
  Scope(const Scope&) = delete;
  Scope& operator=(const Scope&) = delete;

 private:
  bool open_ = false;
};

// Turns the calling thread's dump off for the lifetime of the block, so
// that a trial compile (return_order.h) writes nothing.
class Pause {
 public:
  Pause();
  ~Pause();
  Pause(const Pause&) = delete;
  Pause& operator=(const Pause&) = delete;

 private:
  // The dump that was on, as the .cpp's own state type, or null.
  void* paused_;
};

// Writes "after <pass>" and the dumped function's instructions, one to
// a line, or "after <pass>: no change" when they're the ones the last
// dump wrote. Does nothing when no dump is on, or `prog` doesn't hold
// the function.
void after(std::string_view pass, const asm_ast::Program& prog);
void after(std::string_view pass, const asm_ast::Function& fn);

// Writes "== <title>" and the dumped function's instructions as a stage
// of the pipeline starts, or "no change" in place of the instructions
// when they're the ones the last dump wrote.
void section(std::string_view title, const asm_ast::Program& prog);

// Returns `ins` as a line of 6502 assembly where it is one 6502
// instruction, with a pseudo operand written as its name and byte
// offset, and otherwise as the node's repr.
std::string line(const asm_ast::Type_instruction& ins);

}  // namespace c6502::passes::asm_dump
