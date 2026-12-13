// A 6502 whose registers, flags, and memory hold functions of the
// starting state, for proving what a run of code does from every
// starting state. It runs `sim::Core`, the semantics `sim::Cpu` runs,
// so it has no model of the 6502 of its own.
//
// Each bit is a reduced ordered binary decision diagram (BDD) over the
// bits of the starting state. A BDD is canonical for its variable
// order, so two bits are the same function of the starting state if
// and only if they are the same node, and a bit depends on a variable
// if and only if the variable occurs in its diagram. Those two facts
// let the proof compare final values with starting values, and find
// what a final value depends on, without a solver.
//
// Memory starts as one fresh byte of variables for each distinct
// address outside the code that the code reads, and a read takes the
// value of an earlier write in the states where their addresses are
// equal. Two reads at addresses
// that are different functions get different bytes, although the
// addresses may be equal in some states. The machine's states are
// therefore a superset of a 6502's, and a fact proven for every state
// of the machine is true of every state of a 6502. A byte read at an
// address that depends on a register depends on that register, which
// `Machine::depends_on` follows.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "sim/cpu_core.h"

namespace c6502::symbolic {

// A node of the current `Bdd`.
using Node = int;
inline constexpr Node kFalse = 0;
inline constexpr Node kTrue = 1;

class Bdd {
 public:
  Bdd();

  // Adds a variable after every variable added before it in the order,
  // and returns the node of its value.
  Node new_var();
  int var_of(Node n) const { return nodes_[n].var; }

  Node ite(Node f, Node g, Node h);
  Node not_(Node f) { return ite(f, kFalse, kTrue); }
  Node and_(Node f, Node g) { return ite(f, g, kFalse); }
  Node or_(Node f, Node g) { return ite(f, kTrue, g); }
  Node xor_(Node f, Node g) { return ite(f, not_(g), g); }

  // Returns `f` with each variable `v` for which `values[v]` is 0 or 1
  // set to that value, where -1 leaves `v` free. `memo` holds the
  // results for the nodes done so far with the same `values`.
  Node restrict(Node f, const std::vector<std::int8_t>& values, std::unordered_map<Node, Node>& memo);

  // Adds the variables `f` depends on to `out`.
  void support(Node f, std::vector<bool>& out) const;
  // Returns the value of `f` when each variable `v` has the value
  // `vars[v]`.
  bool value(Node f, const std::vector<bool>& vars) const;
  int var_count() const { return vars_; }
  std::size_t size() const { return nodes_.size(); }

 private:
  struct Entry {
    int var;
    Node lo;
    Node hi;
  };
  struct Key {
    int a, b, c;
    bool operator==(const Key&) const = default;
  };
  // A map from keys to nodes, with open addressing. A `std::unordered_map`
  // allocates each entry on the heap, which makes the proof of the facts
  // about memory in test_known_state.cpp four times slower.
  class Table {
   public:
    // Returns the node stored for `k`, or -1.
    Node find(const Key& k) const;
    void insert(const Key& k, Node n);

   private:
    struct Slot {
      Key key{-1, 0, 0};  // `key.a` is -1 in an empty slot
      Node node = 0;
    };
    std::size_t index(const Key& k) const;
    std::vector<Slot> slots_ = std::vector<Slot>(1 << 12);
    std::size_t count_ = 0;
  };
  Node make(int var, Node lo, Node hi);
  Node cofactor(Node f, int var, bool value) const;

