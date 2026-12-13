// Checks the memory half of `passes::effects`, `memory_effects`, and the
// alias query built on it, against the code `asm_to_asm2` and `asm_emit`
// write. The code of each instruction runs on the symbolic 6502 of
// symbolic_6502.h, where the address of every byte the code reads or
// writes is a function of the starting state. A location the table
// lists has an address function too, given below by the state at the
// instruction's start, such as FP plus the offset for a `Frame` byte.
//
// The proof shows these claims for every starting state in which FP,
// SSP, DPTR, and the pointer at $80 hold an address from $0100 to $FEFF
// and no write lands in the code. The first condition keeps a store
// through FP from changing FP before the next store reads it, and the
// second keeps a store from changing an instruction's operand.
//
// - The address of each write equals the address of a location the
//   table lists as written. The symbolic machine changes memory only
//   through its writes, so every byte that no listed location names
//   keeps its value.
// - The address of each read equals the address of a location the table
//   lists as read.
// - Each byte the table lists as written is written on every way
//   through the code, so a pass may take such a write as certain.
//
// Two address functions are compared as BDDs, which are canonical, so a
// comparison decides the equality for every state the proof covers. A
// location of a call, and the "any byte" of a form the emitter rejects,
// cover every address.
//
// The alias query assumes more about what the program's pointers, FP,
// and SSP hold. The last case here proves each "no alias" answer of
// `may_alias` from the addresses where they show it, and names the
// assumption behind every other one.
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "emitted_forms.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "symbolic_6502.h"

namespace ir = c6502::asm_ast;
namespace sym = c6502::symbolic;
using namespace c6502::passes;
using namespace c6502::emitted_forms;
using c6502::asdl::as;
using c6502::asdl::isa;

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};

std::string name_of(const ir::Type_instruction& instr) { return c6502::asdl::dump(instr); }
std::string name_of(const ir::Type_operand& op) { return c6502::asdl::dump(op); }

// The address functions of the locations, in the starting state of one
// machine.
class Addresses {
 public:
  explicit Addresses(sym::Machine& m) : m_(m) {}

  // The two bytes at `z` and `z+1` in page 0, the way `(zp),Y` reads a
  // pointer.
  sym::Word pointer(c6502::asdl::Int z) {
    const sym::Byte lo = m_.initial(sym::Word(static_cast<int>(z & 0xFF)));
    const sym::Byte hi = m_.initial(sym::Word(static_cast<int>((z + 1) & 0xFF)));
    return sym::Word(lo) | (sym::Word(hi) << 8);
  }

  static sym::Word constant(c6502::asdl::Int v) { return sym::Word(static_cast<int>(v & 0xFFFF)); }

  // Returns the address of the byte the operand names, or none for an
  // operand that names no byte.
  std::optional<sym::Word> of(const ir::Type_operand& op) {
    const auto symbol = [](const std::string& name) { return kAddresses.at(name); };
    switch (ir::kind(op)) {
      case ir::Kind_operand::Data: {
        const auto& d = std::get<ir::Data>(op);
        return constant(symbol(d.name) + d.offset);
      }
      case ir::Kind_operand::ZP: {
        const auto& z = std::get<ir::ZP>(op);
        return constant(z.address + z.offset);
      }
      case ir::Kind_operand::Frame:
        return pointer(symbol("FP")) + constant(std::get<ir::Frame>(op).offset);
      case ir::Kind_operand::Stack:
        return pointer(symbol("SSP")) + constant(std::get<ir::Stack>(op).offset);
      case ir::Kind_operand::Indirect:
        return pointer(symbol("DPTR")) + constant(std::get<ir::Indirect>(op).offset);
      case ir::Kind_operand::IndirectY:
        return pointer(symbol("DPTR")) + sym::Word(m_.start_y());
      case ir::Kind_operand::IndirectZp: {
        const auto& p = std::get<ir::IndirectZp>(op);
        return pointer(p.address) + constant(p.offset);
      }
      case ir::Kind_operand::IndirectZpY:
        return pointer(std::get<ir::IndirectZpY>(op).address) + sym::Word(m_.start_y());
      case ir::Kind_operand::IndexedData: {
        const auto& x = std::get<ir::IndexedData>(op);
        const sym::Byte& index = isa<ir::X>(x.index) ? m_.start_x() : m_.start_y();
        return constant(symbol(x.name) + x.offset) + sym::Word(index);
      }
      default:
        return std::nullopt;
    }
  }

