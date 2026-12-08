// Forward propagation of the immediates that memory bytes hold, within
// a basic block.
//
// The pass follows the value of each named byte (`Data(name, offset)`
// and `ZP(addr, offset)`) within a basic block while the byte is known
// to hold an immediate, and puts the immediate in place of a later read
// of the byte in an operand that takes an `Imm`.
//
// The case that motivated it
//
// `(uchar & 0x80) != 0` after integer promotion lowers, once the byte
// shuffle of the shift, the fold of `Mov(Imm, A); And(Imm, A)`, and the
// truncation of the high byte have run, to
//
//     LDA #$00
//     STA M_hi        ; M_hi = 0
//     LDA M_lo
//     ORA M_hi        ; reads the 0 just stored
//
// `ORA M_hi` takes an `Imm` as its source. Since `M_hi` is known to be
// 0, it becomes `ORA #$00`, which `const_arith_fold` then drops as an
// identity, and the store to `M_hi` is left dead for `asm_dead_store`.
//
// The state, kept for one basic block
//
//   * `a_value` is the immediate A holds when that is known. A
//     `Mov(Imm, A)` sets it, and so does a `Mov(Imm, <mem>)`, which
//     `asm_emit` writes as `LDA #imm; STA mem`. Any other write of A
//     clears it, including the `LDA src` of a move from memory to
//     memory, the `TXA` of a move from X or Y that `STX` / `STY` can't
//     make, and a `PLA`.
//   * `mem_value` maps each tracked byte to the immediate it holds. A
//     `Mov(Reg(A), <mem>)` records A's value when it is known, a
//     `Mov(Imm(c), <mem>)` records `c`, and a write of a byte that may
//     alias a tracked one removes that one.
//
// The substitution
//
// Each instruction's source operands are looked up before the state is
// updated for it, and a `Data(name, k)` or `ZP(addr, k)` whose value is
// known becomes that `Imm`. Only the operands that take an `Imm` are
// candidates: the source of a `Mov` into A, of an `And`, `Or`, `Add`,
// or `Sub`, the source of an `Xor` other than A, and the right side of
// a `Compare`.
//
// A store of the immediate its byte already holds goes. `LDA #k; STA m`
// keeps its `LDA #k`, which later passes drop when A and the flags are
// dead, and a `STA m` of A holding that value goes whole.
//
// The boundaries of a block
//
// The state goes on past a `Branch`, since only the branch reaches the
// instruction after it, with what the flags that didn't take the branch
// prove (`add_branch_facts`). All state is cleared at
//
//   * a `Label`, since control may arrive there from anywhere,
//   * a `Jump`, `Return`, or `Ret`, which leave the block,
//   * a `Call`, since the routine called may write any memory,
//   * a `LoadAddress`, `FunctionPrologue`, `AllocateStack`, or
//     `DecimalArith`, compound instructions that `asm_to_asm2` expands
//     later and whose inner states the pass doesn't follow.
//
// Aliasing
//
// The model is conservative. A write whose destination isn't a definite
// `Data` or `ZP` byte removes every tracked byte. A write through
// `IndexedData(name, off, X)` removes every `Data(name, *)`, since the
// index can reach any byte of the range. A write through `Frame`,
// `Stack`, or `Indirect`, the soft-stack and indirect-Y modes, removes
// everything, since the address it writes isn't known.
//
// Where it runs
//
// Inside the peephole fixed point, before `const_arith_fold`, so that the
// identity drop sees the substituted operand. It runs after
// `replace_pseudoregisters`, so no `Pseudo` is left, and before
// `expand_long_branches`. It changes no branch.
//
// The substitutions and the updates are functions of the input alone,
// so a second run gives the same program, which the fixed point needs.
#include "passes/mem_const_prop.h"

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <vector>


namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using K = ir::Kind_instruction;
using Instructions = std::vector<ir::Type_instruction>;

using MemKey = std::tuple<int, std::string, long long, long long>;

struct BlockState {
  std::optional<int> a_value;
  std::map<MemKey, int> mem_value;

