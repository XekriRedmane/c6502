#pragma once

#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "asm_ast.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace detail {

template <class T>
inline constexpr bool is_operand_v =
    std::is_same_v<std::remove_cvref_t<T>, asm_ast::Type_operand>;

template <class T>
inline constexpr bool is_operand_list_v =
    std::is_same_v<std::remove_cvref_t<T>, std::vector<asm_ast::Type_operand>>;

template <bool lists, class Field, class Fn>
void visit_field(const Field& field, Fn& fn) {
  if constexpr (is_operand_v<Field>) {
    fn(field);
  } else if constexpr (lists && is_operand_list_v<Field>) {
    for (const auto& op : field) {
      fn(op);
    }
  }
}

}  // namespace detail

// Calls `fn(const asm_ast::Type_operand&)` on each operand field of
// `instr`, in field order. With `lists` set it also visits the operands
// in a list field (a `DecimalArith`'s three lists) and the sources of a
// `Phi`'s arguments. Without it, only a field that holds one operand is
// visited.
template <bool lists, class Fn>
void for_each_operand(const asm_ast::Type_instruction& instr, Fn&& fn) {
  std::visit(
      [&](const auto& ins) {
        if constexpr (requires { ins.src; }) {
          detail::visit_field<lists>(ins.src, fn);
        }
        if constexpr (requires { ins.src1; }) {
          detail::visit_field<lists>(ins.src1, fn);
        }
        if constexpr (requires { ins.src2; }) {
          detail::visit_field<lists>(ins.src2, fn);
        }
        if constexpr (requires { ins.left; }) {
          detail::visit_field<lists>(ins.left, fn);
        }
        if constexpr (requires { ins.right; }) {
          detail::visit_field<lists>(ins.right, fn);
        }
        if constexpr (requires { ins.dst; }) {
          detail::visit_field<lists>(ins.dst, fn);
        }
        if constexpr (lists && requires { ins.args; }) {
          for (const auto& arg : ins.args) {
            fn(std::get<asm_ast::AsmPhiArg>(arg).source);
          }
        }
      },
      instr);
}

// Returns the `dst` operand of `instr`, or nullptr for a kind without
// one.
inline const asm_ast::Type_operand* dst_operand(const asm_ast::Type_instruction& instr) {
  namespace ir = asm_ast;
  using K = ir::Kind_instruction;
  switch (ir::kind(instr)) {
    case K::Mov:
      return &std::get<ir::Mov>(instr).dst;
    case K::Add:
      return &std::get<ir::Add>(instr).dst;
    case K::Sub:
      return &std::get<ir::Sub>(instr).dst;
    case K::And:
      return &std::get<ir::And>(instr).dst;
    case K::Or:
      return &std::get<ir::Or>(instr).dst;
    case K::Xor:
      return &std::get<ir::Xor>(instr).dst;
    case K::Inc:
      return &std::get<ir::Inc>(instr).dst;
    case K::Dec:
      return &std::get<ir::Dec>(instr).dst;
    case K::Pop:
      return &std::get<ir::Pop>(instr).dst;
    case K::ArithmeticShiftLeft:
      return &std::get<ir::ArithmeticShiftLeft>(instr).dst;
    case K::LogicalShiftRight:
      return &std::get<ir::LogicalShiftRight>(instr).dst;
    case K::RotateLeft:
      return &std::get<ir::RotateLeft>(instr).dst;
    case K::RotateRight:
      return &std::get<ir::RotateRight>(instr).dst;
    case K::LoadAddress:
      return &std::get<ir::LoadAddress>(instr).dst;
    case K::Phi:
      return &std::get<ir::Phi>(instr).dst;
    default:
      return nullptr;
  }
}

// Returns the names a table's dispatch can go to, which are its targets
// and its `return_to`, where a target that is a function returns.
inline std::vector<std::string> table_labels(const asm_ast::JumpTable& table) {
  std::vector<std::string> out = table.targets;
  if (table.return_to) {
    out.push_back(*table.return_to);
  }
  return out;
}

// Returns the `Data` operand that names the byte `offset` bytes past
// `name` by the symbol of its own, when it is a parameter byte
// (`slot_byte` in slot_prefix.h).
inline asm_ast::Data slot_byte_data(std::string_view name, asdl::Int offset) {
  auto [symbol, rest] = slot_byte(name, static_cast<long long>(offset));
  return asm_ast::Data{.name = std::move(symbol), .offset = rest};
}

}  // namespace c6502::passes