  // The states the proof covers: those in which FP, SSP, DPTR, and the
  // pointer at $80 hold an address from $0100 to $FEFF, so that no byte
  // at an offset of 0 to 255 from them is in zero page, where they are
  // kept. A store through FP at FP = $FFFF would otherwise change FP
  // before the next byte's store reads it. `may_alias` makes the same
  // assumption, that the soft stack and the pointers' bytes are apart.
  sym::Node assumption() {
    sym::Bdd& d = sym::bdd();
    sym::Node out = sym::kTrue;
    for (const char* name : {"SSP", "FP", "DPTR"}) {
      out = d.and_(out, sane(kAddresses.at(name)));
    }
    return d.and_(out, sane(0x80));
  }

  // Returns the states in which the location `loc` names the byte at
  // `addr`.
  sym::Node same(const MemLoc& loc, const sym::Word& addr) {
    switch (loc.kind) {
      case MemLoc::Kind::kOperand: {
        const std::optional<sym::Word> a = of(loc.op);
        return a ? (*a == addr).n : sym::kFalse;
      }
      case MemLoc::Kind::kHardwareStack:
        return ((addr >> 8) == sym::Word(1)).n;
      case MemLoc::Kind::kObject:
        return sym::kFalse;
      case MemLoc::Kind::kCallRead:
      case MemLoc::Kind::kCallWrite:
      case MemLoc::Kind::kAny:
        return sym::kTrue;
    }
    return sym::kFalse;
  }

  sym::Node same(const std::vector<MemLoc>& locs, const sym::Word& addr) {
    sym::Node out = sym::kFalse;
    for (const MemLoc& l : locs) out = sym::bdd().or_(out, same(l, addr));
    return out;
  }

  // Returns whether `holds` is true in every state of `cond` that the
  // proof covers.
  bool always(sym::Node cond, sym::Node holds) {
    sym::Bdd& d = sym::bdd();
    return d.and_(d.and_(cond, assumption()), d.not_(holds)) == sym::kFalse;
  }

 private:
  // Returns the states in which the pointer at `z` is from $0100 to
  // $FEFF.
  sym::Node sane(c6502::asdl::Int z) {
    const sym::Byte hi = m_.initial(sym::Word(static_cast<int>((z + 1) & 0xFF)));
    sym::Bdd& d = sym::bdd();
    return d.and_(d.not_((sym::Word(hi) == sym::Word(0)).n), d.not_((sym::Word(hi) == sym::Word(0xFF)).n));
  }

  sym::Machine& m_;
};

// Returns the claims of `listed` that the runs refute.
std::vector<std::string> refuted(const MemEffects& listed, sym::Machine& m,
                                 const std::vector<sym::Outcome>& outcomes) {
  Addresses addresses(m);
  std::vector<std::string> out;
  for (const sym::Outcome& o : outcomes) {
    for (const sym::Write& w : o.writes) {
      if (!addresses.always(o.cond, addresses.same(listed.writes, w.addr))) {
        out.push_back("a write goes to an address that no location listed as written names");
      }
    }
    for (const sym::Word& r : o.reads) {
      if (!addresses.always(o.cond, addresses.same(listed.reads, r))) {
        out.push_back("a read is of an address that no location listed as read names");
      }
    }
  }
  return out;
}

// Returns the byte locations the table lists that some way through the
// code doesn't write or read. A pass may then take each byte the table
// lists as written to be written whenever the code runs.
std::vector<std::string> unused(const MemEffects& listed, sym::Machine& m,
                                const std::vector<sym::Outcome>& outcomes) {
  Addresses addresses(m);
  sym::Bdd& d = sym::bdd();
  std::vector<std::string> out;
  const auto check = [&](const std::vector<MemLoc>& locs, bool write) {
    for (const MemLoc& l : locs) {
      if (l.kind != MemLoc::Kind::kOperand && l.kind != MemLoc::Kind::kHardwareStack) continue;
      for (const sym::Outcome& o : outcomes) {
        sym::Node used = sym::kFalse;
        if (write) {
          for (const sym::Write& w : o.writes) used = d.or_(used, addresses.same(l, w.addr));
        } else {
          for (const sym::Word& r : o.reads) used = d.or_(used, addresses.same(l, r));
        }
        if (!addresses.always(o.cond, used)) {
          out.push_back((write ? "unwritten " : "unread ") + name_of(l.op));
          break;
        }
      }
    }
  };
  check(listed.writes, true);
  check(listed.reads, false);
  return out;
}