  void reset() {
    a_value.reset();
    mem_value.clear();
  }
};

std::optional<MemKey> mem_key(const ir::Type_operand& op) {
  if (const auto* d = as<ir::Data>(op)) {
    return MemKey{0, d->name, 0, static_cast<long long>(d->offset)};
  }
  if (const auto* z = as<ir::ZP>(op)) {
    return MemKey{1, std::string(), static_cast<long long>(z->address),
                  static_cast<long long>(z->offset)};
  }
  return std::nullopt;
}

std::optional<ir::Type_operand> substitute_source(const ir::Type_operand& op,
                                                  const BlockState& state) {
  const auto key = mem_key(op);
  if (!key) {
    return std::nullopt;
  }
  const auto it = state.mem_value.find(*key);
  if (it == state.mem_value.end()) {
    return std::nullopt;
  }
  return ir::Imm{.value = it->second};
}

bool is_reg_a(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::A>(r->reg);
}

bool is_block_boundary(const ir::Type_instruction& instr) {
  return isa<ir::Label, ir::Jump, ir::Branch, ir::Ret, ir::Return, ir::Call,
             ir::LoadAddress, ir::FunctionPrologue, ir::AllocateStack,
             ir::DecimalArith>(instr);
}

int low_byte(asdl::Int v) { return static_cast<int>(asdl::floor_mod(v, 256)); }

void invalidate_alias(BlockState& state, const ir::Type_operand& dst) {
  if (isa<ir::Data, ir::ZP>(dst)) {
    state.mem_value.erase(*mem_key(dst));
    return;
  }
  if (const auto* idx = as<ir::IndexedData>(dst)) {
    for (auto it = state.mem_value.begin(); it != state.mem_value.end();) {
      if (std::get<0>(it->first) == 0 && std::get<1>(it->first) == idx->name) {
        it = state.mem_value.erase(it);
      } else {
        ++it;
      }
    }
    return;
  }
  state.mem_value.clear();
}

std::optional<ir::Type_instruction> substitute(const ir::Type_instruction& instr,
                                               const BlockState& state) {
  if (const auto* mov = as<ir::Mov>(instr)) {
    if (!mov->is_volatile && is_reg_a(mov->dst)) {
      if (auto src = substitute_source(mov->src, state)) {
        return ir::Mov{.src = std::move(*src), .dst = mov->dst};
      }
    }
    return std::nullopt;
  }
  ir::Type_instruction out = instr;
  ir::Type_operand* src = nullptr;
  switch (ir::kind(out)) {
    case K::And:
      src = &std::get<ir::And>(out).src;
      break;
    case K::Or:
      src = &std::get<ir::Or>(out).src;
      break;
    case K::Add:
      src = &std::get<ir::Add>(out).src;
      break;
    case K::Sub:
      src = &std::get<ir::Sub>(out).src;
      break;
    case K::Compare:
      src = &std::get<ir::Compare>(out).right;
      break;
    case K::Xor: {
      auto& x = std::get<ir::Xor>(out);
      src = is_reg_a(x.src1) ? &x.src2 : &x.src1;
      break;
    }
    default:
      return std::nullopt;
  }
  auto imm = substitute_source(*src, state);
  if (!imm) {
    return std::nullopt;
  }
  *src = std::move(*imm);
  return out;
}

const ir::Type_operand* written_dst(const ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case K::Add:
      return &std::get<ir::Add>(instr).dst;
    case K::Sub:
      return &std::get<ir::Sub>(instr).dst;
    case K::Xor:
      return &std::get<ir::Xor>(instr).dst;
    case K::Inc:
      return &std::get<ir::Inc>(instr).dst;
    case K::Dec:
      return &std::get<ir::Dec>(instr).dst;
    case K::ArithmeticShiftLeft:
      return &std::get<ir::ArithmeticShiftLeft>(instr).dst;
    case K::LogicalShiftRight:
      return &std::get<ir::LogicalShiftRight>(instr).dst;
    case K::RotateLeft:
      return &std::get<ir::RotateLeft>(instr).dst;
    case K::RotateRight:
      return &std::get<ir::RotateRight>(instr).dst;
    default:
      return nullptr;
  }
}

