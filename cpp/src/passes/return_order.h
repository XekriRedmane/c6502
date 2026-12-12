// The order in which a function returns the bytes of its value in A, X,
// and Y.
//
// By default byte 0 of a value returned in registers is in A, byte 1 in
// X, and byte 2 in Y. Under -O, a function whose every call is in its
// own unit may return them in any other order of the same registers,
// since no other unit depends on it. That is a function with internal
// linkage whose address isn't taken. The order that suits it can differ
// from the one that suits its callers. Ultima I's `cell_rand` gets its
// third byte back from `cell_type` in A, and `mon_spawn` passes the
// first two to another function in X and Y.
//
// The choice is made by compiling. The code a given order leads to
// depends on the register allocation and on dozens of peepholes, on the
// callee's side and on each caller's, and a model of where each byte is
// made and used would have to predict all of them. The back end is
// deterministic, so compiling the unit with an order and adding up the
// sizes of its functions gives that order's exact cost.
#pragma once

#include <functional>
#include <string>
#include <vector>

#include "c99_ast.h"
#include "passes/type_checking.h"
#include "tac_ast.h"
#include "tac_to_asm.h"

namespace c6502::passes {

// A function whose return order may change, and the number of bytes it
// returns in registers, 2 or 3.
struct ReturnOrderCandidate {
  std::string name;
  int bytes = 0;
};

// Returns the functions of `tac` whose return order may change, in the
// program's order: those `tac` defines with internal linkage whose
// address isn't taken and that return 2 or 3 bytes in registers. A
// function that returns in the carry flag, has a fixed address, never
// returns, or takes an inline string keeps the default order. An inline
// string passed on to another function ends the caller with a `JMP` to
// it, so the two would have to return in the same order.
std::vector<ReturnOrderCandidate> return_order_candidates(const tac_ast::Program& tac,
                                                          const c99_ast::Program& c99,
                                                          const SymbolTable& symbols,
                                                          const TypeTable* types);

// Returns each order of the registers of a return of `bytes` bytes,
// the default ("AX" or "AXY") first.
std::vector<std::string> return_orders_of(int bytes);

// Returns the candidates linked by a returned call: a function that
// returns the result of a call of another candidate of its width
// unchanged. Each group has two or more members, in the program's
// order. The `JSR` and `RTS` of such a return become a `JMP` only when
// the two return in the same order, which a change of one at a time
// never reaches from the default.
std::vector<std::vector<std::string>> return_order_groups(
    const tac_ast::Program& tac, const std::vector<ReturnOrderCandidate>& candidates);

// The size in bytes of the unit compiled with the given orders.
using MeasureOrders = std::function<long(const tac_to_asm::ReturnOrders&)>;

// Returns the orders that make `measure` smallest that a greedy search
// finds, each entry one that differs from the default. The search
// starts from the default orders. It tries each other order for each
// group in `groups` at once, and then each other order for each
// candidate alone, and keeps a change only when the unit gets smaller,
// so ties keep the default.
tac_to_asm::ReturnOrders choose_return_orders(
    const std::vector<ReturnOrderCandidate>& candidates,
    const std::vector<std::vector<std::string>>& groups, const MeasureOrders& measure);

}  // namespace c6502::passes
