// Shares a string literal that several calls of a unit pass to the same
// inline-string parameter (docs/attributes.md, "inline_string").
//
// Pattern
//
// Each call writes its literal after its `JSR`, so a literal passed at n
// calls is in the unit n times. Hand-written 6502 code puts the call and
// its string in a subroutine of their own instead,
//
//     say@str0:
//        JSR   say
//        DC.B  $4D, $49, $53, $53, $45, $44, $21, $00
//        RTS
//
// and each call becomes `JSR say@str0`. `say` reads the string through
// the return address that the stub's `JSR` pushes, returns past it to the
// stub's `RTS`, and that returns to the caller. A call followed by its
// function's `RTS` becomes `JMP say@str0`, which returns to that
// function's caller. `JSR`, `JMP`, and `RTS` change no register and no
// flag, so the registers and zero-page bytes the caller set up before
// the call reach `say` as before, and the results `say` leaves in A, X,
// `HARGS`, the carry, or N and Z reach the code after the call. A stub
// of a noreturn callee has no `RTS`.
//
// Conditions
//
// The calls of a group pass the same bytes to the same function, with
// the same register arguments, from functions in the same section, so
// that a linker script that places the section elsewhere, or loads it at
// another time, takes the stub with its callers. The pass runs after
// `tail_call` and `apply_nz_returns`, which have left the calls with
// their strings as `JSR`s, and before `expand_long_branches`, whose
// reach is measured on the code with the calls already shorter. The
// passes after it treat a call of a stub as any call, and `shared_tails`
// and `outline_runs` move code whole, which keeps a stub's `JSR` and its
// string together.
//
// A stub's item is marked `merge` in the link metadata, so the linker
// keeps one copy of the stubs that several units make with the same
// contents and points the other units' calls at it
// (`linker::merge_identical`). The contents compared are the section's
// name and bytes and each relocation's target, so a stub that calls one
// unit's `static` function never stands in for a stub that calls
// another's of the same name.
//
// Cost
//
// A literal of S bytes, its NUL included, costs 3 + S bytes at each call.
// The stub costs 4 + S, or 3 + S with no `RTS`, and each call 3, less the
// `RTS` after each call that becomes a `JMP`. The pass makes a stub when
// that's fewer bytes, which for two calls means a literal of at least 4
// characters. Each call through a stub takes 12 more cycles, the stub's
// `JSR` and `RTS`, and 3 more where it's a `JMP`, against the 97 or more
// that `inline_str_arg` and `inline_str_ret` take at each call of a
// function that reads its string. While the callee runs, the stub's
// return address takes two more bytes of the hardware stack.
#include "passes/string_stubs.h"

#include <cstddef>
#include <map>
#include <optional>
#include <utility>

#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

struct Site {
  std::size_t fn = 0;
  std::size_t at = 0;
  // Whether the function's `RTS` follows the call.
  bool tail = false;
};

struct Group {
  ir::Call call;
  std::vector<Site> sites;
};

std::string section_of(const SectionInfos& sections, const std::string& fn) {
  const auto it = sections.find(fn);
  return it != sections.end() && it->second.section ? *it->second.section : ".text";
}

std::string key_of(const std::string& section, const ir::Call& call) {
  std::string out = section;
  out += '\0';
  out += asdl::dump(call);
  return out;
}

}  // namespace

asm_ast::Program apply_string_stubs(asm_ast::Program prog, const SectionInfos& sections,
                                    const NameSet& noreturn, std::vector<StringStub>* stubs) {
  std::vector<ir::Type_top_level>& top = prog.top_level;
  std::map<std::string, std::size_t> index;
  std::vector<Group> groups;
  for (std::size_t f = 0; f < top.size(); ++f) {
    const auto* fn = as<ir::Function>(top[f]);
    if (fn == nullptr) {
      continue;
    }
    const std::string section = section_of(sections, fn->name);
    const auto& instrs = fn->instructions;
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      const auto* call = as<ir::Call>(instrs[k]);
      if (call == nullptr || !call->inline_string) {
        continue;
      }
      const auto [it, added] = index.try_emplace(key_of(section, *call), groups.size());
      if (added) {
        groups.push_back(Group{.call = *call});
      }
      const bool tail = k + 1 < instrs.size() && isa<ir::Return>(instrs[k + 1]);
      groups[it->second].sites.push_back(Site{.fn = f, .at = k, .tail = tail});
    }
  }

  // The stubs to insert after each function, and the instructions to
  // replace, by function and index. A `JMP` replaces the `RTS` after
  // the call too.
  std::map<std::size_t, std::vector<ir::Function>> after;
  std::map<std::pair<std::size_t, std::size_t>, ir::Type_instruction> replace;
  std::map<std::string, long> counts;
  for (const Group& g : groups) {
    const long n = static_cast<long>(g.sites.size());
    const long call_size = sim::instruction_size(g.call);
    const bool ends = noreturn.contains(g.call.name);
    long tails = 0;
    for (const Site& s : g.sites) {
      tails += s.tail ? 1 : 0;
    }
    const long inline_bytes = n * call_size + tails;
    const long stub_bytes = call_size + (ends ? 0 : 1) + 3 * n;
    if (stub_bytes >= inline_bytes) {
      continue;
    }
    long& count = counts[g.call.name];
    const std::string name = g.call.name + "@str" + std::to_string(count);
    count += 1;
    std::vector<ir::Type_instruction> body{g.call};
    if (!ends) {
      // A, X, the carry, and N and Z all hold the callee's results here.
      body.push_back(ir::Return{.save_a = true, .save_x = true, .save_c = true});
    }
    const std::size_t owner = g.sites.front().fn;
    after[owner].push_back(
        ir::Function{.name = name, .is_global = false, .instructions = std::move(body)});
    if (stubs != nullptr) {
      stubs->push_back(StringStub{.name = name,
                                  .callee = g.call.name,
                                  .owner = std::get<ir::Function>(top[owner]).name});
    }
    for (const Site& s : g.sites) {
      if (s.tail) {
        replace.emplace(std::make_pair(s.fn, s.at),
                        ir::Jump{.target = name, .reg_args = g.call.reg_args});
      } else {
        replace.emplace(std::make_pair(s.fn, s.at),
                        ir::Call{.name = name,
                                 .reg_args = g.call.reg_args,
                                 .preserves = g.call.preserves,
                                 .inline_string = std::nullopt});
      }
    }
  }
  if (after.empty()) {
    return prog;
  }

  std::vector<ir::Type_top_level> out;
  out.reserve(top.size() + after.size());
  for (std::size_t f = 0; f < top.size(); ++f) {
    if (auto* fn = as<ir::Function>(top[f])) {
      std::vector<ir::Type_instruction>& instrs = fn->instructions;
      std::vector<ir::Type_instruction> rewritten;
      rewritten.reserve(instrs.size());
      for (std::size_t k = 0; k < instrs.size(); ++k) {
        const auto it = replace.find(std::make_pair(f, k));
        if (it == replace.end()) {
          rewritten.push_back(std::move(instrs[k]));
          continue;
        }
        const bool jump = isa<ir::Jump>(it->second);
        rewritten.push_back(it->second);
        if (jump) {
          k += 1;  // the `RTS` that the `JMP` replaces
        }
      }
      instrs = std::move(rewritten);
    }
    out.push_back(std::move(top[f]));
    if (const auto it = after.find(f); it != after.end()) {
      for (ir::Function& stub : it->second) {
        out.push_back(std::move(stub));
      }
    }
  }
  top = std::move(out);
  return prog;
}

}  // namespace c6502::passes