// The forms of `Ret`, whose code the proof runs up to its `RTS`.
std::vector<ir::Type_instruction> rets() {
  return {ir::Ret{.arg_bytes = 1, .local_bytes = 2},
          ir::Ret{.arg_bytes = 2, .local_bytes = 0, .save_a = true},
          ir::Ret{.arg_bytes = 0,
                  .local_bytes = 4,
                  .save_a = true,
                  .save_x = true,
                  .callee_saved_addrs = {0x90, 0x91},
                  .save_c = true,
                  .save_y = true}};
}

bool is_any(const MemEffects& e) {
  return e.reads == std::vector<MemLoc>{MemLoc{}} && e.writes == std::vector<MemLoc>{MemLoc{}};
}

// Runs `code` and returns the claims of `listed` its runs refute.
std::vector<std::string> prove(const std::string& code, const MemEffects& listed) {
  sym::Machine m(code, kCode, true);
  const std::vector<sym::Outcome> outcomes = m.run_all();
  return refuted(listed, m, outcomes);
}

std::vector<std::string> prove(const ir::Type_instruction& instr, const MemEffects& listed) {
  std::optional<std::string> code = code_of(instr);
  REQUIRE(code.has_value());
  if (isa<ir::Ret>(instr)) {
    REQUIRE(code->back() == '\x60');
    code->pop_back();
  }
  return prove(*code, listed);
}

// `JSR g; JMP end; g: LDA ($80),Y; STA o; RTS`, at `kCode`: a call of
// a function that reads through a pointer and writes a global. A write
// through the pointer could reach the return address on the hardware
// stack, and the symbolic machine can't follow an `RTS` to an address
// that differs between states.
std::string call_code() {
  const auto lo = [](std::int64_t a) { return static_cast<char>(a & 0xFF); };
  const auto hi = [](std::int64_t a) { return static_cast<char>(a >> 8); };
  const int g = kCode + 6;
  const int end = kCode + 12;
  const std::int64_t o = kAddresses.at("o");
  return std::string{'\x20', lo(g), hi(g), '\x4C', lo(end), hi(end), '\xB1', '\x80',
                     '\x8D', lo(o), hi(o), '\x60'};
}

}  // namespace

TEST_CASE("memory effects: proven for every starting state of the emitted code") {
  int proven = 0;
  int rejected = 0;
  std::vector<ir::Type_instruction> forms = instructions();
  for (const auto& r : rets()) forms.push_back(r);
  for (const ir::Type_instruction& instr : forms) {
    CAPTURE(name_of(instr));
    const MemEffects e = memory_effects(instr);
    std::optional<std::string> code = code_of(instr);
    if (!code) {
      ++rejected;
      CHECK(is_any(e));
      continue;
    }
    if (isa<ir::Ret>(instr)) {
      REQUIRE(code->back() == '\x60');
      code->pop_back();
    }
    sym::Machine m(*code, kCode, true);
    std::vector<sym::Outcome> outcomes;
    try {
      outcomes = m.run_all();
    } catch (const sym::Unsupported& u) {
      FAIL_CHECK(u.what());
      continue;
    }
    const std::vector<std::string> wrong = refuted(e, m, outcomes);
    CHECK(wrong.empty());
    for (const std::string& w : wrong) MESSAGE(w);
    if (!isa<ir::Ret>(instr)) {
      const std::vector<std::string> loose = unused(e, m, outcomes);
      CHECK(loose.empty());
      for (const std::string& w : loose) MESSAGE(w);
    }
    if (wrong.empty()) ++proven;
  }
  MESSAGE("forms proven: " << proven << ", forms the emitter rejects: " << rejected);
  CHECK(proven + rejected == static_cast<int>(forms.size()));
}

TEST_CASE("memory effects: a call's locations cover what the called function does") {
  const ir::Type_instruction call = ir::Call{.name = "g"};
  const MemEffects table = memory_effects(call);
  CHECK(prove(call_code(), table).empty());
  CHECK(!prove(call_code(), MemEffects{.reads = table.reads, .writes = {}}).empty());
  CHECK(!prove(call_code(),
               MemEffects{.reads = table.reads,
                          .writes = {MemLoc{.kind = MemLoc::Kind::kHardwareStack}}})
             .empty());
  CHECK(!prove(call_code(),
               MemEffects{.reads = {MemLoc{.kind = MemLoc::Kind::kHardwareStack}},
                          .writes = table.writes})
             .empty());
}

