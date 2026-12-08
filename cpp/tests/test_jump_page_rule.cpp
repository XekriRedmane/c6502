// The rule that keeps every operand of `JMP (addr)` off an address whose
// low byte is $FF, where the NMOS 6502 reads the target's high byte from
// the start of the page: the linker moves an object it places, and
// rejects a pointer it can't move, and the assembler rejects a constant
// one.
#include <cstdint>
#include <functional>
#include <optional>
#include <string>

#include "binutils/assembler.h"
#include "binutils/elf.h"
#include "binutils/ld.h"
#include "doctest.h"
#include "errors.h"
#include "passes/linker.h"
#include "passes/runtime_library.h"

namespace {

namespace elf = ::c6502::binutils::elf;
namespace ld = ::c6502::binutils::ld;
namespace linker = ::c6502::passes::linker;
using ::c6502::CompileError;
using ::c6502::binutils::assembler::assemble;

std::string error_of(const std::function<void()>& f) {
  try {
    f();
  } catch (const CompileError& e) {
    return e.python_type() + ": " + e.what();
  }
  return "no error";
}

bool contains(const std::string& text, const std::string& needle) {
  return text.find(needle) != std::string::npos;
}

// Returns a unit whose `vec`, the pointer `main` jumps through, follows
// `pad` zero bytes at the end of .text.
std::string vec_unit(int pad) {
  std::string text = "main:\n  SUBROUTINE\n  JMP (vec)\ntarget:\n  SUBROUTINE\n  RTS\n";
  if (pad > 0) {
    text += "pad:\n  DC.B 0";
    for (int k = 1; k < pad; ++k) text += ",0";
    text += "\n";
  }
  return text + "vec:\n  DC.W target\n";
}

std::int64_t vec_at(int pad) {
  const elf::ElfFile exe = linker::link_objects({{"v.o", assemble(vec_unit(pad), "v.asm")}},
                                                std::nullopt);
  for (const auto& s : exe.symbols) {
    if (s->name == "vec") return s->value;
  }
  FAIL("the executable has no vec");
  return 0;
}

}  // namespace

TEST_CASE("jump_page_rule: the linker moves a JMP (addr) operand off $xxFF") {
  // `pad` zero bytes in front of `vec` would put it at $xxFF.
  const std::int64_t base = vec_at(0);
  int pad = static_cast<int>((0xFF - base) & 0xFF);
  if (pad == 0) pad = 0x100;
  CHECK(vec_at(pad - 1) == base + pad - 1);
  CHECK(vec_at(pad) == base + pad + 1);
  CHECK((vec_at(pad) & 0xFF) == 0x00);
}

TEST_CASE("jump_page_rule: a JMP (addr) operand fixed at $xxFF is an error") {
  const elf::ElfFile obj = assemble("main:\n  SUBROUTINE\n  JMP (vec)\n", "v.asm");
  ld::Names defsyms;
  defsyms.insert_or_assign("vec", 0x12FF);
  const auto link = [&] { linker::link_objects({{"v.o", obj}}, std::nullopt, 0x0800, defsyms); };
  const std::string err = error_of(link);
  CHECK(contains(err, "LinkError: v.o: .text+$0001: `JMP (vec)` reads its target from $12FF"));
  CHECK(contains(err, "here from $1200"));
  defsyms.insert_or_assign("vec", 0x1300);
  CHECK(error_of(link) == "no error");
}

// The runtime library's `icall` is `JMP (DPTR)`, and its operand is a
// relocation that `ld::relocate` checks like any other. `choose_layout`
// takes DPTR from below $80, so the check never fails on it.
TEST_CASE("jump_page_rule: the linker checks the operand of icall's JMP (DPTR)") {
  const elf::ElfFile lib = assemble(::c6502::passes::library_text({"icall"}), "runtime.o");
  int jumps = 0;
  for (const elf::SectionPtr& sec : lib.sections) {
    for (const elf::Reloc* r : ld::indirect_jumps(*sec, lib.symbols)) {
      CHECK(r->symbol->name == "DPTR");
      CHECK(r->addend == 0);
      ++jumps;
    }
  }
  CHECK(jumps == 1);
}

TEST_CASE("jump_page_rule: the assembler rejects JMP ($xxFF)") {
  CHECK(contains(error_of([] { assemble("main:\n  SUBROUTINE\n  JMP ($12FF)\n"); }),
                 "AssemblerError: <input>:3: JMP ($12FF) would take the target's high byte "
                 "from $1200"));
  CHECK(error_of([] { assemble("main:\n  SUBROUTINE\n  JMP ($1300)\n"); }) == "no error");
}