  std::vector<Entry> nodes_;
  Table unique_;
  Table ite_cache_;
  int vars_ = 0;
};

// The `Bdd` the operators below build in. `Machine` sets it for its
// lifetime.
Bdd& bdd();

// A condition.
struct Bit {
  Node n = kFalse;
};

// The value of C++'s promotion of a byte to `int`, cut to 16 bits,
// which `sim::Core` relies on as its comment says.
struct Word;

struct Byte {
  std::array<Node, 8> b{};
  Byte() = default;
  explicit Byte(int value);
  explicit Byte(const Word& w);
  Byte& operator&=(const Word& w);
  Byte& operator|=(const Word& w);
  Byte& operator^=(const Word& w);
};

struct Word {
  std::array<Node, 16> b{};
  Word(int value);           // NOLINT: an int converts, as in C++
  Word(const Byte& byte);    // NOLINT: a byte promotes, as in C++
  // Returns the value when it's the same in every state.
  bool known(std::uint16_t& value) const;
};

Word operator+(const Word& l, const Word& r);
Word operator-(const Word& l, const Word& r);
Word operator&(const Word& l, const Word& r);
Word operator|(const Word& l, const Word& r);
Word operator^(const Word& l, const Word& r);
Word operator~(const Word& w);
Word operator<<(const Word& w, int k);
Word operator>>(const Word& w, int k);
Bit operator==(const Word& l, const Word& r);
Bit operator!=(const Word& l, const Word& r);
Bit operator<(const Word& l, const Word& r);
Bit operator>(const Word& l, const Word& r);
Bit operator<=(const Word& l, const Word& r);
Word select(const Bit& c, const Word& t, const Word& f);

// The run of a piece of code can't be followed. The cases are an
// instruction outside the code, a jump to an address that differs
// between states, a write to the code, and a run past the step limit.
class Unsupported : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

// What a starting variable is a bit of.
enum class Source : std::uint8_t { kA, kX, kY, kN, kZ, kC, kV, kSp, kMemory };

struct Write {
  Word addr;
  Byte value;
};

// The end of one way through the code.
struct Outcome {
  // The starting states that take this way.
  Node cond = kTrue;
  Byte a, x, y, sp, p;
  std::vector<Write> writes;
  // The address of each byte read outside the code, in order.
  std::vector<Word> reads;
};

class Machine {
 public:
  using Byte = symbolic::Byte;
  using Addr = Word;

  // `code` is at `origin`. The starting state has a variable for each
  // bit of A, X, Y, SP, N, Z, C, and V, and decimal mode and the
  // interrupt flag clear. With `fixed_code`, a write never changes a
  // byte of the code, which models the states in which no write lands
  // in the code. Without it, a write at an address that some states put
  // in the code changes the bytes the code reads there, such as an
  // instruction's operand, in those states.
  Machine(std::string code, std::uint16_t origin, bool fixed_code = false);
  ~Machine();
  Machine(const Machine&) = delete;
  Machine& operator=(const Machine&) = delete;

  // Runs the code from its first byte to the byte after its last, on
  // every way through it, and returns the end of each way. The ways'
  // conditions don't overlap, and together they hold in every state.
  std::vector<Outcome> run_all(int step_limit = 1000);

  const Byte& start_a() const { return a0_; }
  const Byte& start_x() const { return x0_; }
  const Byte& start_y() const { return y0_; }
  const Byte& start_p() const { return p0_; }
  const Byte& start_sp() const { return sp0_; }

  // Returns the sources that `n` depends on, through the addresses of
  // the memory bytes it reads as well.
  std::vector<bool> depends_on(Node n) const;

  // Returns the byte that memory holds at `addr` in the starting state,
  // which is the byte a read at the same address function took when the
  // code made one, and a fresh byte otherwise.
  Byte initial(const Word& addr);

  // Returns the values of the starting variables in a 6502's state, with
  // each memory byte's variables taken from `memory` at the address the
  // byte has in that state. `p` gives N, Z, C, and V.
  std::vector<bool> assignment(std::uint8_t a, std::uint8_t x, std::uint8_t y, std::uint8_t p,
                               std::uint8_t sp, const std::vector<std::uint8_t>& memory) const;
  bool value(Node n, const std::vector<bool>& vars) const { return bdd_.value(n, vars); }
  std::uint8_t value(const Byte& byte, const std::vector<bool>& vars) const;
  std::uint16_t value(const Word& word, const std::vector<bool>& vars) const;

  // The machine interface of `sim::Core`.
  Byte a, x, y, sp, p;
  std::uint16_t pc = 0;
  Byte read(const Word& addr);
  void write(const Word& addr, const Byte& value);
  std::uint8_t fetch(std::uint16_t addr) const;
  bool decide(const Bit& c);
  std::uint16_t jump_target(const Word& addr) const;
  void extra_cycle() {}
  void index_cycle(const Word&, const Word&) {}

 private:
  Byte fresh(Source source, const std::vector<int>& addr_vars);
  void start();

  Bdd bdd_;
  Bdd* previous_;
  std::string code_;
  std::uint16_t origin_;
  bool fixed_code_;
  std::vector<Source> sources_;
  // For each variable of a memory byte, the variables its address
  // depends on.
  std::vector<std::vector<int>> addr_vars_;
  // The starting memory bytes read so far, by their address's nodes.
  std::vector<std::pair<Word, Byte>> loads_;
  Byte a0_, x0_, y0_, sp0_, p0_;

  // The way being followed.
  Node cond_ = kTrue;
  std::vector<Write> writes_;
  std::vector<Word> reads_;
  std::vector<bool> choices_;
  std::size_t next_choice_ = 0;
  std::vector<std::vector<bool>> pending_;
};

}  // namespace c6502::symbolic