TEST_CASE("memory effects: the proof refutes a table that misses a byte") {
  const auto byte = [](ir::Type_operand op) { return operand_loc(op); };
  const ir::Type_operand frame3 = ir::Frame{.offset = 3};
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  struct Mutant {
    const char* what;
    ir::Type_instruction instr;
    std::optional<std::vector<MemLoc>> reads;
    std::optional<std::vector<MemLoc>> writes;
  };
  const Mutant mutants[] = {
      {.what = "a store through (zp),Y listed as writing only its pointer",
       .instr = ir::Mov{.src = kA, .dst = ir::IndirectZp{.address = 0x80, .offset = 2}},
       .writes = std::vector<MemLoc>{byte(ir::ZP{.address = 0x80}), byte(ir::ZP{.address = 0x81})}},
      {.what = "a DEC m,X listed as writing m alone",
       .instr = ir::Dec{.dst = ir::IndexedData{.name = "tab", .offset = 1, .index = ir::X{}}},
       .writes = std::vector<MemLoc>{byte(ir::Data{.name = "tab", .offset = 1})}},
      {.what = "a store through abs,Y listed as indexed by X",
       .instr = ir::Mov{.src = kA, .dst = ir::IndexedData{.name = "tab", .offset = 1, .index = ir::Y{}}},
       .writes = std::vector<MemLoc>{byte(ir::IndexedData{.name = "tab", .offset = 1, .index = ir::X{}})}},
      {.what = "a LoadAddress listed as writing the pointer's low byte alone",
       .instr = ir::LoadAddress{.src = ir::Data{.name = "m", .offset = 2}, .dst = o},
       .writes = std::vector<MemLoc>{byte(o)}},
      {.what = "a load from the frame listed without its read of FP",
       .instr = ir::Mov{.src = frame3, .dst = kA},
       .reads = std::vector<MemLoc>{byte(frame3)}},
      {.what = "a store to the frame listed as writing the next byte",
       .instr = ir::Mov{.src = kA, .dst = frame3},
       .writes = std::vector<MemLoc>{byte(ir::Frame{.offset = 4})}},
      {.what = "a PHA listed as writing nothing", .instr = ir::Push{.src = kA},
       .writes = std::vector<MemLoc>{}},
      {.what = "a prologue listed without the save of FP",
       .instr = ir::FunctionPrologue{.arg_bytes = 0, .local_bytes = 3, .callee_saved_addrs = {0x90}},
       .writes = std::vector<MemLoc>{byte(ir::Data{.name = "SSP", .offset = 0}),
                                     byte(ir::Data{.name = "SSP", .offset = 1}),
                                     byte(ir::Data{.name = "FP", .offset = 0}),
                                     byte(ir::Data{.name = "FP", .offset = 1}),
                                     byte(ir::Stack{.offset = -4})}},
  };
  for (const Mutant& mutant : mutants) {
    const std::string what = mutant.what;
    CAPTURE(what);
    const MemEffects table = memory_effects(mutant.instr);
    MemEffects wrong = table;
    if (mutant.reads) wrong.reads = *mutant.reads;
    if (mutant.writes) wrong.writes = *mutant.writes;
    REQUIRE(!(wrong.reads == table.reads && wrong.writes == table.writes));
    CHECK(prove(mutant.instr, table).empty());
    CHECK(!prove(mutant.instr, wrong).empty());
  }
}

namespace {

// Returns the convention that keeps two byte operands apart when their
// addresses can be equal, or null when none does.
const char* assumption(const ir::Type_operand& a, const ir::Type_operand& b) {
  for (const auto& [p, q] : {std::pair{&a, &b}, std::pair{&b, &a}}) {
    const auto* d = as<ir::Data>(*q);
    const bool zero_page = isa<ir::ZP>(*q) || (d != nullptr && is_zp_symbol(d->name));
    if (isa<ir::Frame, ir::Stack>(*p) && zero_page) {
      return "FP and SSP point into the soft stack, at $0800 or above";
    }
    if (isa<ir::Frame>(*p) && isa<ir::Stack>(*q)) {
      return "a frame's bytes and the bytes passed on the soft stack are apart";
    }
    if (isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(*p) && zero_page) {
      return "no pointer points into the register allocator's pool or at the runtime's bytes";
    }
  }
  return nullptr;
}

std::vector<ir::Type_operand> byte_operands() {
  std::vector<ir::Type_operand> out;
  for (const ir::Type_operand& op : operands()) {
    if (isa<ir::Data, ir::ZP, ir::Frame, ir::Stack, ir::Indirect, ir::IndirectY, ir::IndirectZp,
            ir::IndirectZpY, ir::IndexedData>(op)) {
      out.push_back(op);
    }
  }
  const std::vector<ir::Type_operand> more = {
      ir::Data{.name = "FP", .offset = 0},      ir::Data{.name = "SSP", .offset = 1},
      ir::Data{.name = "DPTR", .offset = 0},    ir::Data{.name = "HARGS", .offset = 3},
      ir::Data{.name = "m", .offset = 2},       ir::Data{.name = "o", .offset = 0},
      ir::ZP{.address = 0x80, .offset = 0},     ir::ZP{.address = 0x81, .offset = 0},
      ir::ZP{.address = 0x02, .offset = 0},     ir::ZP{.address = 0x24, .offset = 1},
      ir::Frame{.offset = 4},                   ir::Stack{.offset = -1},
      ir::Stack{.offset = 4},                   ir::Indirect{.offset = 3},
      ir::IndirectZp{.address = 0x84, .offset = 0},
      ir::IndirectZp{.address = 0x80, .offset = 3}};
  out.insert(out.end(), more.begin(), more.end());
  return out;
}

}  // namespace