bool writes_a_through_move(const ir::Mov& mov) {
  if (!isa<ir::Reg>(mov.src)) {
    return !isa<ir::Reg>(mov.dst);
  }
  if (is_reg_a(mov.src) || mov.src == mov.dst) {
    return false;
  }
  return !isa<ir::Data, ir::ZP>(mov.dst);
}

void update_state(const ir::Type_instruction& instr, BlockState& state) {
  if (const auto* pop = as<ir::Pop>(instr)) {
    if (is_reg_a(pop->dst)) {
      state.a_value.reset();
    } else if (!isa<ir::Reg>(pop->dst)) {
      invalidate_alias(state, pop->dst);
    }
    return;
  }
  if (const auto* mov = as<ir::Mov>(instr)) {
    if (mov->is_volatile) {
      state.a_value.reset();
      if (!is_reg_a(mov->dst)) {
        invalidate_alias(state, mov->dst);
      }
      return;
    }
    if (is_reg_a(mov->dst)) {
      if (const auto* imm = as<ir::Imm>(mov->src)) {
        state.a_value = low_byte(imm->value);
      } else {
        state.a_value.reset();
      }
      return;
    }
    if (const auto* imm = as<ir::Imm>(mov->src); imm != nullptr && !isa<ir::Reg>(mov->dst)) {
      state.a_value = low_byte(imm->value);
    } else if (writes_a_through_move(*mov)) {
      state.a_value.reset();
    }
    const auto key = mem_key(mov->dst);
    if (!key) {
      if (isa<ir::Reg>(mov->dst)) {
        return;
      }
      invalidate_alias(state, mov->dst);
      return;
    }
    if (const auto* imm = as<ir::Imm>(mov->src)) {
      state.mem_value[*key] = low_byte(imm->value);
      return;
    }
    if (is_reg_a(mov->src) && state.a_value) {
      state.mem_value[*key] = *state.a_value;
      return;
    }
    state.mem_value.erase(*key);
    return;
  }
  switch (ir::kind(instr)) {
    case K::And:
    case K::Or: {
      const bool is_and = isa<ir::And>(instr);
      const ir::Type_operand& src =
          is_and ? std::get<ir::And>(instr).src : std::get<ir::Or>(instr).src;
      const ir::Type_operand& dst =
          is_and ? std::get<ir::And>(instr).dst : std::get<ir::Or>(instr).dst;
      if (is_reg_a(dst)) {
        const auto* imm = as<ir::Imm>(src);
        if (state.a_value && imm != nullptr) {
          const int c = low_byte(imm->value);
          state.a_value = is_and ? (*state.a_value & c) : (*state.a_value | c);
        } else {
          state.a_value.reset();
        }
        return;
      }
      invalidate_alias(state, dst);
      return;
    }
    case K::Add:
    case K::Sub:
    case K::Xor:
    case K::Inc:
    case K::Dec:
    case K::ArithmeticShiftLeft:
    case K::LogicalShiftRight:
    case K::RotateLeft:
    case K::RotateRight: {
      const ir::Type_operand& dst = *written_dst(instr);
      if (is_reg_a(dst)) {
        state.a_value.reset();
        return;
      }
      invalidate_alias(state, dst);
      return;
    }
    default:
      return;
  }
}

// Returns the byte that the non-volatile load into A at `instr` reads,
// or none.
std::optional<MemKey> loaded_byte(const ir::Type_instruction& instr) {
  const auto* mov = as<ir::Mov>(instr);
  if (mov == nullptr || mov->is_volatile || !is_reg_a(mov->dst)) {
    return std::nullopt;
  }
  return mem_key(mov->src);
}

bool is_imm(const ir::Type_operand& op, asdl::Int value) {
  const auto* imm = as<ir::Imm>(op);
  return imm != nullptr && imm->value == value;
}