TEST_CASE("memory effects: each answer of may_alias that two bytes are apart is proven or assumed") {
  const AsmContext ctx;
  sym::Machine m("", kCode);
  Addresses addresses(m);
  const std::vector<ir::Type_operand> ops = byte_operands();
  int proven = 0;
  int aliased = 0;
  std::map<std::string, int> assumed;
  for (const ir::Type_operand& a : ops) {
    for (const ir::Type_operand& b : ops) {
      CAPTURE(name_of(a));
      CAPTURE(name_of(b));
      const sym::Word ta = *addresses.of(a);
      const sym::Word tb = *addresses.of(b);
      const bool alias = may_alias(a, b, ctx);
      CHECK(alias == may_alias(b, a, ctx));
      if (ta.b == tb.b) {
        CHECK(alias);
        continue;
      }
      if (alias) {
        ++aliased;
        continue;
      }
      // The equality of two addresses through different pointers is a
      // BDD exponential in the pointers' width, so a pair that an
      // assumption keeps apart isn't proven as well.
      if (const char* why = assumption(a, b)) {
        ++assumed[why];
        continue;
      }
      CHECK((ta == tb).n == sym::kFalse);
      ++proven;
    }
  }
  // The hardware stack, as the byte at $0100 plus a free byte.
  const sym::Word page_one = sym::Word(0x100) + sym::Word(m.start_x());
  const MemLoc stack{.kind = MemLoc::Kind::kHardwareStack};
  for (const ir::Type_operand& b : ops) {
    CAPTURE(name_of(b));
    if (may_alias(stack, b, ctx)) continue;
    if (isa<ir::Frame, ir::Stack>(b)) {
      ++assumed["FP and SSP point into the soft stack, at $0800 or above"];
    } else if (isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(b)) {
      ++assumed["no pointer points into page 1"];
    } else {
      CHECK((page_one == *addresses.of(b)).n == sym::kFalse);
      ++proven;
    }
  }
  MESSAGE("pairs proven apart: " << proven << ", pairs taken to alias: " << aliased);
  for (const auto& [why, n] : assumed) MESSAGE("pairs apart by assumption, " << n << ": " << why);
  CHECK(proven > 0);
}

TEST_CASE("memory effects: a direct call reaches neither the caller's private slots nor DPTR") {
  const AsmContext ctx;
  const NameSet taken = {"__local_f__u"};
  const MayAliasOptions options{.local_prefix = "__local_f__", .address_taken = &taken};
  const ir::Type_operand own = ir::Data{.name = "__local_f__t", .offset = 0};
  const ir::Type_operand dptr = ir::Data{.name = "DPTR", .offset = 1};
  const ir::Type_instruction call = ir::Call{.name = "g"};
  const ir::Type_instruction icall = ir::Call{.name = "icall"};
  CHECK_FALSE(writes_memory(call, own, ctx, options));
  CHECK_FALSE(reads_memory(call, own, ctx, options));
  CHECK_FALSE(reads_memory(call, dptr, ctx, options));
  CHECK(writes_memory(call, dptr, ctx, options));
  // A slot whose address the function takes, another function's slot,
  // and any slot when the options don't name the function.
  CHECK(writes_memory(call, ir::Data{.name = "__local_f__u", .offset = 0}, ctx, options));
  CHECK(writes_memory(call, ir::Data{.name = "__local_h__t", .offset = 0}, ctx, options));
  CHECK(writes_memory(call, own, ctx));
  // A call through `icall` reads DPTR and may reach every byte.
  CHECK(reads_memory(icall, dptr, ctx, options));
  CHECK(writes_memory(icall, own, ctx, options));
  // A pointer doesn't reach the private slot either.
  CHECK_FALSE(may_alias(ir::IndirectY{}, own, ctx, options));
  CHECK(may_alias(ir::IndirectY{}, own, ctx));
}