// Adds to `state` what the branch at `instrs[i]` proves on the way past
// it, where the flags it reads are the ones that don't take it.
//
//   LDA m; BNE                  m and A are 0
//   LDA m; CMP #k; BNE          m and A are k
//   LDA m; SBC #0; BCS          m is 0 and A is $FF
//
// The last is the high byte of a 16-bit `m < k` with k below 256. The
// carry comes out clear only when the low byte's compare borrowed and
// `m - 0` borrowed again, which takes m = 0.
void add_branch_facts(const Instructions& instrs, std::size_t i, BlockState& state) {
  const auto& br = std::get<ir::Branch>(instrs[i]);
  if (i < 1) {
    return;
  }
  const ir::Type_instruction& prev = instrs[i - 1];
  if (isa<ir::NE>(br.cond)) {
    if (const auto key = loaded_byte(prev)) {
      state.a_value = 0;
      state.mem_value[*key] = 0;
      return;
    }
    const auto* cmp = as<ir::Compare>(prev);
    const auto* k = cmp != nullptr ? as<ir::Imm>(cmp->right) : nullptr;
    if (k == nullptr || !is_reg_a(cmp->left)) {
      return;
    }
    state.a_value = low_byte(k->value);
    if (i >= 2) {
      if (const auto key = loaded_byte(instrs[i - 2])) {
        state.mem_value[*key] = low_byte(k->value);
      }
    }
    return;
  }
  if (isa<ir::CS>(br.cond) && i >= 2) {
    const auto* sub = as<ir::Sub>(prev);
    if (sub == nullptr || !is_reg_a(sub->dst) || !is_imm(sub->src, 0)) {
      return;
    }
    if (const auto key = loaded_byte(instrs[i - 2])) {
      state.a_value = 0xFF;
      state.mem_value[*key] = 0;
    }
  }
}

// Returns what replaces a store of the value its byte already holds: a
// constant's `LDA #k; STA m` keeps only its load, which sets A and the
// flags as before, and a `STA m` goes.
std::optional<std::optional<ir::Type_instruction>> known_store(const ir::Type_instruction& instr,
                                                               const BlockState& state) {
  const auto* mov = as<ir::Mov>(instr);
  if (mov == nullptr || mov->is_volatile) {
    return std::nullopt;
  }
  const auto key = mem_key(mov->dst);
  if (!key) {
    return std::nullopt;
  }
  const auto held = state.mem_value.find(*key);
  if (held == state.mem_value.end()) {
    return std::nullopt;
  }
  if (const auto* imm = as<ir::Imm>(mov->src); imm != nullptr && low_byte(imm->value) == held->second) {
    return std::optional<ir::Type_instruction>(
        ir::Mov{.src = mov->src, .dst = ir::Reg{.reg = ir::A{}}});
  }
  if (is_reg_a(mov->src) && state.a_value == held->second) {
    return std::optional<ir::Type_instruction>();
  }
  return std::nullopt;
}

void rewrite_function(ir::Function& fn) {
  BlockState state;
  Instructions out;
  out.reserve(fn.instructions.size());
  for (std::size_t i = 0; i < fn.instructions.size(); ++i) {
    ir::Type_instruction instr = std::move(fn.instructions[i]);
    if (isa<ir::Branch>(instr)) {
      // The way past a branch is reached from the branch alone, so what
      // held before it holds there too.
      out.push_back(std::move(instr));
      add_branch_facts(out, out.size() - 1, state);
      continue;
    }
    if (is_block_boundary(instr)) {
      state.reset();
      out.push_back(std::move(instr));
      continue;
    }
    if (auto rewritten = substitute(instr, state)) {
      instr = std::move(*rewritten);
    } else if (auto kept = known_store(instr, state)) {
      if (!*kept) {
        continue;
      }
      instr = std::move(**kept);
    }
    update_state(instr, state);
    out.push_back(std::move(instr));
  }
  fn.instructions = std::move(out);
}

}  // namespace

asm_ast::Program apply_mem_const_prop(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn);
    }
  }
  return prog;
}

}  // namespace c6502::passes
